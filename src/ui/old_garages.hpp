#ifndef ELEMENT_RRO_OLD_GARAGES_HPP
#define ELEMENT_RRO_OLD_GARAGES_HPP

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

namespace rro_old_garages {

using tco_spb::Vector2;
using garage_trees::gcTarget;
using garage_trees::gcPin;
using garage_trees::destroyGoHandle;
using garage_trees::loadTexturePng;
using garage_trees::createWinterStdMat;
using garage_trees::addChildMesh;

static constexpr int kMapTexCount = 9;

struct CachedOldGarageMat {
    uint32_t matGc     = 0;
    uint32_t origTexGc = 0;
    int      slot      = -1;
};

struct CachedOldGarageLight {
    uint32_t   lightGc       = 0;
    UnityColor origCol       = { 1, 1, 1, 1 };
    float      origIntensity = 1.0f;
};

struct OldGaragesState {
    bool     pakReady = false;

    uint32_t texPineGc = 0;
    uint32_t texMapGc[kMapTexCount] = { 0 };

    uint32_t matSnowbankGc = 0;
    uint32_t matBigPineGc  = 0;

    std::vector<std::pair<uint8_t, uint32_t>> chunks;
    uint32_t rootGoGc = 0;
    uint32_t mapGoGc  = 0;
    bool     spawnedWithColliders = false;

    bool matsCached  = false;
    bool matsApplied = false;
    std::vector<CachedOldGarageMat> mats;

    bool lightsCached   = false;
    bool lightsApplied  = false;
    bool lastUltraState = false;
    std::vector<CachedOldGarageLight> lights;

    uint32_t frameCounter = 0;
    bool     active       = false;
};

inline OldGaragesState g_state;

inline bool areAssetsReady() {
    if (!g_state.pakReady || g_state.chunks.empty()) return false;
    if (!gcTarget(g_state.matSnowbankGc) || !gcTarget(g_state.matBigPineGc)) return false;
    for (auto& kv : g_state.chunks) {
        if (!gcTarget(kv.second)) return false;
    }
    return true;
}

inline bool ensureOldGaragesLoaded() {
    if (areAssetsReady()) return true;
    if (!tco_spb::resolveApi()) return false;

    EpakData pak;
    if (!epakAcquireData(EPAK_OLD_GARAGES, pak)) {
        g_rro_ogr_status = "Загрузка Старых Гаражей...";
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
    freeGcHandle(&g_state.texPineGc);
    for (int i = 0; i < kMapTexCount; ++i) freeGcHandle(&g_state.texMapGc[i]);
    freeGcHandle(&g_state.matSnowbankGc);
    freeGcHandle(&g_state.matBigPineGc);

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

    const uint8_t* mapP[kMapTexCount] = { nullptr };
    uint32_t       mapL[kMapTexCount] = { 0 };
    for (int si = 0; si < kMapTexCount; ++si) {
        if (cur + 4 <= end) {
            uint32_t l = 0;
            memcpy(&l, cur, 4);
            cur += 4;
            if (l > 0 && cur + l <= end) {
                mapP[si] = cur;
                mapL[si] = l;
                cur += l;
            }
        }
    }

    static void (*s_texSetAniso)(void*, int) = nullptr;
    if (!s_texSetAniso && fn_il2cpp_resolve_icall) {
        s_texSetAniso = reinterpret_cast<void(*)(void*, int)>(
            fn_il2cpp_resolve_icall("UnityEngine.Texture::set_anisoLevel"));
    }

    void* texPine = loadTexturePng(pak.tex1.data(), pak.tex1.size(), false, 0);
    if (!texPine) return false;
    g_state.texPineGc = gcPin(texPine);

    for (int si = 0; si < kMapTexCount; ++si) {
        if (mapP[si] && mapL[si] > 0) {
            int wrap = (si == 4) ? 1 : 0;
            void* t = loadTexturePng(mapP[si], mapL[si], false, wrap);
            if (t) {
                if (s_texSetAniso && si <= 3) s_texSetAniso(t, 8);
                g_state.texMapGc[si] = gcPin(t);
            }
        }
    }

    void* texGround = gcTarget(g_state.texMapGc[1]);
    if (!texGround) return false;

    void* mSnow = createWinterStdMat(texGround, nullptr, nullptr, 0.0f, 0.20f, false, false, { 0, 0, 0, 0 }, 0.85f);

    void* mPine = createWinterStdMat(texPine, nullptr, nullptr, 0.0f, 0.20f, true, false, { 0, 0, 0, 0 }, 0.85f);
    if (!mSnow || !mPine) return false;

    if (api.Material_set_mainTextureScale) {
        api.Material_set_mainTextureScale(mSnow, { 300.0f, 200.0f }, nullptr);
    }

    g_state.matSnowbankGc = gcPin(mSnow);
    g_state.matBigPineGc  = gcPin(mPine);
    g_state.pakReady      = true;

    epakReleaseCpuRam(EPAK_OLD_GARAGES);
    return true;
}

inline void spawnOldGaragesRoot() {
    auto& api = tco_spb::g_api;
    static void* s_goKlass = nullptr;
    static void* s_mcType  = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_mcType)  s_mcType  = findTypeObject("UnityEngine", "MeshCollider");
    if (!s_goKlass) return;

    void* root = fn_il2cpp_object_new(s_goKlass);
    if (!root) return;
    api.GameObject_ctor_name(root, fn_il2cpp_string_new("ElementOldGarages"), nullptr);
    void* rootTf = api.GameObject_get_transform(root, nullptr);
    if (!rootTf) return;

    if (api.Transform_set_position) {
        api.Transform_set_position(rootTf, { 0.0f, 100.0f, 0.0f }, nullptr);
    }
    if (api.Transform_set_localScale) {
        api.Transform_set_localScale(rootTf, { 64.0f, 64.0f, 64.0f }, nullptr);
    }

    const bool withCol = opt_rro_ogr_colliders;
    for (auto& kv : g_state.chunks) {
        uint8_t tag = kv.first;
        void* mesh = gcTarget(kv.second);
        void* mat  = (tag == 1) ? gcTarget(g_state.matSnowbankGc) :
                     (tag == 2) ? gcTarget(g_state.matBigPineGc)  : nullptr;
        const char* nm = (tag == 1) ? "OG_Snowbanks" : "OG_BigPine";
        if (mesh && mat) {
            void* childGo = addChildMesh(rootTf, nm, mesh, mat);
            if (withCol && childGo && s_mcType && api.GameObject_AddComponent && api.MeshCollider_set_sharedMesh) {
                void* mc = api.GameObject_AddComponent(childGo, s_mcType, nullptr);
                if (mc) api.MeshCollider_set_sharedMesh(mc, mesh, nullptr);
            }
        }
    }

    g_state.spawnedWithColliders = withCol;
    g_state.rootGoGc = gcPin(root);
}

inline int classifyOldGarageMatSlot(const std::string& matName, const std::string& texName) {
    auto matchKeyCI = [](const std::string& s, const char* key) {
        size_t kl = strlen(key);
        if (s.size() < kl) return false;
        for (size_t i = 0; i < kl; ++i) {
            char a = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
            char b = static_cast<char>(tolower(static_cast<unsigned char>(key[i])));
            if (a != b) return false;
        }
        return s.size() == kl || s[kl] == ' ' || s[kl] == '(';
    };
    if (matchKeyCI(matName, "Garage_Road") || matchKeyCI(texName, "Garage_Road")) return 0;
    if (matchKeyCI(matName, "Garage_Ground") || matchKeyCI(texName, "Garage_Ground")) return 1;
    if (matchKeyCI(matName, "Garage_ashpalt") || matchKeyCI(texName, "Garage_Ashpalt") ||
        matchKeyCI(matName, "Garage_Asphalt") || matchKeyCI(texName, "Garage_Asphalt")) return 2;
    if (matchKeyCI(matName, "Garage_Rail") || matchKeyCI(texName, "Garage_Rail")) return 3;
    if (matchKeyCI(matName, "Garage_Atlas_Transperent_01") || matchKeyCI(texName, "Garage_Atlas_Transperent_01") ||
        matchKeyCI(matName, "Garage_Atlas_Transparent_01") || matchKeyCI(texName, "Garage_Atlas_Transparent_01")) return 4;
    if (matchKeyCI(matName, "Garage_Atlas_01") || matchKeyCI(texName, "Garage_Atlas_01")) return 5;
    if (matchKeyCI(matName, "Garage_Atlas_02") || matchKeyCI(texName, "Garage_Atlas_02")) return 6;
    if (matchKeyCI(matName, "Garage_Atlas_03") || matchKeyCI(texName, "Garage_Atlas_03")) return 7;
    if (matchKeyCI(matName, "Garage_Atlas_04") || matchKeyCI(texName, "Garage_Atlas_04")) return 8;
    return -1;
}

inline void restoreOldGaragesTextures() {
    if (!g_state.matsApplied) return;
    auto& api = tco_spb::g_api;
    for (auto& cm : g_state.mats) {
        void* mat = gcTarget(cm.matGc);
        void* tex = gcTarget(cm.origTexGc);
        if (!mat || !tex) continue;
        if (Material__SetTextureImpl && s_id_MainTex != -1) Material__SetTextureImpl(mat, s_id_MainTex, tex);
        if (api.Material_set_mainTexture) api.Material_set_mainTexture(mat, tex, nullptr);

        if (api.Material_set_mainTextureScale) {
            if (cm.slot == 1) api.Material_set_mainTextureScale(mat, { 360.0f, 240.0f }, nullptr);
            if (cm.slot == 2) api.Material_set_mainTextureScale(mat, { 80.0f,  160.0f }, nullptr);
        }
    }
    ultra_graphics::refreshWinterGarageRoadGloss(opt_rro_winter_garages);
    g_state.matsApplied = false;
}

inline void applyOldGaragesTextures(bool enable) {
    if (!enable) {
        restoreOldGaragesTextures();
        return;
    }
    void* slotTex[kMapTexCount] = { nullptr };
    bool anyTex = false;
    for (int i = 0; i < kMapTexCount; ++i) {
        slotTex[i] = gcTarget(g_state.texMapGc[i]);
        if (slotTex[i]) anyTex = true;
    }
    if (!anyTex) return;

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
            len <= 0 || len > 6000) {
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

            int slot = classifyOldGarageMatSlot(matNm, texNm);
            if (slot < 0 || slot >= kMapTexCount || !slotTex[slot]) continue;

            CachedOldGarageMat cm;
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
            if (cm.slot < 0 || cm.slot >= kMapTexCount) continue;
            void* mat = gcTarget(cm.matGc);
            void* newTex = slotTex[cm.slot];
            if (!mat || !newTex) continue;
            Material__SetTextureImpl(mat, s_id_MainTex, newTex);
            if (api.Material_set_mainTexture) api.Material_set_mainTexture(mat, newTex, nullptr);

            if (api.Material_set_mainTextureScale) {
                if (cm.slot == 1) api.Material_set_mainTextureScale(mat, { 300.0f, 200.0f }, nullptr);
                if (cm.slot == 2) api.Material_set_mainTextureScale(mat, { 20.0f,  40.0f  }, nullptr);
            }
        }
        ultra_graphics::refreshWinterGarageRoadGloss(true);
        g_state.matsApplied = true;
    }
}

inline void restoreOldGaragesLighting() {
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

inline void updateOldGaragesLighting(bool enable) {
    if (!enable) {
        restoreOldGaragesLighting();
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

            CachedOldGarageLight cl;
            cl.lightGc = gcPin(lt);
            api.Light_get_color_Injected(lt, &cl.origCol, nullptr);
            cl.origIntensity = api.Light_get_intensity(lt, nullptr);
            g_state.lights.push_back(cl);
        }
        g_state.lightsCached = !g_state.lights.empty();
    }

    bool ultraNow = opt_ultra_graphics;
    if ((!g_state.lightsApplied || g_state.lastUltraState != ultraNow) && g_state.lightsCached) {
        for (auto& cl : g_state.lights) {
            void* lt = gcTarget(cl.lightGc);
            if (!lt) continue;
            UnityColor nc = {
                cl.origCol.r * 0.90f,
                cl.origCol.g * 0.94f,
                std::fminf(1.0f, cl.origCol.b * 1.04f + 0.02f),
                1.0f
            };
            float targetInt = ultraNow
                ? std::fminf(cl.origIntensity * 0.78f, 0.92f)
                : std::fminf(cl.origIntensity * 0.86f, 1.00f);
            api.Light_set_color_Injected(lt, &nc, nullptr);
            api.Light_set_intensity(lt, targetInt, nullptr);
        }
        g_state.lastUltraState = ultraNow;
        g_state.lightsApplied  = true;
    }
}

inline void deactivateAll(const char* statusText) {
    restoreOldGaragesTextures();
    for (auto& cm : g_state.mats) {
        if (cm.matGc) freeGcHandle(&cm.matGc);
        if (cm.origTexGc) freeGcHandle(&cm.origTexGc);
    }
    g_state.mats.clear();
    g_state.matsCached = false;

    restoreOldGaragesLighting();
    for (auto& cl : g_state.lights) {
        if (cl.lightGc) freeGcHandle(&cl.lightGc);
    }
    g_state.lights.clear();
    g_state.lightsCached = false;

    if (g_state.mapGoGc) freeGcHandle(&g_state.mapGoGc);
    destroyGoHandle(g_state.rootGoGc);
    g_state.active = false;
    if (statusText) g_rro_ogr_status = statusText;
}

inline void resetOnRoomExit() {
    deactivateAll("Ожидание Гаражей");
}

inline void tick(void*  ) {
    if (!opt_rro_old_garages || opt_rro_winter_garages) {
        if (g_state.active || g_state.matsApplied || g_state.lightsApplied || gcTarget(g_state.rootGoGc)) {
            deactivateAll(opt_rro_winter_garages ? "Отключено (активны Новые)" : "Выключен");
        } else {
            g_rro_ogr_status = opt_rro_winter_garages ? "Отключено (активны Новые)" : "Выключен";
        }
        return;
    }

    ++g_state.frameCounter;
    if (!g_state.active) {
        if ((g_state.frameCounter % 20) != 0) return;
        if (!tco_spb::resolveApi() || !tco_spb::g_api.GameObject_Find) return;
        void* mapGo = tco_spb::g_api.GameObject_Find(fn_il2cpp_string_new("Garage_0022"), nullptr);
        if (!mapGo || !isNativeValidUnityObject(mapGo)) {
            g_rro_ogr_status = "Ожидание Гаражей";
            return;
        }
        g_state.mapGoGc = gcPin(mapGo);
    } else if (!gcTarget(g_state.mapGoGc)) {
        if (!tco_spb::resolveApi() || !tco_spb::g_api.GameObject_Find) return;
        void* mapGo = tco_spb::g_api.GameObject_Find(fn_il2cpp_string_new("Garage_0022"), nullptr);
        if (!mapGo || !isNativeValidUnityObject(mapGo)) {
            deactivateAll("Ожидание Гаражей");
            return;
        }
        g_state.mapGoGc = gcPin(mapGo);
    }

    if (!ensureOldGaragesLoaded()) return;

    g_state.active = true;

    if (opt_rro_ogr_deco) {
        if (gcTarget(g_state.rootGoGc) && g_state.spawnedWithColliders != opt_rro_ogr_colliders) {
            destroyGoHandle(g_state.rootGoGc);
        }
        if (!gcTarget(g_state.rootGoGc)) spawnOldGaragesRoot();
    } else {
        destroyGoHandle(g_state.rootGoGc);
    }

    applyOldGaragesTextures(opt_rro_ogr_textures);
    updateOldGaragesLighting(true);

    g_rro_ogr_status = "ВКЛ: Старые Новогодние Гаражи";
}

}

void resetRroOldGaragesOnRoomExit() {
    rro_old_garages::resetOnRoomExit();
}

#endif
