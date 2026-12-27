#ifndef ELEMENT_WINTERLAKE_3D_SNOW_HPP
#define ELEMENT_WINTERLAKE_3D_SNOW_HPP

#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace wl_3d_snow {

using Vector2 = tco_spb::Vector2;

struct SnowState {
    bool     active         = false;
    bool     lastOpt        = false;
    int      frameCounter   = 0;

    uint32_t driftMeshGc[3] = { 0, 0, 0 };
    uint32_t snowMatGc      = 0;
    uint32_t treeFrostMatGc = 0;
    uint32_t rootGoGc       = 0;

    bool     builtDrifts    = true;
    bool     builtTrees     = true;
    bool     builtColliders = true;
};

inline SnowState g_state;

inline void* gcTarget(uint32_t h) {
    if (!h || !fn_il2cpp_gchandle_get_target) return nullptr;
    void* obj = fn_il2cpp_gchandle_get_target(h);
    return isNativeValidUnityObject(obj) ? obj : nullptr;
}

inline uint32_t gcPin(void* obj) {
    if (!obj || !fn_il2cpp_gchandle_new) return 0;
    return fn_il2cpp_gchandle_new(obj, true);
}

inline void destroyRoot() {
    void* go = gcTarget(g_state.rootGoGc);
    if (go && tco_spb::g_api.Object_Destroy) {
        tco_spb::g_api.Object_Destroy(go, nullptr);
    }
    g_state.rootGoGc = 0;
    g_state.active = false;
}

inline void* buildSnowdriftMesh(int variant) {
    const int rings = 6;
    const int segs  = 14;
    std::vector<Vector3> verts;
    std::vector<Vector3> norms;
    std::vector<Vector2> uvs;
    std::vector<int32_t> tris;

    const float kTwoPi = 6.2831853f;
    float asymX = (variant == 1) ? 1.35f : (variant == 2 ? 0.85f : 1.10f);
    float asymZ = (variant == 1) ? 0.72f : (variant == 2 ? 1.25f : 0.90f);
    float phase = variant * 1.4f;

    for (int r = 0; r <= rings; ++r) {
        float v = (float)r / (float)rings;
        float phi = v * 1.5707963f;
        float rad = sinf(phi);
        float y   = cosf(phi);

        y = y * y * (1.0f - 0.15f * v);

        for (int s = 0; s <= segs; ++s) {
            float u = (float)s / (float)segs;
            float ang = u * kTwoPi;
            float wobble = 1.0f + 0.14f * sinf(ang * 3.0f + phase) + 0.08f * cosf(ang * 2.0f - phase);
            float px = cosf(ang) * rad * asymX * wobble;
            float pz = sinf(ang) * rad * asymZ * wobble;
            float py = (r == rings) ? -0.18f : y;

            Vector3 n = { px * 0.65f, (r == rings ? 0.25f : 0.85f), pz * 0.65f };
            float nl = sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
            if (nl > 1e-5f) { n.x /= nl; n.y /= nl; n.z /= nl; }

            verts.push_back({ px, py, pz });
            norms.push_back(n);
            uvs.push_back({ u, v });
        }
    }

    int stride = segs + 1;
    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < segs; ++s) {
            int i0 = r * stride + s;
            int i1 = i0 + 1;
            int i2 = (r + 1) * stride + s;
            int i3 = i2 + 1;
            tris.push_back(i0); tris.push_back(i2); tris.push_back(i1);
            tris.push_back(i1); tris.push_back(i2); tris.push_back(i3);
        }
    }

    return garage_trees::buildMeshFromArrays(verts, norms, uvs, tris);
}

inline bool ensureSnowAssets() {
    if (!tco_spb::resolveApi()) return false;
    auto& api = tco_spb::g_api;

    for (int i = 0; i < 3; ++i) {
        if (!gcTarget(g_state.driftMeshGc[i])) {
            void* m = buildSnowdriftMesh(i);
            if (!m) return false;
            g_state.driftMeshGc[i] = gcPin(m);
        }
    }

    if (!gcTarget(g_state.snowMatGc)) {
        void* mat = garage_trees::makeEmissiveMaterial(
            { 0.90f, 0.95f, 1.00f, 1.0f },
            { 0.14f, 0.18f, 0.24f, 1.0f }
        );
        if (!mat) return false;
        if (api.Material_SetFloat) {
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.22f, nullptr);
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.0f, nullptr);
        }
        g_state.snowMatGc = gcPin(mat);
    }

    if (!garage_trees::ensureAssetsBuilt()) return false;

    if (!gcTarget(g_state.treeFrostMatGc)) {
        void* matKlass = findClassByName("UnityEngine", "Material");
        void* tex = garage_trees::gcTarget(garage_trees::g_state.branchTexGc);
        if (!matKlass || !tex || !api.Shader_Find || !api.Material_ctor_shader) return false;
        void* shader = api.Shader_Find(fn_il2cpp_string_new("Unlit/Transparent Cutout 2Sided"), nullptr);
        if (!shader) shader = api.Shader_Find(fn_il2cpp_string_new("Legacy Shaders/Transparent/Cutout/Diffuse"), nullptr);
        if (!shader) shader = api.Shader_Find(fn_il2cpp_string_new("Standard"), nullptr);
        if (!shader) return false;
        void* mat = fn_il2cpp_object_new(matKlass);
        if (!mat) return false;
        api.Material_ctor_shader(mat, shader, nullptr);
        if (api.Material_set_mainTexture) api.Material_set_mainTexture(mat, tex, nullptr);
        if (api.Material_SetTexture) api.Material_SetTexture(mat, fn_il2cpp_string_new("_MainTex"), tex, nullptr);
        if (api.Material_SetFloat) api.Material_SetFloat(mat, fn_il2cpp_string_new("_Cutoff"), 0.34f, nullptr);
        if (api.Material_SetColor) {

            api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), { 0.86f, 0.95f, 1.02f, 1.0f }, nullptr);
        }
        if (api.Material_set_renderQueue) api.Material_set_renderQueue(mat, 2450, nullptr);
        g_state.treeFrostMatGc = gcPin(mat);
    }

    return true;
}

inline void spawnDrift(void* parentTf, int idx, float x, float y, float z, float sx, float sy, float sz, float yaw, bool withCollider) {
    auto& api = tco_spb::g_api;
    static void* s_goKlass = nullptr;
    static void* s_mfType  = nullptr;
    static void* s_mrType  = nullptr;
    static void* s_mcType  = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_mfType)  s_mfType  = findTypeObject("UnityEngine", "MeshFilter");
    if (!s_mrType)  s_mrType  = findTypeObject("UnityEngine", "MeshRenderer");
    if (!s_mcType)  s_mcType  = findTypeObject("UnityEngine", "MeshCollider");
    if (!s_goKlass || !s_mfType || !s_mrType) return;

    void* mesh = gcTarget(g_state.driftMeshGc[idx % 3]);
    void* mat  = gcTarget(g_state.snowMatGc);
    if (!mesh || !mat) return;

    char name[48];
    snprintf(name, sizeof(name), "WL_SnowDrift_%d", idx);
    void* go = fn_il2cpp_object_new(s_goKlass);
    if (!go) return;
    api.GameObject_ctor_name(go, fn_il2cpp_string_new(name), nullptr);
    void* tf = api.GameObject_get_transform(go, nullptr);
    if (tf) {
        if (parentTf && api.Transform_SetParent) api.Transform_SetParent(tf, parentTf, false, nullptr);
        if (api.Transform_set_localPosition) api.Transform_set_localPosition(tf, { x, y, z }, nullptr);
        if (api.Transform_set_localEulerAngles) api.Transform_set_localEulerAngles(tf, { 0.0f, yaw, 0.0f }, nullptr);
        if (api.Transform_set_localScale) api.Transform_set_localScale(tf, { sx, sy, sz }, nullptr);
    }
    void* mf = api.GameObject_AddComponent(go, s_mfType, nullptr);
    void* mr = api.GameObject_AddComponent(go, s_mrType, nullptr);
    if (mf) api.MeshFilter_set_sharedMesh(mf, mesh, nullptr);
    if (mr) api.Renderer_set_sharedMaterial(mr, mat, nullptr);
    if (withCollider && s_mcType && api.MeshCollider_set_sharedMesh) {
        void* mc = api.GameObject_AddComponent(go, s_mcType, nullptr);
        if (mc) api.MeshCollider_set_sharedMesh(mc, mesh, nullptr);
    }
}

inline void spawnSnowTree(void* parentTf, int idx, float x, float y, float z, float scale, float yaw, bool decorated) {
    auto& api = tco_spb::g_api;
    static void* s_goKlass = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_goKlass) return;

    char name[48];
    snprintf(name, sizeof(name), "WL_SnowTree_%d", idx);
    void* root = fn_il2cpp_object_new(s_goKlass);
    if (!root) return;
    api.GameObject_ctor_name(root, fn_il2cpp_string_new(name), nullptr);
    void* tf = api.GameObject_get_transform(root, nullptr);
    if (tf) {
        if (parentTf && api.Transform_SetParent) api.Transform_SetParent(tf, parentTf, false, nullptr);
        if (api.Transform_set_localPosition) api.Transform_set_localPosition(tf, { x, y, z }, nullptr);
        if (api.Transform_set_localEulerAngles) api.Transform_set_localEulerAngles(tf, { 0.0f, yaw, 0.0f }, nullptr);
        if (api.Transform_set_localScale) api.Transform_set_localScale(tf, { scale, scale, scale }, nullptr);
    }

    garage_trees::addChildMesh(tf, "Trunk",
        garage_trees::gcTarget(garage_trees::g_state.trunkMeshGc),
        garage_trees::gcTarget(garage_trees::g_state.trunkMatGc));
    garage_trees::addChildMesh(tf, "Branches",
        garage_trees::gcTarget(garage_trees::g_state.branchMeshGc),
        gcTarget(g_state.treeFrostMatGc));

    if (decorated) {
        garage_trees::addChildMesh(tf, "Star",
            garage_trees::gcTarget(garage_trees::g_state.starMeshGc),
            garage_trees::gcTarget(garage_trees::g_state.starMatGc));
        garage_trees::addChildMesh(tf, "Orn_R",
            garage_trees::gcTarget(garage_trees::g_state.ornMeshGc[0]),
            garage_trees::gcTarget(garage_trees::g_state.ornMatGc[0]));
        garage_trees::addChildMesh(tf, "Orn_G",
            garage_trees::gcTarget(garage_trees::g_state.ornMeshGc[1]),
            garage_trees::gcTarget(garage_trees::g_state.ornMatGc[1]));
        garage_trees::addChildMesh(tf, "Orn_B",
            garage_trees::gcTarget(garage_trees::g_state.ornMeshGc[2]),
            garage_trees::gcTarget(garage_trees::g_state.ornMatGc[2]));
    }
}

inline void buildWorldOverlay() {
    auto& api = tco_spb::g_api;
    if (!ensureSnowAssets()) return;

    destroyRoot();

    static void* s_goKlass = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_goKlass) return;

    void* root = fn_il2cpp_object_new(s_goKlass);
    if (!root) return;
    api.GameObject_ctor_name(root, fn_il2cpp_string_new("Element_WL_3DSnow_Root"), nullptr);
    void* rootTf = api.GameObject_get_transform(root, nullptr);
    if (!rootTf) return;

    g_state.rootGoGc = gcPin(root);

    if (opt_wl_3d_snow_drifts) {
        struct DriftSpec { float x, y, z, sx, sy, sz, yaw; };
        const DriftSpec drifts[] = {

            { -27.5f, -0.35f, -54.0f,  4.8f, 1.15f, 3.6f,  25.0f },
            { -11.5f, -0.35f, -55.0f,  4.2f, 1.05f, 3.2f, -18.0f },
            { -34.0f, -0.45f, -61.5f,  6.2f, 1.35f, 4.4f,  42.0f },

            {   2.5f, -0.15f,  -5.5f,  3.2f, 0.80f, 2.8f,  15.0f },
            {  16.0f, -0.15f,   0.5f,  3.4f, 0.85f, 2.9f, -30.0f },

            {  -7.0f, -0.55f, -57.5f,  5.5f, 1.20f, 4.0f,  10.0f },
            {  11.5f, -0.55f, -62.0f,  6.0f, 1.30f, 4.2f, -25.0f },
            {  48.5f, -0.60f, -59.5f,  6.5f, 1.40f, 4.5f,  35.0f },
            {  71.0f, -0.60f, -59.0f,  5.8f, 1.25f, 4.1f, -12.0f },
            { -59.0f, -0.55f, -50.0f,  5.6f, 1.25f, 4.0f,  50.0f },
            { -76.5f, -0.55f, -53.0f,  6.4f, 1.45f, 4.6f, -40.0f },
            { -86.0f, -0.60f, -48.5f,  6.8f, 1.50f, 4.8f,  18.0f },

            { 112.0f, -0.55f,  -9.0f,  5.2f, 1.20f, 3.8f,  75.0f },
            { 113.5f, -0.55f,  11.0f,  5.4f, 1.25f, 4.0f, -70.0f },
            { 113.0f, -0.60f, -29.5f,  6.2f, 1.35f, 4.3f,  85.0f },
            { 114.0f, -0.60f, -46.5f,  6.6f, 1.40f, 4.5f,  65.0f },

            {   1.0f, -0.60f,  68.0f,  6.0f, 1.30f, 4.2f,   5.0f },
            {  -7.0f, -0.55f,  70.0f,  5.6f, 1.20f, 3.8f, -20.0f },
            { -75.5f, -0.60f,  69.5f,  6.5f, 1.45f, 4.6f,  30.0f },
            {  38.0f, -0.55f,  68.5f,  7.0f, 1.45f, 4.8f, -15.0f },
            {  78.0f, -0.55f,  62.0f,  6.2f, 1.35f, 4.2f,  45.0f },

            { -88.0f, -0.55f, -12.0f,  6.0f, 1.35f, 4.4f,  92.0f },
            { -89.0f, -0.55f,  26.0f,  6.4f, 1.40f, 4.6f,  84.0f },
            { -85.0f, -0.55f,  52.0f,  5.8f, 1.25f, 4.1f,  62.0f },
        };
        const int nDrifts = (int)(sizeof(drifts) / sizeof(drifts[0]));
        for (int i = 0; i < nDrifts; ++i) {
            spawnDrift(rootTf, i, drifts[i].x, drifts[i].y, drifts[i].z,
                       drifts[i].sx, drifts[i].sy, drifts[i].sz, drifts[i].yaw,
                       opt_wl_3d_snow_colliders);
        }
    }

    if (opt_wl_3d_snow_trees) {
        struct TreeSpec { float x, y, z, s, yaw; bool deco; };
        const TreeSpec trees[] = {
            { -31.0f, -0.35f, -56.5f, 1.55f,  15.0f, true  },
            {  -9.0f, -0.35f, -58.5f, 1.45f, -35.0f, true  },
            {   4.5f, -0.15f,  -7.5f, 1.25f,  40.0f, true  },
            {  17.5f, -0.15f,   2.5f, 1.30f, -20.0f, true  },
            { 111.5f, -0.45f, -11.5f, 1.65f,  65.0f, true  },
            { 112.5f, -0.45f,  13.0f, 1.55f, -55.0f, true  },
            {  44.0f, -0.55f, -61.5f, 1.80f,  22.0f, false },
            {  68.0f, -0.55f, -62.0f, 1.95f, -45.0f, false },
            { -63.0f, -0.55f, -52.0f, 1.75f,  70.0f, false },
            { -82.0f, -0.55f, -46.0f, 2.00f, -15.0f, false },
            { -89.5f, -0.55f,  18.0f, 1.85f,  35.0f, false },
            { -72.0f, -0.55f,  71.0f, 1.90f, -65.0f, false },
            {  -3.5f, -0.55f,  71.5f, 1.70f,  10.0f, false },
            {  42.0f, -0.55f,  70.0f, 1.95f, -25.0f, false },
        };
        const int nTrees = (int)(sizeof(trees) / sizeof(trees[0]));
        for (int i = 0; i < nTrees; ++i) {
            spawnSnowTree(rootTf, i, trees[i].x, trees[i].y, trees[i].z,
                          trees[i].s, trees[i].yaw, trees[i].deco);
        }
    }

    g_state.active         = true;
    g_state.builtDrifts    = opt_wl_3d_snow_drifts;
    g_state.builtTrees     = opt_wl_3d_snow_trees;
    g_state.builtColliders = opt_wl_3d_snow_colliders;
    g_wl_3d_snow_status    = "ВКЛ: Сугробы + 3D ёлки";
}

inline void resetOnRoomExit() {
    destroyRoot();
    g_state.lastOpt = false;
    g_wl_3d_snow_status = "Ожидание FrozenLake";
}

inline void tick(void*  ) {
    if (!opt_wl_3d_snow || opt_tco_winterlake) {
        if (g_state.active) destroyRoot();
        g_wl_3d_snow_status = opt_tco_winterlake ? "Отключено (активна TCO)" : "Выключен";
        g_state.lastOpt = opt_wl_3d_snow;
        return;
    }

    if ((++g_state.frameCounter % 20) != 0 && g_state.active) {
        bool optsChanged =
            (g_state.builtDrifts    != opt_wl_3d_snow_drifts) ||
            (g_state.builtTrees     != opt_wl_3d_snow_trees)  ||
            (g_state.builtColliders != opt_wl_3d_snow_colliders);
        if (!optsChanged) return;
    }

    if (!tco_spb::resolveApi() || !tco_spb::g_api.GameObject_Find) return;

    void* frozenGo = tco_spb::g_api.GameObject_Find(fn_il2cpp_string_new("FrozenLakeLevel"), nullptr);
    if (!frozenGo || !isNativeValidUnityObject(frozenGo)) {
        if (g_state.active) destroyRoot();
        g_wl_3d_snow_status = "Ожидание FrozenLake";
        return;
    }

    bool needRebuild = !g_state.active || !gcTarget(g_state.rootGoGc) ||
                       (g_state.builtDrifts    != opt_wl_3d_snow_drifts) ||
                       (g_state.builtTrees     != opt_wl_3d_snow_trees)  ||
                       (g_state.builtColliders != opt_wl_3d_snow_colliders);
    if (needRebuild) {
        buildWorldOverlay();
    }
    g_state.lastOpt = opt_wl_3d_snow;
}

}

void resetWl3dSnowOnRoomExit() {
    wl_3d_snow::resetOnRoomExit();
}

#endif
