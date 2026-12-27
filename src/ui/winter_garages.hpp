#ifndef ELEMENT_RRO_WINTER_GARAGES_HPP
#define ELEMENT_RRO_WINTER_GARAGES_HPP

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

namespace rro_winter_garages {

using tco_spb::Vector2;
using garage_trees::gcTarget;
using garage_trees::gcPin;
using garage_trees::destroyGoHandle;
using garage_trees::wgNowMs;
using garage_trees::loadTexturePng;
using garage_trees::createWinterStdMat;
using garage_trees::addChildMesh;
using garage_trees::buildMeshFromArrays;

static constexpr int kMapTexCount = 9;

struct CachedGarageMat {
    uint32_t matGc     = 0;
    uint32_t origTexGc = 0;
    int      slot      = -1;
};

struct CachedGarageLight {
    uint32_t   lightGc       = 0;
    UnityColor origCol       = { 1, 1, 1, 1 };
    float      origIntensity = 1.0f;
};

struct OutdoorFlake {
    uint32_t tfGc  = 0;
    float ox       = 0.0f;
    float oy       = 0.0f;
    float oz       = 0.0f;
    float speed    = 1.2f;
    float phase    = 0.0f;
    float amp      = 0.45f;
    float scale    = 0.11f;
};

struct WinterGaragesState {
    bool     pakReady = false;

    uint32_t texAlbGc  = 0;
    uint32_t texMgGc   = 0;
    uint32_t texNrmGc  = 0;
    uint32_t texHaloGc = 0;
    uint32_t texMapGc[kMapTexCount] = { 0 };

    uint32_t matIceFadeGc   = 0;
    uint32_t matCutGc       = 0;
    uint32_t matSnowDriftGc = 0;
    uint32_t matMatGc       = 0;
    uint32_t matGlsGc       = 0;
    uint32_t matGoldGc      = 0;
    uint32_t matMulGc       = 0;
    uint32_t matHaloGoldGc  = 0;
    uint32_t matHaloMulGc   = 0;

    std::vector<std::pair<uint8_t, uint32_t>> chunks;
    uint32_t rootGoGc     = 0;
    uint32_t snowIceGoGc  = 0;
    uint32_t mapGoGc      = 0;
    uint32_t emisPropGc   = 0;
    uint32_t tintPropGc   = 0;

    uint32_t flakeMeshGc  = 0;
    uint32_t flakeMatGc   = 0;
    uint32_t flakeRootGc  = 0;
    std::vector<OutdoorFlake> flakes;
    uint64_t lastSnowMs   = 0;

    bool matsCached  = false;
    bool matsApplied = false;
    std::vector<CachedGarageMat> mats;

    bool lightsCached   = false;
    bool lightsApplied  = false;
    bool lastUltraState = false;
    std::vector<CachedGarageLight> lights;

    uint64_t lastTwinkleMs = 0;
    bool     staticEmisSet = false;
    uint32_t frameCounter  = 0;
    bool     active        = false;
};

inline WinterGaragesState g_state;

inline void* createAdditiveHaloMat(void* haloTex, UnityColor tint, int renderQueue = 3100) {
    auto& api = tco_spb::g_api;
    if (!api.Shader_Find || !api.Material_ctor_shader) return nullptr;
    void* sh = api.Shader_Find(fn_il2cpp_string_new("Legacy Shaders/Particles/Additive"), nullptr);
    if (!sh) sh = api.Shader_Find(fn_il2cpp_string_new("Mobile/Particles/Additive"), nullptr);
    if (!sh) sh = api.Shader_Find(fn_il2cpp_string_new("Legacy Shaders/Particles/Additive (Soft)"), nullptr);
    if (!sh) return nullptr;

    void* matKlass = findClassByName("UnityEngine", "Material");
    if (!matKlass) return nullptr;
    void* mat = fn_il2cpp_object_new(matKlass);
    if (!mat) return nullptr;
    api.Material_ctor_shader(mat, sh, nullptr);

    if (haloTex && api.Material_set_mainTexture) api.Material_set_mainTexture(mat, haloTex, nullptr);
    if (haloTex && api.Material_SetTexture)      api.Material_SetTexture(mat, fn_il2cpp_string_new("_MainTex"), haloTex, nullptr);
    if (api.Material_SetColor) {
        api.Material_SetColor(mat, fn_il2cpp_string_new("_TintColor"), tint, nullptr);
        api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), tint, nullptr);
    }
    if (api.Material_set_renderQueue) api.Material_set_renderQueue(mat, renderQueue, nullptr);
    return mat;
}

inline void addFestivePointLight(void* parentTf, const char* name, Vector3 worldPos, UnityColor col, float intensity, float range) {
    auto& api = tco_spb::g_api;
    static void* s_goKlass   = nullptr;
    static void* s_lightType = nullptr;
    static void (*s_lightSetRenderMode)(void*, int, void*) = nullptr;
    static void (*s_lightSetRange)(void*, float) = nullptr;
    static void (*s_lightSetType)(void*, int) = nullptr;
    static bool  s_lightIcallsChecked = false;

    if (!s_goKlass)   s_goKlass   = findClassByName("UnityEngine", "GameObject");
    if (!s_lightType) s_lightType = findTypeObject("UnityEngine", "Light");
    if (!s_lightIcallsChecked) {
        s_lightIcallsChecked = true;
        if (il2cppLib) {

            s_lightSetRenderMode = reinterpret_cast<void(*)(void*, int, void*)>(il2cpp_res::resolveMethod("UnityEngine", "Light", "set_renderMode", 1));
        }
        if (fn_il2cpp_resolve_icall) {
            s_lightSetRange = reinterpret_cast<void(*)(void*, float)>(fn_il2cpp_resolve_icall("UnityEngine.Light::set_range"));
            s_lightSetType  = reinterpret_cast<void(*)(void*, int)>(fn_il2cpp_resolve_icall("UnityEngine.Light::set_type"));
        }
    }
    if (!s_goKlass || !s_lightType || !api.GameObject_AddComponent) return;

    void* go = fn_il2cpp_object_new(s_goKlass);
    if (!go) return;
    api.GameObject_ctor_name(go, fn_il2cpp_string_new(name), nullptr);
    void* tf = api.GameObject_get_transform(go, nullptr);
    if (!tf) return;
    if (api.Transform_set_position)          api.Transform_set_position(tf, worldPos, nullptr);
    if (parentTf && api.Transform_SetParent) api.Transform_SetParent(tf, parentTf, true, nullptr);

    void* lt = api.GameObject_AddComponent(go, s_lightType, nullptr);
    if (!lt) return;
    if (s_lightSetType)       s_lightSetType(lt, 2  );
    if (s_lightSetRange)      s_lightSetRange(lt, range);
    if (s_lightSetRenderMode) s_lightSetRenderMode(lt, 1  , nullptr);
    if (api.Light_set_color_Injected) api.Light_set_color_Injected(lt, &col, nullptr);
    if (api.Light_set_intensity)      api.Light_set_intensity(lt, intensity, nullptr);
}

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

inline bool ensureGaragesWinterLoaded() {
    if (areAssetsReady()) return true;
    if (!tco_spb::resolveApi()) return false;

    EpakData pak;
    if (!epakAcquireData(EPAK_WINTER_GARAGES, pak)) {
        g_rro_wgr_status = "Загрузка зимнего пака Гаражей v5...";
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
    freeGcHandle(&g_state.texHaloGc);
    for (int i = 0; i < kMapTexCount; ++i) freeGcHandle(&g_state.texMapGc[i]);
    freeGcHandle(&g_state.matIceFadeGc);
    freeGcHandle(&g_state.matCutGc);
    freeGcHandle(&g_state.matSnowDriftGc);
    freeGcHandle(&g_state.matMatGc);
    freeGcHandle(&g_state.matGlsGc);
    freeGcHandle(&g_state.matGoldGc);
    freeGcHandle(&g_state.matMulGc);
    freeGcHandle(&g_state.matHaloGoldGc);
    freeGcHandle(&g_state.matHaloMulGc);
    freeGcHandle(&g_state.emisPropGc);
    freeGcHandle(&g_state.tintPropGc);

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

    const uint8_t* nrmP  = nullptr; uint32_t nrmL  = 0;
    const uint8_t* haloP = nullptr; uint32_t haloL = 0;
    auto readBlob = [&](const uint8_t*& outP, uint32_t& outL) {
        if (cur + 4 <= end) {
            uint32_t l = 0;
            memcpy(&l, cur, 4);
            cur += 4;
            if (l > 0 && cur + l <= end) {
                outP = cur;
                outL = l;
                cur += l;
            }
        }
    };
    if (isPbrV2) {
        readBlob(nrmP, nrmL);
        readBlob(haloP, haloL);
    }

    const uint8_t* mapP[kMapTexCount] = { nullptr };
    uint32_t       mapL[kMapTexCount] = { 0 };
    for (int si = 0; si < kMapTexCount; ++si) {
        readBlob(mapP[si], mapL[si]);
    }

    void* texAlb  = loadTexturePng(pak.tex1.data(), pak.tex1.size(), false, 1);
    void* texMg   = !pak.tex2.empty() ? loadTexturePng(pak.tex2.data(), pak.tex2.size(), true, 1) : nullptr;
    void* texNrm  = (nrmP  && nrmL  > 0) ? loadTexturePng(nrmP,  nrmL,  true,  1) : nullptr;
    void* texHalo = (haloP && haloL > 0) ? loadTexturePng(haloP, haloL, false, 1) : nullptr;
    if (!texAlb) return false;

    g_state.texAlbGc = gcPin(texAlb);
    if (texMg)   g_state.texMgGc   = gcPin(texMg);
    if (texNrm)  g_state.texNrmGc  = gcPin(texNrm);
    if (texHalo) g_state.texHaloGc = gcPin(texHalo);

    static void (*s_texSetAniso)(void*, int) = nullptr;
    if (!s_texSetAniso && fn_il2cpp_resolve_icall) {
        s_texSetAniso = reinterpret_cast<void(*)(void*, int)>(
            fn_il2cpp_resolve_icall("UnityEngine.Texture::set_anisoLevel"));
    }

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

    void* mIce   = createWinterStdMat(texAlb, texNrm, texMg, 0.14f, 0.88f, false, false, { 0, 0, 0, 0 }, 0.92f, false);
    void* mCut   = createWinterStdMat(texAlb, nullptr, texMg, 0.00f, 0.20f, true,  false, { 0, 0, 0, 0 }, 0.85f);
    void* mDrift = createWinterStdMat(texAlb, texNrm, texMg, 0.02f, 0.22f, false, false, { 0, 0, 0, 0 }, 0.95f);
    void* mMat   = createWinterStdMat(texAlb, texNrm, texMg, 0.02f, 0.22f, false, false, { 0, 0, 0, 0 }, 0.85f);
    void* mGls   = createWinterStdMat(texAlb, nullptr, texMg, 0.35f, 0.84f, false, false, { 0, 0, 0, 0 }, 0.70f);
    void* mGold  = createWinterStdMat(texAlb, nullptr, nullptr, 0.02f, 0.35f, false, true, { 1.32f, 1.24f, 1.06f, 1.0f });
    void* mMul   = createWinterStdMat(texAlb, nullptr, nullptr, 0.02f, 0.35f, false, true, { 1.28f, 1.28f, 1.28f, 1.0f });
    if (!mCut || !mMat || !mGls || !mGold || !mMul) return false;

    void* mHaloGold = texHalo ? createAdditiveHaloMat(texHalo, { 0.56f, 0.50f, 0.38f, 0.88f }, 3100) : nullptr;
    void* mHaloMul  = texHalo ? createAdditiveHaloMat(texHalo, { 0.55f, 0.55f, 0.55f, 0.90f }, 3101) : nullptr;

    if (mIce)      g_state.matIceFadeGc   = gcPin(mIce);
    if (mDrift)    g_state.matSnowDriftGc = gcPin(mDrift);
    g_state.matCutGc  = gcPin(mCut);
    g_state.matMatGc  = gcPin(mMat);
    g_state.matGlsGc  = gcPin(mGls);
    g_state.matGoldGc = gcPin(mGold);
    g_state.matMulGc  = gcPin(mMul);
    if (mHaloGold) g_state.matHaloGoldGc  = gcPin(mHaloGold);
    if (mHaloMul)  g_state.matHaloMulGc   = gcPin(mHaloMul);

    void* emisStr = fn_il2cpp_string_new("_EmissionColor");
    if (emisStr) g_state.emisPropGc = gcPin(emisStr);
    void* tintStr = fn_il2cpp_string_new("_TintColor");
    if (tintStr) g_state.tintPropGc = gcPin(tintStr);

    g_state.lastTwinkleMs = 0;
    g_state.staticEmisSet = false;
    g_state.pakReady      = true;

    epakReleaseCpuRam(EPAK_WINTER_GARAGES);
    return true;
}

inline void spawnWinterGaragesGroup(bool snowIceGroup) {
    auto& api = tco_spb::g_api;
    static void* s_goKlass = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_goKlass) return;

    void* root = fn_il2cpp_object_new(s_goKlass);
    if (!root) return;
    api.GameObject_ctor_name(
        root,
        fn_il2cpp_string_new(snowIceGroup ? "ElementWinterGarages_SnowIce" : "ElementWinterGarages_Deco"),
        nullptr);
    void* rootTf = api.GameObject_get_transform(root, nullptr);
    if (!rootTf) return;

    if (api.Transform_set_position) {
        api.Transform_set_position(rootTf, { -30.0f, 100.10f, -10.0f }, nullptr);
    }
    if (api.Transform_set_localScale) {
        api.Transform_set_localScale(rootTf, { 32.0f, 32.0f, 32.0f }, nullptr);
    }

    for (auto& kv : g_state.chunks) {
        uint8_t tag = kv.first;
        bool isSnowIceTag = (tag == 4 || tag == 6);
        if (isSnowIceTag != snowIceGroup) continue;
        void* mesh = gcTarget(kv.second);
        void* mat = nullptr;
        const char* nm = "WGR_Chunk";
        switch (tag) {
            case 4:  mat = gcTarget(g_state.matIceFadeGc);   nm = "WGR_CrystalIce";    break;
            case 5:  mat = gcTarget(g_state.matCutGc);       nm = "WGR_PineFoliage";   break;
            case 6:  mat = gcTarget(g_state.matSnowDriftGc); nm = "WGR_Snowdrifts";    break;
            case 7:  mat = gcTarget(g_state.matMatGc);       nm = "WGR_FestiveProps";  break;
            case 8:  mat = gcTarget(g_state.matGlsGc);       nm = "WGR_OrnsGifts";     break;
            case 9:  mat = gcTarget(g_state.matGoldGc);      nm = "WGR_LightsGold";    break;
            case 11: mat = gcTarget(g_state.matHaloGoldGc);  nm = "WGR_HalosGold";     break;
            case 12: mat = gcTarget(g_state.matHaloMulGc);   nm = "WGR_HalosMulti";    break;
            case 20: mat = gcTarget(g_state.matMulGc);       nm = "WGR_LightsMulti";   break;
            default: break;
        }
        if (mesh && mat) addChildMesh(rootTf, nm, mesh, mat);
    }

    if (!snowIceGroup) {
        addFestivePointLight(rootTf, "WGR_PtLight_Tree",    { -32.0f,  108.5f,  +96.0f }, { 1.00f, 0.78f, 0.38f, 1.0f }, 2.2f, 44.0f);
        addFestivePointLight(rootTf, "WGR_PtLight_2027",    { -32.0f,  104.2f,  +74.0f }, { 1.00f, 0.74f, 0.34f, 1.0f }, 1.8f, 34.0f);
        addFestivePointLight(rootTf, "WGR_PtLight_Santa",   { -135.5f, 105.5f, +147.0f }, { 1.00f, 0.76f, 0.40f, 1.0f }, 1.9f, 32.0f);
        addFestivePointLight(rootTf, "WGR_PtLight_Gate",    { +14.0f,  106.5f, -121.8f }, { 1.00f, 0.76f, 0.40f, 1.0f }, 1.9f, 36.0f);
    }

    if (snowIceGroup) g_state.snowIceGoGc = gcPin(root);
    else              g_state.rootGoGc    = gcPin(root);
}

inline bool ensureOutdoorSnowAssets() {
    if (gcTarget(g_state.flakeMeshGc) && gcTarget(g_state.flakeMatGc)) return true;

    if (!gcTarget(g_state.flakeMeshGc)) {

        const float u0 = 0.01f, v0 = 0.01f, u1 = 0.49f, v1 = 0.49f;
        std::vector<Vector3> v = {
            { -0.5f, -0.5f, 0.0f }, {  0.5f, -0.5f, 0.0f }, {  0.5f,  0.5f, 0.0f }, { -0.5f,  0.5f, 0.0f },
            {  0.0f, -0.5f, -0.5f }, {  0.0f, -0.5f,  0.5f }, {  0.0f,  0.5f,  0.5f }, {  0.0f,  0.5f, -0.5f }
        };
        std::vector<Vector3> n = {
            { 0,0,1 }, { 0,0,1 }, { 0,0,1 }, { 0,0,1 },
            { 1,0,0 }, { 1,0,0 }, { 1,0,0 }, { 1,0,0 }
        };
        std::vector<Vector2> uv = {
            { u0, v0 }, { u1, v0 }, { u1, v1 }, { u0, v1 },
            { u0, v0 }, { u1, v0 }, { u1, v1 }, { u0, v1 }
        };
        std::vector<int32_t> tr = { 0,1,2, 0,2,3, 4,5,6, 4,6,7 };
        void* m = buildMeshFromArrays(v, n, uv, tr);
        if (!m) return false;
        g_state.flakeMeshGc = gcPin(m);
    }

    if (!gcTarget(g_state.flakeMatGc)) {
        void* texHalo = gcTarget(g_state.texHaloGc);
        void* mat = texHalo ? createAdditiveHaloMat(texHalo, { 0.56f, 0.62f, 0.68f, 0.72f }, 3120) : nullptr;
        if (!mat) mat = garage_trees::makeEmissiveMaterial({ 0.90f, 0.96f, 1.0f, 1.0f }, { 0.70f, 0.80f, 0.92f, 1.0f });
        if (!mat) return false;
        g_state.flakeMatGc = gcPin(mat);
    }
    return true;
}

inline void destroyOutdoorSnow() {
    destroyGoHandle(g_state.flakeRootGc);
    for (auto& fl : g_state.flakes) {
        if (fl.tfGc) freeGcHandle(&fl.tfGc);
    }
    g_state.flakes.clear();
    g_state.lastSnowMs = 0;
}

inline void updateOutdoorSnowfall(bool enable, uint64_t nowMs) {
    if (!enable) {
        destroyOutdoorSnow();
        return;
    }
    if (!ensureOutdoorSnowAssets()) return;
    if (!Camera_get_main || !get_position_tf) return;
    auto& api = tco_spb::g_api;
    if (!api.Component_get_transform || !api.Transform_set_position) return;

    void* cam = Camera_get_main();
    if (!cam || !isNativeValidUnityObject(cam)) return;
    void* camTf = api.Component_get_transform(cam, nullptr);
    if (!camTf || !isNativeValidUnityObject(camTf)) return;
    Vector3 camPos = get_position_tf(camTf);

    if (!gcTarget(g_state.flakeRootGc)) {
        static void* s_goKlass = nullptr;
        if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
        if (!s_goKlass) return;

        void* froot = fn_il2cpp_object_new(s_goKlass);
        if (!froot) return;
        api.GameObject_ctor_name(froot, fn_il2cpp_string_new("ElementWinterGarages_Snow"), nullptr);
        void* frTf = api.GameObject_get_transform(froot, nullptr);
        if (!frTf) return;
        g_state.flakeRootGc = gcPin(froot);

        void* fmesh = gcTarget(g_state.flakeMeshGc);
        void* fmat  = gcTarget(g_state.flakeMatGc);
        g_state.flakes.clear();
        const int kCount = 60;
        g_state.flakes.reserve(kCount);
        for (int i = 0; i < kCount; ++i) {
            uint32_t h = (uint32_t)(i * 2654435761u ^ 0x517CC1B7u);
            auto rnd = [&](float lo, float hi) {
                h = h * 1664525u + 1013904223u;
                return lo + ((float)(h & 0xFFFFu) / 65535.0f) * (hi - lo);
            };
            OutdoorFlake fl;
            fl.ox    = rnd(-15.0f, 15.0f);
            fl.oy    = rnd(-2.0f,  12.0f);
            fl.oz    = rnd(-15.0f, 15.0f);
            fl.speed = rnd(1.35f,  2.40f);
            fl.phase = rnd(0.0f,   6.283f);
            fl.amp   = rnd(0.35f,  0.85f);
            fl.scale = rnd(0.11f,  0.22f);

            void* go = addChildMesh(frTf, "WGR_Flake", fmesh, fmat);
            void* tf = go ? api.GameObject_get_transform(go, nullptr) : nullptr;
            if (tf) {
                fl.tfGc = gcPin(tf);
                if (api.Transform_set_localScale) {
                    api.Transform_set_localScale(tf, { fl.scale, fl.scale, fl.scale }, nullptr);
                }
                g_state.flakes.push_back(fl);
            }
        }
        g_state.lastSnowMs = nowMs;
    }

    float dt = 0.016f;
    if (g_state.lastSnowMs > 0 && nowMs > g_state.lastSnowMs) {
        dt = (float)(nowMs - g_state.lastSnowMs) * 0.001f;
        if (dt > 0.10f) dt = 0.10f;
    }
    g_state.lastSnowMs = nowMs;

    float tSec = (float)(nowMs % 600000ULL) * 0.001f;
    auto wrapRange = [](float v, float halfSpan) {
        float span = halfSpan * 2.0f;
        float r = fmodf(v + halfSpan, span);
        if (r < 0.0f) r += span;
        return r - halfSpan;
    };

    for (auto& fl : g_state.flakes) {
        fl.oy -= fl.speed * dt;
        if (fl.oy < -2.2f) fl.oy += 14.2f;
        float wx = camPos.x + wrapRange(fl.ox - camPos.x + sinf(tSec * 0.9f + fl.phase) * fl.amp, 15.0f);
        float wz = camPos.z + wrapRange(fl.oz - camPos.z + cosf(tSec * 0.75f + fl.phase) * fl.amp, 15.0f);
        float wy = camPos.y + fl.oy;
        if (wy < 100.35f) wy = 100.35f + fmodf(fl.oy + 14.2f, 12.0f);
        void* tf = gcTarget(fl.tfGc);
        if (tf) api.Transform_set_position(tf, { wx, wy, wz }, nullptr);
    }
}

inline int classifyGarageMatSlot(const std::string& matName, const std::string& texName) {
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

inline void restoreGaragesTextures() {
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
    ultra_graphics::refreshWinterGarageRoadGloss(opt_rro_old_garages);
    g_state.matsApplied = false;
}

inline void applyGaragesTextures(bool enable) {
    if (!enable) {
        restoreGaragesTextures();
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

            int slot = classifyGarageMatSlot(matNm, texNm);
            if (slot < 0 || slot >= kMapTexCount || !slotTex[slot]) continue;

            CachedGarageMat cm;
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
                if (cm.slot == 2) api.Material_set_mainTextureScale(mat, { 22.0f,  44.0f  }, nullptr);
            }
        }
        ultra_graphics::refreshWinterGarageRoadGloss(true);
        g_state.matsApplied = true;
    }
}

inline void restoreGaragesLighting() {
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

inline void updateGaragesLighting(bool enable) {
    if (!enable) {
        restoreGaragesLighting();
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

            CachedGarageLight cl;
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
                cl.origCol.r * 0.72f,
                cl.origCol.g * 0.82f,
                std::fminf(1.0f, cl.origCol.b * 1.04f + 0.04f),
                1.0f
            };
            float targetInt = ultraNow
                ? std::fminf(cl.origIntensity * 0.66f, 0.72f)
                : std::fminf(cl.origIntensity * 0.74f, 0.80f);
            api.Light_set_color_Injected(lt, &nc, nullptr);
            api.Light_set_intensity(lt, targetInt, nullptr);
        }
        g_state.lastUltraState = ultraNow;
        g_state.lightsApplied  = true;
    }
}

inline void deactivateAll(const char* statusText) {
    restoreGaragesTextures();
    for (auto& cm : g_state.mats) {
        if (cm.matGc) freeGcHandle(&cm.matGc);
        if (cm.origTexGc) freeGcHandle(&cm.origTexGc);
    }
    g_state.mats.clear();
    g_state.matsCached = false;

    restoreGaragesLighting();
    for (auto& cl : g_state.lights) {
        if (cl.lightGc) freeGcHandle(&cl.lightGc);
    }
    g_state.lights.clear();
    g_state.lightsCached = false;

    destroyOutdoorSnow();
    if (g_state.mapGoGc) freeGcHandle(&g_state.mapGoGc);
    destroyGoHandle(g_state.rootGoGc);
    destroyGoHandle(g_state.snowIceGoGc);
    g_state.lastTwinkleMs = 0;
    g_state.staticEmisSet = false;
    g_state.active        = false;
    if (statusText) g_rro_wgr_status = statusText;
}

inline void resetOnRoomExit() {
    deactivateAll("Ожидание Гаражей");
}

inline void tick(void*  ) {
    if (!opt_rro_winter_garages || opt_rro_old_garages) {
        if (g_state.active || g_state.matsApplied || g_state.lightsApplied ||
            gcTarget(g_state.rootGoGc) || gcTarget(g_state.snowIceGoGc) || gcTarget(g_state.flakeRootGc)) {
            deactivateAll(opt_rro_old_garages ? "Отключено (активны Старые)" : "Выключен");
        } else {
            g_rro_wgr_status = opt_rro_old_garages ? "Отключено (активны Старые)" : "Выключен";
        }
        return;
    }

    ++g_state.frameCounter;
    if (!g_state.active) {
        if ((g_state.frameCounter % 20) != 0) return;
        if (!tco_spb::resolveApi() || !tco_spb::g_api.GameObject_Find) return;
        void* mapGo = tco_spb::g_api.GameObject_Find(fn_il2cpp_string_new("Garage_0022"), nullptr);
        if (!mapGo || !isNativeValidUnityObject(mapGo)) {
            g_rro_wgr_status = "Ожидание Гаражей";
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

    if (!ensureGaragesWinterLoaded()) return;

    g_state.active = true;

    if (opt_rro_wgr_deco) {
        if (!gcTarget(g_state.rootGoGc)) spawnWinterGaragesGroup(false);
    } else {
        destroyGoHandle(g_state.rootGoGc);
    }

    if (opt_rro_wgr_snow_ice) {
        if (!gcTarget(g_state.snowIceGoGc)) spawnWinterGaragesGroup(true);
    } else {
        destroyGoHandle(g_state.snowIceGoGc);
    }

    uint64_t nowMs = wgNowMs();
    auto& api = tco_spb::g_api;
    if (opt_rro_wgr_deco && api.Material_SetColor) {
        void* mGold     = gcTarget(g_state.matGoldGc);
        void* mMul      = gcTarget(g_state.matMulGc);
        void* mHaloGold = gcTarget(g_state.matHaloGoldGc);
        void* mHaloMul  = gcTarget(g_state.matHaloMulGc);
        void* emisProp  = gcTarget(g_state.emisPropGc);
        void* tintProp  = gcTarget(g_state.tintPropGc);

        if (opt_rro_wgr_twinkle) {
            if (nowMs - g_state.lastTwinkleMs >= 66ULL) {
                float t = (float)(nowMs % 600000ULL) * 0.001f;
                float gWave = sinf(t * 2.1f);
                float mWave = cosf(t * 1.7f + 0.9f);

                float gGlow = 1.24f + 0.18f * gWave;
                float mGlow = 1.20f + 0.18f * mWave;
                if (emisProp) {
                    if (mGold) api.Material_SetColor(mGold, emisProp, { gGlow, gGlow * 0.94f, gGlow * 0.82f, 1.0f }, nullptr);
                    if (mMul)  api.Material_SetColor(mMul,  emisProp, { mGlow, mGlow, mGlow, 1.0f }, nullptr);
                }
                if (tintProp) {
                    float hg = 0.54f + 0.11f * gWave;
                    float hm = 0.54f + 0.13f * mWave;
                    if (mHaloGold) api.Material_SetColor(mHaloGold, tintProp, { hg, hg * 0.88f, hg * 0.66f, 0.88f }, nullptr);
                    if (mHaloMul)  api.Material_SetColor(mHaloMul,  tintProp, { hm, hm, hm, 0.90f }, nullptr);
                }
                g_state.lastTwinkleMs = nowMs;
                g_state.staticEmisSet = false;
            }
        } else if (!g_state.staticEmisSet) {
            if (emisProp) {
                if (mGold) api.Material_SetColor(mGold, emisProp, { 1.32f, 1.24f, 1.06f, 1.0f }, nullptr);
                if (mMul)  api.Material_SetColor(mMul,  emisProp, { 1.28f, 1.28f, 1.28f, 1.0f }, nullptr);
            }
            if (tintProp) {
                if (mHaloGold) api.Material_SetColor(mHaloGold, tintProp, { 0.56f, 0.50f, 0.38f, 0.88f }, nullptr);
                if (mHaloMul)  api.Material_SetColor(mHaloMul,  tintProp, { 0.55f, 0.55f, 0.55f, 0.90f }, nullptr);
            }
            g_state.staticEmisSet = true;
        }
    }

    updateOutdoorSnowfall(opt_rro_wgr_deco, nowMs);
    applyGaragesTextures(opt_rro_wgr_textures);
    updateGaragesLighting(true);

    g_rro_wgr_status = "ВКЛ: Новогодние Гаражи v5";
}

}

void resetRroWinterGaragesOnRoomExit() {
    rro_winter_garages::resetOnRoomExit();
}

#endif
