#pragma once

#include "config.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace unity_esp {

    struct UnityVec2 {
        float x = 0.0f;
        float y = 0.0f;
    };

    struct Api {
        bool  (*isValidObj)(void* obj) = nullptr;
        void* (*findClass)(const char* ns, const char* name) = nullptr;
        void* (*findType)(const char* ns, const char* name) = nullptr;
        void* (*findShader)(const char* name) = nullptr;

        void* (*il2cppObjectNew)(void* klass) = nullptr;
        void* (*il2cppArrayNew)(void* klass, uintptr_t len) = nullptr;

        uint32_t (*gcNew)(void* obj, bool pinned) = nullptr;
        void*    (*gcGet)(uint32_t handle) = nullptr;
        void     (*gcFree)(uint32_t handle) = nullptr;

        void* (*goCreatePrimitive)(int primType) = nullptr;
        void  (*goSetActive)(void* go, bool active) = nullptr;
        void* (*goGetTransform)(void* go) = nullptr;
        void  (*objDestroy)(void* obj) = nullptr;

        void* (*compGetComponent)(void* comp, void* type) = nullptr;
        void  (*colSetEnabled)(void* col, bool en) = nullptr;

        void  (*tfSetPosition)(void* tf, Vector3 pos) = nullptr;
        void  (*tfSetEuler)(void* tf, Vector3 euler) = nullptr;
        void  (*tfSetLocalScale)(void* tf, Vector3 scale) = nullptr;

        void  (*mfSetSharedMesh)(void* mf, void* mesh) = nullptr;
        void  (*meshCtor)(void* mesh) = nullptr;
        void  (*meshSetVertices)(void* mesh, void* arr) = nullptr;
        void  (*meshSetUv)(void* mesh, void* arr) = nullptr;
        void  (*meshSetColors32)(void* mesh, void* arr) = nullptr;
        void  (*meshSetTriangles)(void* mesh, void* arr) = nullptr;
        void  (*meshRecalcBounds)(void* mesh) = nullptr;

        void  (*rendSetShadowCast)(void* rend, int mode) = nullptr;
        void  (*rendSetRecvShadows)(void* rend, bool en) = nullptr;
        void  (*rendSetSharedMaterial)(void* rend, void* mat) = nullptr;

        void  (*matCtorShader)(void* mat, void* shader) = nullptr;
        void  (*matSetShader)(void* mat, void* shader) = nullptr;
        void  (*matSetMainTexture)(void* mat, void* tex) = nullptr;
        void  (*matSetRenderQueue)(void* mat, int queue) = nullptr;

        void  (*tex2dCtor4)(void* tex, int w, int h, int fmt, bool mip) = nullptr;
        void  (*tex2dSetPixels32)(void* tex, void* arr) = nullptr;
        void  (*tex2dApply)(void* tex, bool updateMips) = nullptr;
        void  (*texSetWrapMode)(void* tex, int mode) = nullptr;
        void  (*texSetFilterMode)(void* tex, int mode) = nullptr;

        int   (*timeGetFrameCount)() = nullptr;
    };

    inline Api g_api{};

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline double nowSec() {
        using clock = std::chrono::steady_clock;
        return std::chrono::duration<double>(clock::now().time_since_epoch()).count();
    }

    inline void hsvToRgb(float h, float s, float v, float& r, float& g, float& b) {
        h = h - floorf(h);
        int i = (int)(h * 6.0f);
        float f = h * 6.0f - (float)i;
        float p = v * (1.0f - s);
        float q = v * (1.0f - f * s);
        float t = v * (1.0f - (1.0f - f) * s);
        switch (i % 6) {
            case 0: r = v; g = t; b = p; break;
            case 1: r = q; g = v; b = p; break;
            case 2: r = p; g = v; b = t; break;
            case 3: r = p; g = q; b = v; break;
            case 4: r = t; g = p; b = v; break;
            default: r = v; g = p; b = q; break;
        }
    }

    inline bool isValidManagedPtr(const void* obj) {
        uintptr_t p = reinterpret_cast<uintptr_t>(obj);
        return (p >= 0x10000 && p <= 0x7FFFFFFFFFFFULL);
    }

    inline void* readGc(uint32_t handle) {
        if (!handle || !g_api.gcGet || !g_api.isValidObj) return nullptr;
        void* obj = g_api.gcGet(handle);
        return g_api.isValidObj(obj) ? obj : nullptr;
    }

    inline uint32_t makeGc(void* obj) {
        if (!obj || !g_api.gcNew || !g_api.isValidObj || !g_api.isValidObj(obj)) return 0;
        return g_api.gcNew(obj, false);
    }

    inline void* readGcManaged(uint32_t handle) {
        if (!handle || !g_api.gcGet) return nullptr;
        void* obj = g_api.gcGet(handle);
        return isValidManagedPtr(obj) ? obj : nullptr;
    }

    inline uint32_t makeGcManaged(void* obj) {
        if (!isValidManagedPtr(obj) || !g_api.gcNew) return 0;
        return g_api.gcNew(obj, false);
    }

    inline void freeGc(uint32_t& handle) {
        if (handle && g_api.gcFree) {
            g_api.gcFree(handle);
        }
        handle = 0;
    }

    struct Slot {
        int viewId = 0;
        double lastSeenSec = 0.0;
        uint32_t goGc = 0;
        uint32_t tfGc = 0;
        bool visible = true;
    };

    struct Assets {
        uint32_t shaderWallGc = 0;
        bool     shaderWallIs2x = false;
        uint32_t shaderVisGc = 0;

        uint32_t texAtlasGc = 0;
        uint32_t matSharedGc = 0;

        uint32_t meshGc = 0;
        uint32_t vArrGc = 0;
        uint32_t uvArrGc = 0;
        uint32_t cArrGc = 0;

        bool lastWallhack = true;
        int  lastStyle = -1;
        int  lastFrame = -1;
        double lastTickSec = 0.0;
        double animTime = 0.0;

        Vector3 camPos{ 0.f, 0.f, 0.f };
        bool    hasCamPos = false;
    };

    inline Assets g_assets{};
    inline std::unordered_map<int, Slot> g_slots;

    inline bool apiReady() {
        return g_api.isValidObj && g_api.findClass && g_api.findType && g_api.findShader &&
               g_api.il2cppObjectNew && g_api.il2cppArrayNew &&
               g_api.gcNew && g_api.gcGet && g_api.gcFree &&
               g_api.goCreatePrimitive && g_api.goSetActive && g_api.goGetTransform &&
               g_api.objDestroy && g_api.compGetComponent && g_api.colSetEnabled &&
               g_api.tfSetPosition && g_api.tfSetEuler && g_api.tfSetLocalScale &&
               g_api.mfSetSharedMesh && g_api.meshCtor && g_api.meshSetVertices &&
               g_api.meshSetUv && g_api.meshSetColors32 && g_api.meshSetTriangles &&
               g_api.meshRecalcBounds && g_api.rendSetSharedMaterial &&
               g_api.matCtorShader && g_api.matSetShader && g_api.matSetMainTexture &&
               g_api.tex2dCtor4 && g_api.tex2dSetPixels32 && g_api.tex2dApply;
    }

    inline void setCameraPos(const Vector3& pos) {
        g_assets.camPos = pos;
        g_assets.hasCamPos = true;
    }

    inline bool ensureShaders() {
        if (!readGc(g_assets.shaderWallGc)) {
            freeGc(g_assets.shaderWallGc);
            void* sh = g_api.findShader("Hidden/Internal-GUITexture");
            bool is2x = true;
            if (!sh || !g_api.isValidObj(sh)) {
                sh = g_api.findShader("Hidden/Internal-GUITextureClipText");
            }
            if (!sh || !g_api.isValidObj(sh)) {
                sh = g_api.findShader("Unlit/Transparent Colored");
                is2x = false;
            }
            if (sh && g_api.isValidObj(sh)) {
                g_assets.shaderWallGc = makeGc(sh);
                g_assets.shaderWallIs2x = is2x;
            }
        }
        if (!readGc(g_assets.shaderVisGc)) {
            freeGc(g_assets.shaderVisGc);
            void* sh = g_api.findShader("Unlit/Transparent Colored");
            if (!sh || !g_api.isValidObj(sh)) {
                sh = g_api.findShader("Sprites/Default");
            }
            if (sh && g_api.isValidObj(sh)) {
                g_assets.shaderVisGc = makeGc(sh);
            }
        }
        return readGc(g_assets.shaderWallGc) != nullptr || readGc(g_assets.shaderVisGc) != nullptr;
    }

    inline void* activeShader(bool& outIs2x) {
        if (opt_esp_wallhack) {
            void* sw = readGc(g_assets.shaderWallGc);
            if (sw) {
                outIs2x = g_assets.shaderWallIs2x;
                return sw;
            }
        }
        void* sv = readGc(g_assets.shaderVisGc);
        if (sv) {
            outIs2x = false;
            return sv;
        }
        outIs2x = g_assets.shaderWallIs2x;
        return readGc(g_assets.shaderWallGc);
    }

    inline uint32_t buildVfxAtlasTexture() {
        void* texKlass = g_api.findClass("UnityEngine", "Texture2D");
        void* col32Klass = g_api.findClass("UnityEngine", "Color32");
        if (!texKlass || !col32Klass) return 0;

        constexpr int W = 512;
        constexpr int H = 256;
        void* tex = g_api.il2cppObjectNew(texKlass);
        if (!tex) return 0;
        g_api.tex2dCtor4(tex, W, H, 4  , false);

        void* arr = g_api.il2cppArrayNew(col32Klass, (uintptr_t)(W * H));
        if (!arr) return 0;

        uint8_t* px = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(arr) + 0x20);
        for (int y = 0; y < H; ++y) {
            for (int x = 0; x < W; ++x) {
                float alpha = 0.0f;
                float whiteTint = 0.0f;

                if (x < 256) {

                    float lx = ((float)x + 0.5f) / 256.0f * 2.0f - 1.0f;
                    float ly = ((float)y + 0.5f) / 256.0f * 2.0f - 1.0f;
                    float ax = fabsf(lx), ay = fabsf(ly);
                    constexpr float B = 0.80f;
                    float dBox = fabsf(std::max(ax, ay) - B);
                    float cornerAmt = clampf((std::min(ax, ay) - 0.36f) / 0.14f, 0.0f, 1.0f);

                    float coreLine = expf(-(dBox * dBox) / (0.022f * 0.022f));
                    float haloGlow = expf(-(dBox * dBox) / (0.095f * 0.095f)) * 0.42f;
                    float edgeFactor = 0.38f + 0.62f * cornerAmt;

                    float inside = (ax < B && ay < B) ? 0.055f : 0.0f;
                    alpha = clampf((coreLine * edgeFactor + haloGlow * (0.55f + 0.45f * cornerAmt) + inside), 0.0f, 1.0f);
                    whiteTint = coreLine * cornerAmt * 0.25f;
                } else {
                    float rx = ((float)(x - 256) + 0.5f) / 256.0f * 2.0f - 1.0f;
                    if (y >= 128) {

                        float ry = ((float)(y - 128) + 0.5f) / 128.0f * 2.0f - 1.0f;
                        float hFade = clampf(1.0f - powf(fabsf(rx), 3.0f), 0.0f, 1.0f);
                        float vCore = expf(-(ry * ry) / (0.14f * 0.14f));
                        float vGlow = expf(-(ry * ry) / (0.52f * 0.52f)) * 0.42f;
                        alpha = clampf((vCore + vGlow) * hFade * 0.90f, 0.0f, 1.0f);
                        whiteTint = vCore * 0.35f;
                    } else {

                        float ry = ((float)y + 0.5f) / 128.0f * 2.0f - 1.0f;
                        float dBox = fabsf(std::max(fabsf(rx), fabsf(ry)) - 0.80f);
                        float pulseHalo = expf(-(dBox * dBox) / (0.075f * 0.075f)) * 0.85f;
                        alpha = clampf(pulseHalo, 0.0f, 1.0f);
                    }
                }

                uint8_t c = 255;
                (void)whiteTint;
                size_t idx = (size_t)(y * W + x) * 4;
                px[idx + 0] = c;
                px[idx + 1] = c;
                px[idx + 2] = c;
                px[idx + 3] = (uint8_t)lroundf(alpha * 255.0f);
            }
        }

        g_api.tex2dSetPixels32(tex, arr);
        g_api.tex2dApply(tex, false);
        if (g_api.texSetWrapMode)   g_api.texSetWrapMode(tex, 1  );
        if (g_api.texSetFilterMode) g_api.texSetFilterMode(tex, 1  );
        return makeGc(tex);
    }

    inline bool ensureSharedResources() {
        if (!ensureShaders()) return false;

        bool needMatRebind = false;
        if (!readGc(g_assets.texAtlasGc)) {
            needMatRebind = true;
            freeGc(g_assets.texAtlasGc);
            g_assets.texAtlasGc = buildVfxAtlasTexture();
            if (!g_assets.texAtlasGc) return false;
        }

        bool is2x = false;
        void* sh = activeShader(is2x);
        if (!sh) return false;
        int rq = opt_esp_wallhack ? 4000 : 3100;

        void* mat = readGc(g_assets.matSharedGc);
        if (!mat) {
            freeGc(g_assets.matSharedGc);
            void* matKlass = g_api.findClass("UnityEngine", "Material");
            if (!matKlass) return false;
            mat = g_api.il2cppObjectNew(matKlass);
            if (!mat) return false;
            g_api.matCtorShader(mat, sh);
            g_api.matSetMainTexture(mat, readGc(g_assets.texAtlasGc));
            if (g_api.matSetRenderQueue) g_api.matSetRenderQueue(mat, rq);
            g_assets.matSharedGc = makeGc(mat);
            g_assets.lastWallhack = opt_esp_wallhack;
        } else if (needMatRebind || g_assets.lastWallhack != opt_esp_wallhack) {
            g_assets.lastWallhack = opt_esp_wallhack;
            g_api.matSetShader(mat, sh);
            g_api.matSetMainTexture(mat, readGc(g_assets.texAtlasGc));
            if (g_api.matSetRenderQueue) g_api.matSetRenderQueue(mat, rq);
        }

        if (!readGc(g_assets.meshGc) || !readGcManaged(g_assets.vArrGc) || !readGcManaged(g_assets.uvArrGc) || !readGcManaged(g_assets.cArrGc)) {
            void* oldM = readGc(g_assets.meshGc);
            if (oldM) g_api.objDestroy(oldM);
            freeGc(g_assets.meshGc);
            freeGc(g_assets.vArrGc);
            freeGc(g_assets.uvArrGc);
            freeGc(g_assets.cArrGc);

            void* meshKlass  = g_api.findClass("UnityEngine", "Mesh");
            void* vec3Klass  = g_api.findClass("UnityEngine", "Vector3");
            void* vec2Klass  = g_api.findClass("UnityEngine", "Vector2");
            void* col32Klass = g_api.findClass("UnityEngine", "Color32");
            void* intKlass   = g_api.findClass("System", "Int32");
            if (!meshKlass || !vec3Klass || !vec2Klass || !col32Klass || !intKlass) return false;

            void* mesh = g_api.il2cppObjectNew(meshKlass);
            if (!mesh) return false;
            g_api.meshCtor(mesh);

            void* vArr  = g_api.il2cppArrayNew(vec3Klass, 8);
            void* uvArr = g_api.il2cppArrayNew(vec2Klass, 8);
            void* cArr  = g_api.il2cppArrayNew(col32Klass, 8);
            void* tArr  = g_api.il2cppArrayNew(intKlass, 12);
            if (!vArr || !uvArr || !cArr || !tArr) return false;

            constexpr float HW = 1.32f;
            constexpr float HH = 1.02f;
            Vector3 initV[8] = {
                { -HW, -HH, 0.f }, { HW, -HH, 0.f }, { HW, HH, 0.f }, { -HW, HH, 0.f },
                { -HW, -0.22f, -0.01f }, { HW, -0.22f, -0.01f }, { HW, 0.22f, -0.01f }, { -HW, 0.22f, -0.01f }
            };
            UnityVec2 initUv[8] = {
                { 0.004f, 0.004f }, { 0.496f, 0.004f }, { 0.496f, 0.996f }, { 0.004f, 0.996f },
                { 0.504f, 0.508f }, { 0.996f, 0.508f }, { 0.996f, 0.992f }, { 0.504f, 0.992f }
            };
            int32_t tris[12] = { 0, 2, 1, 0, 3, 2, 4, 6, 5, 4, 7, 6 };

            memcpy(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(vArr) + 0x20), initV, sizeof(initV));
            memcpy(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(uvArr) + 0x20), initUv, sizeof(initUv));
            memcpy(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(tArr) + 0x20), tris, sizeof(tris));
            memset(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(cArr) + 0x20), 255, 32);

            g_api.meshSetVertices(mesh, vArr);
            g_api.meshSetUv(mesh, uvArr);
            g_api.meshSetColors32(mesh, cArr);
            g_api.meshSetTriangles(mesh, tArr);
            g_api.meshRecalcBounds(mesh);

            g_assets.meshGc = makeGc(mesh);
            g_assets.vArrGc = makeGcManaged(vArr);
            g_assets.uvArrGc = makeGcManaged(uvArr);
            g_assets.cArrGc = makeGcManaged(cArr);
            g_assets.lastStyle = -1;

            if (void* mfType = g_api.findType("UnityEngine", "MeshFilter")) {
                for (auto& kv : g_slots) {
                    if (void* tf = readGc(kv.second.tfGc)) {
                        void* mf = g_api.compGetComponent(tf, mfType);
                        if (mf && g_api.isValidObj(mf)) g_api.mfSetSharedMesh(mf, mesh);
                    }
                }
            }
        }
        return readGc(g_assets.meshGc) != nullptr && readGc(g_assets.matSharedGc) != nullptr;
    }

    inline void destroySlot(Slot& s) {
        void* go = readGc(s.goGc);
        if (go) g_api.objDestroy(go);
        freeGc(s.goGc);
        freeGc(s.tfGc);
    }

    inline void destroyAllSlots() {
        for (auto& kv : g_slots) {
            destroySlot(kv.second);
        }
        g_slots.clear();
    }

    inline void onRoomExit() {
        destroyAllSlots();
        g_assets.lastFrame = -1;
        g_assets.lastTickSec = 0.0;
        g_assets.hasCamPos = false;
    }

    inline Slot* getOrCreateSlot(int viewId) {
        auto it = g_slots.find(viewId);
        if (it != g_slots.end()) {
            if (readGc(it->second.goGc) && readGc(it->second.tfGc)) {
                return &it->second;
            }
            destroySlot(it->second);
            g_slots.erase(it);
        }
        if (g_slots.size() >= 32) return nullptr;
        if (!ensureSharedResources()) return nullptr;

        void* go = g_api.goCreatePrimitive(3  );
        if (!go || !g_api.isValidObj(go)) return nullptr;
        void* tf = g_api.goGetTransform(go);
        if (!tf || !g_api.isValidObj(tf)) {
            g_api.objDestroy(go);
            return nullptr;
        }

        void* colType = g_api.findType("UnityEngine", "Collider");
        if (colType) {
            void* col = g_api.compGetComponent(tf, colType);
            if (col && g_api.isValidObj(col)) g_api.colSetEnabled(col, false);
        }
        void* mfType = g_api.findType("UnityEngine", "MeshFilter");
        if (mfType) {
            void* mf = g_api.compGetComponent(tf, mfType);
            if (mf && g_api.isValidObj(mf)) g_api.mfSetSharedMesh(mf, readGc(g_assets.meshGc));
        }
        void* rendType = g_api.findType("UnityEngine", "Renderer");
        if (rendType) {
            void* rend = g_api.compGetComponent(tf, rendType);
            if (rend && g_api.isValidObj(rend)) {
                if (g_api.rendSetShadowCast)  g_api.rendSetShadowCast(rend, 0);
                if (g_api.rendSetRecvShadows) g_api.rendSetRecvShadows(rend, false);
                g_api.rendSetSharedMaterial(rend, readGc(g_assets.matSharedGc));
            }
        }

        Slot s{};
        s.viewId = viewId;
        s.lastSeenSec = nowSec();
        s.goGc = makeGc(go);
        s.tfGc = makeGc(tf);
        auto res = g_slots.emplace(viewId, s);
        return &res.first->second;
    }

    inline void onCarTick(int viewId, const Vector3& carPos, bool isLocal) {
        if (!opt_esp_enabled || viewId <= 0 || !apiReady()) return;

        float dx = 0.0f, dy = 0.0f, dz = 0.0f, dist = 0.0f;
        if (g_assets.hasCamPos) {
            dx = g_assets.camPos.x - carPos.x;
            dy = g_assets.camPos.y - (carPos.y + 0.85f);
            dz = g_assets.camPos.z - carPos.z;
            dist = sqrtf(dx * dx + dy * dy + dz * dz);
        }

        float maxD = clampf(opt_esp_max_dist, 50.0f, 2000.0f);
        bool shouldShow = (!isLocal || opt_esp_show_local) && (!g_assets.hasCamPos || dist <= maxD);

        Slot* slot = shouldShow ? getOrCreateSlot(viewId) : nullptr;
        if (!slot) {
            auto it = g_slots.find(viewId);
            if (it != g_slots.end()) {
                it->second.lastSeenSec = nowSec();
                if (it->second.visible) {
                    if (void* go = readGc(it->second.goGc)) g_api.goSetActive(go, false);
                    it->second.visible = false;
                }
            }
            return;
        }

        slot->lastSeenSec = nowSec();
        void* go = readGc(slot->goGc);
        void* tf = readGc(slot->tfGc);
        if (!go || !tf) return;

        if (!slot->visible) {
            g_api.goSetActive(go, true);
            slot->visible = true;
        }

        float baseSc = clampf(opt_esp_scale, 0.70f, 1.60f);
        float distComp = g_assets.hasCamPos ? clampf(1.0f + dist * 0.020f, 1.0f, 7.5f) : 1.0f;
        float sc = baseSc * distComp;

        g_api.tfSetPosition(tf, { carPos.x, carPos.y + 0.85f, carPos.z });
        g_api.tfSetLocalScale(tf, { sc, sc, sc });

        if (g_assets.hasCamPos && dist > 0.25f) {
            float horiz = hypotf(dx, dz);
            float yawDeg = atan2f(-dx, -dz) * 57.2957795f;
            float pitchDeg = atan2f(dy, horiz) * 57.2957795f;
            g_api.tfSetEuler(tf, { pitchDeg, yawDeg, 0.0f });
        }
    }

    inline void onMainTick() {
        if (!opt_esp_enabled) {
            if (!g_slots.empty()) destroyAllSlots();
            return;
        }
        if (!apiReady()) return;

        if (g_api.timeGetFrameCount) {
            int fc = g_api.timeGetFrameCount();
            if (fc == g_assets.lastFrame) return;
            g_assets.lastFrame = fc;
        }

        if (!ensureSharedResources()) return;

        double now = nowSec();
        double dt = (g_assets.lastTickSec > 0.0) ? (now - g_assets.lastTickSec) : 0.016;
        if (dt < 0.001 || dt > 0.15) dt = 0.016;
        g_assets.lastTickSec = now;
        g_assets.animTime += dt;
        float t = (float)g_assets.animTime;

        for (auto it = g_slots.begin(); it != g_slots.end();) {
            if ((now - it->second.lastSeenSec) > 1.25 || !readGc(it->second.goGc)) {
                destroySlot(it->second);
                it = g_slots.erase(it);
            } else {
                ++it;
            }
        }

        void* mesh = readGc(g_assets.meshGc);
        void* vArr = readGcManaged(g_assets.vArrGc);
        void* uvArr = readGcManaged(g_assets.uvArrGc);
        void* cArr = readGcManaged(g_assets.cArrGc);
        if (!mesh || !vArr || !uvArr || !cArr) return;

        int style = (opt_esp_style >= 0 && opt_esp_style <= 2) ? opt_esp_style : 0;

        constexpr float HW = 1.32f;
        constexpr float HH = 1.02f;
        Vector3* vp = reinterpret_cast<Vector3*>(reinterpret_cast<uintptr_t>(vArr) + 0x20);
        UnityVec2* uvp = reinterpret_cast<UnityVec2*>(reinterpret_cast<uintptr_t>(uvArr) + 0x20);

        float fxAlpha = 0.0f;
        float fxBright = 1.0f;

        if (style == 0) {

            float scanPhase = sinf(t * 2.3f);
            float scanY = scanPhase * (HH * 0.72f);
            float halfBand = 0.22f;
            float w = HW * 0.94f;
            vp[4] = { -w, scanY - halfBand, -0.01f };
            vp[5] = {  w, scanY - halfBand, -0.01f };
            vp[6] = {  w, scanY + halfBand, -0.01f };
            vp[7] = { -w, scanY + halfBand, -0.01f };
            if (g_assets.lastStyle != style) {
                uvp[4] = { 0.504f, 0.508f }; uvp[5] = { 0.996f, 0.508f };
                uvp[6] = { 0.996f, 0.992f }; uvp[7] = { 0.504f, 0.992f };
                g_api.meshSetUv(mesh, uvArr);
            }
            fxAlpha = 0.78f + 0.16f * cosf(t * 4.6f);
            fxBright = 1.18f;
        } else if (style == 1) {

            float p = fmodf(t * 0.95f, 1.0f);
            float expand = 1.0f + p * 0.34f;
            float w = HW * expand;
            float h = HH * expand;
            vp[4] = { -w, -h, 0.01f };
            vp[5] = {  w, -h, 0.01f };
            vp[6] = {  w,  h, 0.01f };
            vp[7] = { -w,  h, 0.01f };
            if (g_assets.lastStyle != style) {
                uvp[4] = { 0.504f, 0.008f }; uvp[5] = { 0.996f, 0.008f };
                uvp[6] = { 0.996f, 0.492f }; uvp[7] = { 0.504f, 0.492f };
                g_api.meshSetUv(mesh, uvArr);
            }
            fxAlpha = (1.0f - p) * (1.0f - p) * 0.92f;
            fxBright = 1.05f;
        } else {

            vp[4] = vp[5] = vp[6] = vp[7] = { 0.0f, 0.0f, 0.0f };
            fxAlpha = 0.0f;
        }
        g_assets.lastStyle = style;
        g_api.meshSetVertices(mesh, vArr);

        float cr = clampf(opt_esp_color.x, 0.0f, 1.0f);
        float cg = clampf(opt_esp_color.y, 0.0f, 1.0f);
        float cb = clampf(opt_esp_color.z, 0.0f, 1.0f);
        if (opt_esp_rainbow) {
            hsvToRgb(fmodf(t * 0.25f, 1.0f), 0.85f, 1.0f, cr, cg, cb);
        }

        bool is2x = false;
        activeShader(is2x);
        float colScale = is2x ? 0.52f : 1.0f;
        float mainBreath = (style == 2) ? (0.78f + 0.22f * sinf(t * 3.5f)) : 0.94f;

        uint8_t* cp = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(cArr) + 0x20);
        uint8_t mr = (uint8_t)lroundf(clampf(cr * colScale * 255.0f, 0.0f, 255.0f));
        uint8_t mg = (uint8_t)lroundf(clampf(cg * colScale * 255.0f, 0.0f, 255.0f));
        uint8_t mb = (uint8_t)lroundf(clampf(cb * colScale * 255.0f, 0.0f, 255.0f));
        uint8_t ma = (uint8_t)lroundf(clampf(mainBreath * (is2x ? 0.62f : 1.0f) * 255.0f, 0.0f, 255.0f));
        for (int i = 0; i < 4; ++i) {
            cp[i * 4 + 0] = mr;
            cp[i * 4 + 1] = mg;
            cp[i * 4 + 2] = mb;
            cp[i * 4 + 3] = ma;
        }

        uint8_t fr = (uint8_t)lroundf(clampf(cr * fxBright * colScale * 255.0f, 0.0f, 255.0f));
        uint8_t fg = (uint8_t)lroundf(clampf(cg * fxBright * colScale * 255.0f, 0.0f, 255.0f));
        uint8_t fb = (uint8_t)lroundf(clampf(cb * fxBright * colScale * 255.0f, 0.0f, 255.0f));
        uint8_t fa = (uint8_t)lroundf(clampf(fxAlpha * (is2x ? 0.62f : 1.0f) * 255.0f, 0.0f, 255.0f));
        for (int i = 4; i < 8; ++i) {
            cp[i * 4 + 0] = fr;
            cp[i * 4 + 1] = fg;
            cp[i * 4 + 2] = fb;
            cp[i * 4 + 3] = fa;
        }
        g_api.meshSetColors32(mesh, cArr);
    }

}
