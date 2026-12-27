#ifndef ELEMENT_RRO_STADIUM_WINTER_HPP
#define ELEMENT_RRO_STADIUM_WINTER_HPP

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <utility>
#include <zlib.h>

#include "ui/config.hpp"
#include "ui/model_pack_loader.hpp"
#include "ui/tco_spb.hpp"
#include "ui/garage_trees.hpp"

namespace rro_winter_stadium {

using tco_spb::Vector2;
using garage_trees::gcTarget;
using garage_trees::gcPin;
using garage_trees::destroyGoHandle;
using garage_trees::wgNowMs;
using garage_trees::loadTexturePng;
using garage_trees::createWinterStdMat;
using garage_trees::addChildMesh;

struct CachedStadMat {
    uint32_t matGc     = 0;
    uint32_t origTexGc = 0;
    int      slot      = -1;
};

struct CachedStadLight {
    uint32_t   lightGc       = 0;
    UnityColor origCol       = { 1, 1, 1, 1 };
    float      origIntensity = 1.0f;
};

struct WinterStadiumState {
    bool     pakReady = false;

    uint32_t texAlbGc   = 0;
    uint32_t texMgGc    = 0;
    uint32_t texNrmGc   = 0;
    uint32_t texGrassGc = 0;
    uint32_t texRedGc   = 0;
    uint32_t texStadGc  = 0;
    uint32_t texTrampGc = 0;

    uint32_t matSnowFadeGc = 0;
    uint32_t matCutGc      = 0;
    uint32_t matMatGc      = 0;
    uint32_t matGlsGc      = 0;
    uint32_t matGoldGc     = 0;
    uint32_t matMulGc      = 0;

    std::vector<std::pair<uint8_t, uint32_t>> chunks;
    uint32_t rootGoGc     = 0;
    uint32_t stadGoGc     = 0;
    uint32_t emisPropGc   = 0;

    bool matsCached  = false;
    bool matsApplied = false;
    std::vector<CachedStadMat> mats;

    bool lightsCached  = false;
    bool lightsApplied = false;
    std::vector<CachedStadLight> lights;

    uint64_t lastTwinkleMs  = 0;
    bool     staticEmisSet  = false;
    uint32_t frameCounter   = 0;
    bool     active         = false;
};

inline WinterStadiumState g_state;

inline bool areAssetsReady() {
    if (!g_state.pakReady || g_state.chunks.empty()) return false;
    if (!gcTarget(g_state.matCutGc) || !gcTarget(g_state.matMatGc) ||
        !gcTarget(g_state.matGlsGc) || !gcTarget(g_state.matGoldGc) ||
        !gcTarget(g_state.matMulGc)) {
        return false;
    }
    for (auto& kv : g_state.chunks) {
        if (!gcTarget(kv.second)) return false;
    }
    return true;
}

inline bool ensureStadiumWinterLoaded() {
    if (areAssetsReady()) return true;
    if (!tco_spb::resolveApi()) return false;

    EpakData pak;
    if (!epakAcquireData(EPAK_WINTER_STADIUM, pak)) {
        g_rro_wst_status = "Загрузка зимнего пака...";
        return false;
    }
    if (pak.geomZlib.empty() || pak.geomRawSize == 0 || pak.tex1.empty()) {
        return false;
    }

    void* meshKlass  = findClassByName("UnityEngine", "Mesh");
    void* vec3Klass  = findClassByName("UnityEngine", "Vector3");
    void* vec4Klass  = findClassByName("UnityEngine", "Vector4");
    void* vec2Klass  = findClassByName("UnityEngine", "Vector2");
    void* int32Klass = findClassByName("System", "Int32");
    if (!meshKlass || !vec3Klass || !vec2Klass || !int32Klass || !fn_il2cpp_object_new || !fn_il2cpp_array_new) {
        return false;
    }

    std::vector<uint8_t> raw(pak.geomRawSize);
    uLongf destLen = static_cast<uLongf>(pak.geomRawSize);
    if (uncompress(raw.data(), &destLen, pak.geomZlib.data(), static_cast<uLong>(pak.geomZlib.size())) != Z_OK) {
        return false;
    }

    for (auto& kv : g_state.chunks) freeGcHandle(&kv.second);
    g_state.chunks.clear();
    freeGcHandle(&g_state.texAlbGc);
    freeGcHandle(&g_state.texMgGc);
    freeGcHandle(&g_state.texNrmGc);
    freeGcHandle(&g_state.texGrassGc);
    freeGcHandle(&g_state.texRedGc);
    freeGcHandle(&g_state.texStadGc);
    freeGcHandle(&g_state.texTrampGc);
    freeGcHandle(&g_state.matSnowFadeGc);
    freeGcHandle(&g_state.matCutGc);
    freeGcHandle(&g_state.matMatGc);
    freeGcHandle(&g_state.matGlsGc);
    freeGcHandle(&g_state.matGoldGc);
    freeGcHandle(&g_state.matMulGc);
    freeGcHandle(&g_state.emisPropGc);

    const bool isPbrV2 = (pak.flags == 2);
    const uint8_t* cur = raw.data();
    const uint8_t* end = raw.data() + destLen;
    if (cur + 4 > end) return false;
    uint32_t numChunks = 0;
    memcpy(&numChunks, cur, 4);
    cur += 4;
    if (numChunks == 0 || numChunks > 32) return false;

    auto& api = tco_spb::g_api;
    for (uint32_t ci = 0; ci < numChunks; ++ci) {
        if (cur + 9 > end) return false;
        uint8_t tag = cur[0];
        uint32_t vc = 0, ic = 0;
        memcpy(&vc, cur + 1, 4);
        memcpy(&ic, cur + 5, 4);
        cur += 9;

        size_t tanBytes = isPbrV2 ? (size_t)vc * 4 : 0;
        size_t need = (size_t)vc * 6 + (size_t)vc * 3 + tanBytes + (size_t)vc * 8 + (size_t)ic * 2;
        if (cur + need > end) return false;

        void* mesh = fn_il2cpp_object_new(meshKlass);
        if (!mesh) return false;
        api.Mesh_ctor(mesh, nullptr);

        void* vArr   = fn_il2cpp_array_new(vec3Klass, (int)vc);
        void* nArr   = fn_il2cpp_array_new(vec3Klass, (int)vc);
        void* uvArr  = fn_il2cpp_array_new(vec2Klass, (int)vc);
        void* tArr   = fn_il2cpp_array_new(int32Klass, (int)ic);
        void* tanArr = (isPbrV2 && vec4Klass && api.Mesh_set_tangents) ? fn_il2cpp_array_new(vec4Klass, (int)vc) : nullptr;
        if (!vArr || !nArr || !uvArr || !tArr) return false;

        float*   vp  = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(vArr) + 0x20);
        float*   np  = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(nArr) + 0x20);
        float*   uvp = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(uvArr) + 0x20);
        int32_t* tp  = reinterpret_cast<int32_t*>(reinterpret_cast<uintptr_t>(tArr) + 0x20);

        const int16_t* posSrc = reinterpret_cast<const int16_t*>(cur);
        cur += (size_t)vc * 6;
        for (uint32_t i = 0; i < vc * 3; ++i) vp[i] = static_cast<float>(posSrc[i]) * (1.0f / 4096.0f);

        const int8_t* nSrc = reinterpret_cast<const int8_t*>(cur);
        cur += (size_t)vc * 3;
        for (uint32_t i = 0; i < vc; ++i) {
            float nx = (float)nSrc[i * 3 + 0] * (1.0f / 127.0f);
            float ny = (float)nSrc[i * 3 + 1] * (1.0f / 127.0f);
            float nz = (float)nSrc[i * 3 + 2] * (1.0f / 127.0f);
            float l = sqrtf(nx * nx + ny * ny + nz * nz);
            if (l > 1e-4f) { float inv = 1.0f / l; nx *= inv; ny *= inv; nz *= inv; }
            else { nx = 0.0f; ny = 1.0f; nz = 0.0f; }
            np[i * 3 + 0] = nx; np[i * 3 + 1] = ny; np[i * 3 + 2] = nz;
        }

        if (isPbrV2) {
            const int8_t* tanSrc = reinterpret_cast<const int8_t*>(cur);
            cur += (size_t)vc * 4;
            if (tanArr) {
                float* tanP = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(tanArr) + 0x20);
                for (uint32_t i = 0; i < vc; ++i) {
                    tanP[i * 4 + 0] = (float)tanSrc[i * 4 + 0] * (1.0f / 127.0f);
                    tanP[i * 4 + 1] = (float)tanSrc[i * 4 + 1] * (1.0f / 127.0f);
                    tanP[i * 4 + 2] = (float)tanSrc[i * 4 + 2] * (1.0f / 127.0f);
                    tanP[i * 4 + 3] = (tanSrc[i * 4 + 3] < 0) ? -1.0f : 1.0f;
                }
            }
        }

        memcpy(uvp, cur, (size_t)vc * 8);
        cur += (size_t)vc * 8;

        const uint16_t* idxSrc = reinterpret_cast<const uint16_t*>(cur);
        cur += (size_t)ic * 2;
        for (uint32_t i = 0; i < ic; ++i) tp[i] = static_cast<int32_t>(idxSrc[i]);

        api.Mesh_set_vertices(mesh, vArr, nullptr);
        api.Mesh_set_normals(mesh, nArr, nullptr);
        api.Mesh_set_uv(mesh, uvArr, nullptr);
        if (tanArr && api.Mesh_set_tangents) api.Mesh_set_tangents(mesh, tanArr, nullptr);
        api.Mesh_set_triangles(mesh, tArr, nullptr);
        if (api.Mesh_RecalculateBounds) api.Mesh_RecalculateBounds(mesh, nullptr);

        uint32_t mGc = gcPin(mesh);
        if (!mGc) return false;
        g_state.chunks.push_back({ tag, mGc });
    }

    const uint8_t* t3P = nullptr; uint32_t t3L = 0;
    const uint8_t* t4P = nullptr; uint32_t t4L = 0;
    const uint8_t* t5P = nullptr; uint32_t t5L = 0;
    const uint8_t* t6P = nullptr; uint32_t t6L = 0;
    const uint8_t* t7P = nullptr; uint32_t t7L = 0;
    auto readOptPng = [&](const uint8_t*& outP, uint32_t& outL) {
        if (cur + 4 <= end) {
            uint32_t l = 0;
            memcpy(&l, cur, 4);
            cur += 4;
            if (l > 0 && cur + l <= end) {
                outP = cur; outL = l;
                cur += l;
            }
        }
    };
    if (isPbrV2) {
        readOptPng(t3P, t3L);
        readOptPng(t4P, t4L);
        readOptPng(t5P, t5L);
        readOptPng(t6P, t6L);
        readOptPng(t7P, t7L);
    }

    void* texAlb   = loadTexturePng(pak.tex1.data(), pak.tex1.size(), false, 1);
    void* texMg    = !pak.tex2.empty() ? loadTexturePng(pak.tex2.data(), pak.tex2.size(), true, 1) : nullptr;
    void* texNrm   = (t3P && t3L > 0) ? loadTexturePng(t3P, t3L, true, 1) : nullptr;
    void* texGrass = (t4P && t4L > 0) ? loadTexturePng(t4P, t4L, false, 0) : nullptr;
    void* texRed   = (t5P && t5L > 0) ? loadTexturePng(t5P, t5L, false, 0) : nullptr;
    void* texStad  = (t6P && t6L > 0) ? loadTexturePng(t6P, t6L, false, 0) : nullptr;
    void* texTramp = (t7P && t7L > 0) ? loadTexturePng(t7P, t7L, false, 0) : nullptr;
    if (!texAlb) return false;

    g_state.texAlbGc = gcPin(texAlb);
    if (texMg)    g_state.texMgGc    = gcPin(texMg);
    if (texNrm)   g_state.texNrmGc   = gcPin(texNrm);
    if (texGrass) g_state.texGrassGc = gcPin(texGrass);
    if (texRed)   g_state.texRedGc   = gcPin(texRed);
    if (texStad)  g_state.texStadGc  = gcPin(texStad);
    if (texTramp) g_state.texTrampGc = gcPin(texTramp);

    void* mFade = createWinterStdMat(texAlb, texNrm, texMg, 0.02f, 0.36f, false, false, {0,0,0,0}, 0.80f, true);
    void* mCut  = createWinterStdMat(texAlb, texNrm, texMg, 0.0f,  0.30f, true,  false, {0,0,0,0}, 0.90f);
    void* mMat  = createWinterStdMat(texAlb, texNrm, texMg, 0.04f, 0.34f, false, false, {0,0,0,0}, 0.95f);
    void* mGls  = createWinterStdMat(texAlb, texNrm, texMg, 0.35f, 0.88f, false, false, {0,0,0,0}, 0.70f);
    void* mGold = createWinterStdMat(texAlb, nullptr, nullptr, 0.05f, 0.55f, false, true, { 1.38f, 1.35f, 1.24f, 1.0f });
    void* mMul  = createWinterStdMat(texAlb, nullptr, nullptr, 0.05f, 0.55f, false, true, { 1.32f, 1.32f, 1.32f, 1.0f });
    if (!mCut || !mMat || !mGls || !mGold || !mMul) return false;

    if (mFade) g_state.matSnowFadeGc = gcPin(mFade);
    g_state.matCutGc      = gcPin(mCut);
    g_state.matMatGc      = gcPin(mMat);
    g_state.matGlsGc      = gcPin(mGls);
    g_state.matGoldGc     = gcPin(mGold);
    g_state.matMulGc      = gcPin(mMul);

    void* emisStr = fn_il2cpp_string_new("_EmissionColor");
    if (emisStr) g_state.emisPropGc = gcPin(emisStr);

    g_state.lastTwinkleMs = 0;
    g_state.staticEmisSet = false;
    g_state.pakReady      = true;

    epakReleaseCpuRam(EPAK_WINTER_STADIUM);
    return true;
}

inline void spawnWinterStadiumRoot() {
    auto& api = tco_spb::g_api;
    static void* s_goKlass = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_goKlass) return;

    void* root = fn_il2cpp_object_new(s_goKlass);
    if (!root) return;
    api.GameObject_ctor_name(root, fn_il2cpp_string_new("ElementWinterStadium"), nullptr);
    void* rootTf = api.GameObject_get_transform(root, nullptr);
    if (!rootTf) return;

    if (api.Transform_set_position) {
        api.Transform_set_position(rootTf, { -33.08f, 49.47f, -301.52f }, nullptr);
    }
    if (api.Transform_set_localScale) {
        api.Transform_set_localScale(rootTf, { 22.0f, 22.0f, 22.0f }, nullptr);
    }

    for (auto& kv : g_state.chunks) {
        uint8_t tag = kv.first;
        void* mesh = gcTarget(kv.second);
        void* mat = nullptr;
        const char* nm = "WST_Chunk";
        switch (tag) {
            case 4:  mat = gcTarget(g_state.matSnowFadeGc); nm = "WST_SnowSkirt";       break;
            case 5:  mat = gcTarget(g_state.matCutGc);      nm = "WST_FoliageArch";     break;
            case 7:  mat = gcTarget(g_state.matMatGc);      nm = "WST_MatteProps";      break;
            case 8:  mat = gcTarget(g_state.matGlsGc);      nm = "WST_OrnsGiftsCanes";  break;
            case 9:  mat = gcTarget(g_state.matGoldGc);     nm = "WST_LightsGold";      break;
            case 20: mat = gcTarget(g_state.matMulGc);      nm = "WST_LightsMulti";     break;
            default: break;
        }
        if (mesh && mat) addChildMesh(rootTf, nm, mesh, mat);
    }

    g_state.rootGoGc = gcPin(root);
}

inline int classifyStadiumMatSlot(const std::string& matName, const std::string& texName) {
    auto matchKey = [](const std::string& s, const char* key) {
        if (s == key) return true;
        size_t kl = strlen(key);
        return s.size() > kl && s.compare(0, kl, key) == 0 && (s[kl] == ' ' || s[kl] == '(');
    };
    if (matchKey(matName, "Grass") || matchKey(texName, "GrassTile")) return 0;
    if (matchKey(matName, "Ground") || matchKey(matName, "Red") || matchKey(matName, "RedTile") ||
        matchKey(texName, "RedTile")) {
        return 1;
    }
    if (matchKey(matName, "StadiunAtlas_BaseColor") || matchKey(texName, "StadiunAtlas_BaseColor")) return 2;
    if (matchKey(matName, "Tramplin_Atlas_01") || matchKey(matName, "Tramplin_Atlas_02") ||
        matchKey(texName, "Tramplin_Atlas_02")) {
        return 3;
    }
    return -1;
}

inline void restoreStadiumTextures() {
    if (!g_state.matsApplied) return;
    auto& api = tco_spb::g_api;
    for (auto& cm : g_state.mats) {
        void* mat = gcTarget(cm.matGc);
        void* tex = gcTarget(cm.origTexGc);
        if (!mat || !tex) continue;
        if (Material__SetTextureImpl && s_id_MainTex != -1) Material__SetTextureImpl(mat, s_id_MainTex, tex);
        if (api.Material_set_mainTexture) api.Material_set_mainTexture(mat, tex, nullptr);
    }
    g_state.matsApplied = false;
}

inline void applyStadiumTextures(bool enable) {
    if (!enable) {
        restoreStadiumTextures();
        return;
    }
    void* slotTex[4] = {
        gcTarget(g_state.texGrassGc),
        gcTarget(g_state.texRedGc),
        gcTarget(g_state.texStadGc),
        gcTarget(g_state.texTrampGc)
    };
    if (!slotTex[0] && !slotTex[1] && !slotTex[2] && !slotTex[3]) return;

    initRenderPointers();
    cacheShaderProperties();
    if (!Resources__FindObjectsOfTypeAll || !Material__GetTextureImpl || !Material__SetTextureImpl || s_id_MainTex == -1) {
        return;
    }

    if (!g_state.matsCached) {
        void* matType = findTypeObject("UnityEngine", "Material");
        if (!matType) return;
        void* arr = Resources__FindObjectsOfTypeAll(matType);
        int len = 0;
        if (!arr || !isValidPtr((uintptr_t)arr) ||
            KittyMemory::memRead(&len, reinterpret_cast<const void*>((uintptr_t)arr + 0x18), sizeof(int)) != KittyMemory::SUCCESS ||
            len <= 0 || len > 5000) {
            return;
        }
        for (int i = 0; i < len; ++i) {
            void* m = nullptr;
            KittyMemory::memRead(&m, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + (size_t)i * sizeof(void*)), sizeof(void*));
            if (!m || !isNativeValidUnityObject(m) || !Object__GetName) continue;
            void* nmObj = Object__GetName(m);
            std::string matNm = (nmObj && isValidPtr((uintptr_t)nmObj)) ? readMonoString((uintptr_t)nmObj) : "";

            void* origTex = Material__GetTextureImpl(m, s_id_MainTex);
            if (!origTex || !isNativeValidUnityObject(origTex)) continue;
            void* tNmObj = Object__GetName(origTex);
            std::string texNm = (tNmObj && isValidPtr((uintptr_t)tNmObj)) ? readMonoString((uintptr_t)tNmObj) : "";

            int slot = classifyStadiumMatSlot(matNm, texNm);
            if (slot < 0 || !slotTex[slot]) continue;

            CachedStadMat cm;
            cm.matGc     = gcPin(m);
            cm.origTexGc = gcPin(origTex);
            cm.slot      = slot;
            g_state.mats.push_back(cm);
        }
        g_state.matsCached = !g_state.mats.empty();
    }

    if (!g_state.matsApplied && g_state.matsCached) {
        auto& api = tco_spb::g_api;
        for (auto& cm : g_state.mats) {
            if (cm.slot < 0 || cm.slot > 3) continue;
            void* mat = gcTarget(cm.matGc);
            void* newTex = slotTex[cm.slot];
            if (!mat || !newTex) continue;
            Material__SetTextureImpl(mat, s_id_MainTex, newTex);
            if (api.Material_set_mainTexture) api.Material_set_mainTexture(mat, newTex, nullptr);
        }
        g_state.matsApplied = true;
    }
}

inline void restoreStadiumLighting() {
    if (!g_state.lightsApplied) return;
    auto& api = tco_spb::g_api;
    for (auto& cl : g_state.lights) {
        void* lt = gcTarget(cl.lightGc);
        if (!lt) continue;
        if (api.Light_set_color_Injected) {
            UnityColor col = cl.origCol;
            api.Light_set_color_Injected(lt, &col, nullptr);
        }
        if (api.Light_set_intensity) api.Light_set_intensity(lt, cl.origIntensity, nullptr);
    }
    g_state.lightsApplied = false;
}

inline void updateStadiumLighting(bool enable) {
    if (!enable) {
        restoreStadiumLighting();
        return;
    }
    auto& api = tco_spb::g_api;
    if (!api.Object_FindObjectsOfType || !api.Light_get_type ||
        !api.Light_get_color_Injected || !api.Light_set_color_Injected ||
        !api.Light_get_intensity || !api.Light_set_intensity) {
        return;
    }

    if (!g_state.lightsCached) {
        void* lightType = findTypeObject("UnityEngine", "Light");
        if (!lightType) return;
        void* arr = api.Object_FindObjectsOfType(lightType, false, nullptr);
        int len = 0;
        if (!arr || !isValidPtr((uintptr_t)arr) ||
            KittyMemory::memRead(&len, reinterpret_cast<const void*>((uintptr_t)arr + 0x18), sizeof(int)) != KittyMemory::SUCCESS ||
            len <= 0 || len > 128) {
            return;
        }
        for (int i = 0; i < len; ++i) {
            void* lt = nullptr;
            KittyMemory::memRead(&lt, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + (size_t)i * sizeof(void*)), sizeof(void*));
            if (!lt || !isNativeValidUnityObject(lt)) continue;
            if (api.Light_get_type(lt, nullptr) != 1  ) continue;

            CachedStadLight cl;
            cl.lightGc = gcPin(lt);
            api.Light_get_color_Injected(lt, &cl.origCol, nullptr);
            cl.origIntensity = api.Light_get_intensity(lt, nullptr);
            g_state.lights.push_back(cl);
        }
        g_state.lightsCached = !g_state.lights.empty();
    }

    if (!g_state.lightsApplied && g_state.lightsCached) {
        for (auto& cl : g_state.lights) {
            void* lt = gcTarget(cl.lightGc);
            if (!lt) continue;
            UnityColor nc = {
                cl.origCol.r * 0.90f,
                cl.origCol.g * 0.95f,
                std::fminf(1.0f, cl.origCol.b * 1.06f + 0.03f),
                1.0f
            };
            api.Light_set_color_Injected(lt, &nc, nullptr);
            api.Light_set_intensity(lt, cl.origIntensity * 0.92f, nullptr);
        }
        g_state.lightsApplied = true;
    }
}

inline void deactivateAll(const char* statusText) {
    restoreStadiumTextures();
    for (auto& cm : g_state.mats) {
        if (cm.matGc) freeGcHandle(&cm.matGc);
        if (cm.origTexGc) freeGcHandle(&cm.origTexGc);
    }
    g_state.mats.clear();
    g_state.matsCached = false;

    restoreStadiumLighting();
    for (auto& cl : g_state.lights) {
        if (cl.lightGc) freeGcHandle(&cl.lightGc);
    }
    g_state.lights.clear();
    g_state.lightsCached = false;

    if (g_state.stadGoGc) freeGcHandle(&g_state.stadGoGc);
    destroyGoHandle(g_state.rootGoGc);
    g_state.lastTwinkleMs = 0;
    g_state.staticEmisSet = false;
    g_state.active        = false;
    if (statusText) g_rro_wst_status = statusText;
}

inline void resetOnRoomExit() {
    deactivateAll("Ожидание Стадиона");
}

inline void tick(void*  ) {
    if (!opt_rro_winter_stadium || opt_tco_stadium) {
        if (g_state.active || g_state.matsApplied || g_state.lightsApplied || gcTarget(g_state.rootGoGc)) {
            deactivateAll(opt_tco_stadium ? "Отключено (активен TCO)" : "Выключен");
        } else {
            g_rro_wst_status = opt_tco_stadium ? "Отключено (активен TCO)" : "Выключен";
        }
        return;
    }

    ++g_state.frameCounter;
    if (!g_state.active) {
        if ((g_state.frameCounter % 20) != 0) return;
        if (!tco_spb::resolveApi() || !tco_spb::g_api.GameObject_Find) return;
        void* stadGo = tco_spb::g_api.GameObject_Find(fn_il2cpp_string_new("StadiumSmallNew"), nullptr);
        if (!stadGo || !isNativeValidUnityObject(stadGo)) {
            g_rro_wst_status = "Ожидание Стадиона";
            return;
        }
        g_state.stadGoGc = gcPin(stadGo);
    } else if (!gcTarget(g_state.stadGoGc)) {

        if (!tco_spb::resolveApi() || !tco_spb::g_api.GameObject_Find) return;
        void* stadGo = tco_spb::g_api.GameObject_Find(fn_il2cpp_string_new("StadiumSmallNew"), nullptr);
        if (!stadGo || !isNativeValidUnityObject(stadGo)) {
            deactivateAll("Ожидание Стадиона");
            return;
        }
        g_state.stadGoGc = gcPin(stadGo);
    }

    if (!ensureStadiumWinterLoaded()) return;

    g_state.active = true;

    if (opt_rro_wst_deco) {
        if (!gcTarget(g_state.rootGoGc)) spawnWinterStadiumRoot();
    } else {
        destroyGoHandle(g_state.rootGoGc);
    }

    auto& api = tco_spb::g_api;
    if (opt_rro_wst_deco && api.Material_SetColor) {
        void* mGold    = gcTarget(g_state.matGoldGc);
        void* mMul     = gcTarget(g_state.matMulGc);
        void* emisProp = gcTarget(g_state.emisPropGc);
        if (emisProp) {
            if (opt_rro_wst_twinkle) {
                uint64_t nowMs = wgNowMs();
                if (nowMs - g_state.lastTwinkleMs >= 66ULL) {
                    float t = (float)(nowMs % 600000ULL) * 0.001f;
                    float gGlow = 1.12f + 0.34f * sinf(t * 2.1f);
                    float mGlow = 1.10f + 0.32f * cosf(t * 1.7f + 0.8f);
                    if (mGold) api.Material_SetColor(mGold, emisProp, { gGlow, gGlow * 0.96f, gGlow * 0.88f, 1.0f }, nullptr);
                    if (mMul)  api.Material_SetColor(mMul,  emisProp, { mGlow, mGlow, mGlow, 1.0f }, nullptr);
                    g_state.lastTwinkleMs = nowMs;
                    g_state.staticEmisSet = false;
                }
            } else if (!g_state.staticEmisSet) {
                if (mGold) api.Material_SetColor(mGold, emisProp, { 1.32f, 1.28f, 1.18f, 1.0f }, nullptr);
                if (mMul)  api.Material_SetColor(mMul,  emisProp, { 1.26f, 1.26f, 1.26f, 1.0f }, nullptr);
                g_state.staticEmisSet = true;
            }
        }
    }

    applyStadiumTextures(opt_rro_wst_textures);
    updateStadiumLighting(true);

    g_rro_wst_status = "ВКЛ: Примёрзший Стадион RRO";
}

}

void resetRroWinterStadiumOnRoomExit() {
    rro_winter_stadium::resetOnRoomExit();
}

#endif
