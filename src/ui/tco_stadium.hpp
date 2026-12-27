#ifndef ELEMENT_TCO_STADIUM_HPP
#define ELEMENT_TCO_STADIUM_HPP

#include <zlib.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

#include "ui/model_pack_loader.hpp"

namespace tco_st {

#pragma pack(push, 1)
struct StPakHeader {
    char     magic[4];
    uint32_t version;
    uint32_t geomRawSize;
    uint32_t geomZlibSize;
    uint32_t texCount;
    uint32_t texSize[10];
    uint32_t crc32;
};
#pragma pack(pop)
static_assert(sizeof(StPakHeader) == 64, "StPakHeader must be 64 bytes");

struct StApi {
    bool resolved = false;

    void  (*GameObject_ctor_name)(void*, void*, void*) = nullptr;
    void* (*GameObject_AddComponent)(void*, void*, void*) = nullptr;
    void* (*GameObject_Find)(void*, void*) = nullptr;
    void* (*GameObject_get_transform)(void*, void*) = nullptr;

    void* (*Component_get_gameObject)(void*, void*) = nullptr;
    void* (*Component_get_transform)(void*, void*) = nullptr;

    void  (*Transform_SetParent)(void*, void*, bool, void*) = nullptr;
    void  (*Transform_set_position)(void*, Vector3, void*) = nullptr;
    void  (*Transform_set_localPosition)(void*, Vector3, void*) = nullptr;
    void  (*Transform_set_localEulerAngles)(void*, Vector3, void*) = nullptr;
    void  (*Transform_set_localScale)(void*, Vector3, void*) = nullptr;
    bool  (*Transform_IsChildOf)(void*, void*, void*) = nullptr;

    void  (*Mesh_ctor)(void*, void*) = nullptr;
    void  (*Mesh_set_vertices)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_normals)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_tangents)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_uv)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_triangles)(void*, void*, void*) = nullptr;
    void  (*Mesh_RecalculateBounds)(void*, void*) = nullptr;
    void  (*MeshFilter_set_sharedMesh)(void*, void*, void*) = nullptr;
    void  (*MeshCollider_set_sharedMesh)(void*, void*, void*) = nullptr;

    bool  (*Renderer_get_enabled)(void*, void*) = nullptr;
    void  (*Renderer_set_enabled)(void*, bool, void*) = nullptr;
    void  (*Renderer_set_sharedMaterial)(void*, void*, void*) = nullptr;

    bool  (*Collider_get_enabled)(void*, void*) = nullptr;
    void  (*Collider_set_enabled)(void*, bool, void*) = nullptr;
    bool  (*Collider_get_isTrigger)(void*, void*) = nullptr;

    void* (*Shader_Find)(void*, void*) = nullptr;
    void  (*Material_ctor_shader)(void*, void*, void*) = nullptr;
    void  (*Material_set_mainTexture)(void*, void*, void*) = nullptr;
    void  (*Material_SetTexture)(void*, void*, void*, void*) = nullptr;
    void  (*Material_SetColor)(void*, void*, UnityColor, void*) = nullptr;
    void  (*Material_SetFloat)(void*, void*, float, void*) = nullptr;
    void  (*Material_set_renderQueue)(void*, int, void*) = nullptr;
    void  (*Material_EnableKeyword)(void*, void*, void*) = nullptr;

    void  (*Texture2D_ctor)(void*, int, int, int, bool, void*) = nullptr;
    void  (*Texture_set_wrapMode)(void*, int, void*) = nullptr;
    void  (*Texture_set_filterMode)(void*, int, void*) = nullptr;
    bool  (*ImageConversion_LoadImage)(void*, void*, void*) = nullptr;

    void  (*Object_Destroy)(void*, void*) = nullptr;
    void* (*Object_get_name)(void*, void*) = nullptr;
    void* (*Object_FindObjectsOfType)(void*, bool, void*) = nullptr;

    float (*RenderSettings_get_fogDensity)(void*) = nullptr;
    void  (*RenderSettings_set_fogDensity)(float, void*) = nullptr;
    void  (*RenderSettings_set_ambientLight_Injected)(UnityColor*, void*) = nullptr;

    int   (*Light_get_type)(void*, void*) = nullptr;
    void  (*Light_get_color_Injected)(void*, UnityColor*, void*) = nullptr;
    void  (*Light_set_color_Injected)(void*, UnityColor*, void*) = nullptr;
    float (*Light_get_intensity)(void*, void*) = nullptr;
    void  (*Light_set_intensity)(void*, float, void*) = nullptr;
};

inline StApi g_api;

inline bool resolveApi() {
    initAuraGcHelpers();
    if (g_api.resolved) return true;
    if (!il2cppLib) { g_tco_st_status = "ERR: il2cppLib=null"; return false; }
    if (!fn_il2cpp_gchandle_new || !fn_il2cpp_gchandle_get_target) {
        g_tco_st_status = "ERR: gchandle=null";
        return false;
    }

    g_api.GameObject_ctor_name          = (void(*)(void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "GameObject", ".ctor", 1, "System.String");
    g_api.GameObject_AddComponent       = (void*(*)(void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "GameObject", "AddComponent", 1, "System.Type");
    g_api.GameObject_Find               = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "Find", 1);
    g_api.GameObject_get_transform      = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "get_transform", 0);

    g_api.Component_get_gameObject      = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Component", "get_gameObject", 0);
    g_api.Component_get_transform       = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Component", "get_transform", 0);

    g_api.Transform_SetParent           = (void(*)(void*, void*, bool, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Transform", "SetParent", 2, "Transform,System.Boolean");
    g_api.Transform_set_position        = (void(*)(void*, Vector3, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_position", 1);
    g_api.Transform_set_localPosition   = (void(*)(void*, Vector3, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_localPosition", 1);
    g_api.Transform_set_localEulerAngles= (void(*)(void*, Vector3, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_localEulerAngles", 1);
    g_api.Transform_set_localScale      = (void(*)(void*, Vector3, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_localScale", 1);
    g_api.Transform_IsChildOf           = (bool(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "IsChildOf", 1);

    g_api.Mesh_ctor                     = (void(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", ".ctor", 0);
    g_api.Mesh_set_vertices             = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_vertices", 1);
    g_api.Mesh_set_normals              = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_normals", 1);
    g_api.Mesh_set_tangents             = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_tangents", 1);
    g_api.Mesh_set_uv                   = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_uv", 1);
    g_api.Mesh_set_triangles            = (void(*)(void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Mesh", "set_triangles", 2, "System.Int32[],System.Int32");
    g_api.Mesh_RecalculateBounds        = (void(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "RecalculateBounds", 0);
    g_api.MeshFilter_set_sharedMesh     = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "MeshFilter", "set_sharedMesh", 1);
    g_api.MeshCollider_set_sharedMesh   = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "MeshCollider", "set_sharedMesh", 1);

    g_api.Renderer_get_enabled          = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "get_enabled", 0);
    g_api.Renderer_set_enabled          = (void(*)(void*, bool, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "set_enabled", 1);
    g_api.Renderer_set_sharedMaterial   = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "set_sharedMaterial", 1);

    g_api.Collider_get_enabled          = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "get_enabled", 0);
    g_api.Collider_set_enabled          = (void(*)(void*, bool, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "set_enabled", 1);
    g_api.Collider_get_isTrigger        = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "get_isTrigger", 0);

    g_api.Shader_Find                   = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Shader", "Find", 1);
    g_api.Material_ctor_shader          = (void(*)(void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Material", ".ctor", 1, "UnityEngine.Shader");
    g_api.Material_set_mainTexture      = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Material", "set_mainTexture", 1);
    g_api.Material_SetTexture           = (void(*)(void*, void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Material", "SetTexture", 2, "System.String,UnityEngine.Texture");
    g_api.Material_SetColor             = (void(*)(void*, void*, UnityColor, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Material", "SetColor", 2, "System.String,UnityEngine.Color");
    g_api.Material_SetFloat             = (void(*)(void*, void*, float, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Material", "SetFloat", 2, "System.String,System.Single");
    g_api.Material_set_renderQueue      = (void(*)(void*, int, void*))il2cpp_res::resolveMethod("UnityEngine", "Material", "set_renderQueue", 1);
    g_api.Material_EnableKeyword        = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Material", "EnableKeyword", 1);

    g_api.Texture2D_ctor                = (void(*)(void*, int, int, int, bool, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Texture2D", ".ctor", 4, "Int32,System.Int32,UnityEngine.TextureFormat,System.Boolean");
    g_api.Texture_set_wrapMode          = (void(*)(void*, int, void*))il2cpp_res::resolveMethod("UnityEngine", "Texture", "set_wrapMode", 1);
    g_api.Texture_set_filterMode        = (void(*)(void*, int, void*))il2cpp_res::resolveMethod("UnityEngine", "Texture", "set_filterMode", 1);
    g_api.ImageConversion_LoadImage     = (bool(*)(void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "ImageConversion", "LoadImage", 2, "Texture2D,System.Byte[]");

    g_api.Object_Destroy                = (void(*)(void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Object", "Destroy", 1, "UnityEngine.Object");
    g_api.Object_get_name               = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Object", "get_name", 0);

    g_api.RenderSettings_get_fogDensity = (float(*)(void*))il2cpp_res::resolveMethod("UnityEngine", "RenderSettings", "get_fogDensity", 0);
    g_api.RenderSettings_set_fogDensity = (void(*)(float, void*))il2cpp_res::resolveMethod("UnityEngine", "RenderSettings", "set_fogDensity", 1);
    g_api.RenderSettings_set_ambientLight_Injected = (void(*)(UnityColor*, void*))il2cpp_res::resolveMethod("UnityEngine", "RenderSettings", "set_ambientLight_Injected", 1);

    g_api.Light_get_type                = (int(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Light", "get_type", 0);
    g_api.Light_get_color_Injected      = (void(*)(void*, UnityColor*, void*))il2cpp_res::resolveMethod("UnityEngine", "Light", "get_color_Injected", 1);
    g_api.Light_set_color_Injected      = (void(*)(void*, UnityColor*, void*))il2cpp_res::resolveMethod("UnityEngine", "Light", "set_color_Injected", 1);
    g_api.Light_get_intensity           = (float(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Light", "get_intensity", 0);
    g_api.Light_set_intensity           = (void(*)(void*, float, void*))il2cpp_res::resolveMethod("UnityEngine", "Light", "set_intensity", 1);

    if (fn_il2cpp_resolve_icall) {
        g_api.Object_FindObjectsOfType = (void*(*)(void*, bool, void*))fn_il2cpp_resolve_icall(
            OBFUSCATE("UnityEngine.Object::FindObjectsOfType(System.Type,System.Boolean)"));
        if (!g_api.Object_FindObjectsOfType) {
            g_api.Object_FindObjectsOfType = (void*(*)(void*, bool, void*))fn_il2cpp_resolve_icall(
                OBFUSCATE("UnityEngine.Object::FindObjectsOfType"));
        }
    }

    g_api.resolved = (g_api.GameObject_ctor_name && g_api.GameObject_AddComponent &&
                      g_api.Mesh_ctor && g_api.Mesh_set_vertices && g_api.Mesh_set_triangles &&
                      g_api.Texture2D_ctor && g_api.ImageConversion_LoadImage &&
                      g_api.Material_ctor_shader && g_api.Shader_Find);
    return g_api.resolved;
}

struct VisChunkAsset {
    uint8_t  matId = 0;
    uint32_t meshGc = 0;
};

struct StAssets {
    bool loaded = false;
    std::vector<VisChunkAsset> visChunks;
    std::vector<uint32_t>      colMeshGcs;
    uint32_t                   texGcs[10] = { 0 };
    uint32_t                   matGcs[15] = { 0 };
};

inline StAssets g_assets;

struct SavedLightState {
    uint32_t   gc = 0;
    UnityColor color = { 1.0f, 1.0f, 1.0f, 1.0f };
    float      intensity = 1.0f;
};

struct StState {
    bool      active = false;
    bool      isNativeStadium = false;
    bool      appliedCols = true;
    bool      lightingApplied = false;
    float     origFogDensity = 0.002f;
    uint32_t  rootGoGc = 0;
    uint32_t  rootTfGc = 0;
    Vector3   basePos = { -33.08f, 49.47f, -301.52f };
    Vector3   lastApplyPos = { 0.f, 0.f, 0.f };
    float     lastApplyRotY = 0.0f;
    uint64_t  lastScanMs = 0;

    std::vector<uint32_t> colGoGcs;
    std::vector<SavedLightState> savedLights;
    std::unordered_map<void*, uint32_t> hiddenRends;
    std::unordered_map<void*, uint32_t> hiddenCols;
};

inline StState g_state;

inline uint64_t nowMs() {
    return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

inline void freeGcVec(std::vector<uint32_t>& v) {
    for (uint32_t& gc : v) freeGcHandle(&gc);
    v.clear();
}

inline void freeAssets() {
    for (auto& vc : g_assets.visChunks) freeGcHandle(&vc.meshGc);
    g_assets.visChunks.clear();
    freeGcVec(g_assets.colMeshGcs);
    for (int i = 0; i < 10; ++i) freeGcHandle(&g_assets.texGcs[i]);
    for (int i = 0; i < 15; ++i) freeGcHandle(&g_assets.matGcs[i]);
    g_assets.loaded = false;
}

inline bool areAssetsReady() {
    if (!g_assets.loaded || g_assets.visChunks.empty()) return false;
    for (const auto& vc : g_assets.visChunks) {
        if (!isNativeValidUnityObject(readGcHandle(vc.meshGc))) return false;
    }
    for (uint32_t gc : g_assets.colMeshGcs) {
        if (!isNativeValidUnityObject(readGcHandle(gc))) return false;
    }
    for (int i = 0; i < 10; ++i) {
        if (!isNativeValidUnityObject(readGcHandle(g_assets.texGcs[i]))) return false;
    }
    for (int i = 0; i < 15; ++i) {
        if (!isNativeValidUnityObject(readGcHandle(g_assets.matGcs[i]))) return false;
    }
    return true;
}

inline void* buildTexture(const uint8_t* bytes, size_t len) {
    if (!bytes || len == 0) return nullptr;
    void* texKlass = findClassByName("UnityEngine", "Texture2D");
    void* byteKlass = findClassByName("System", "Byte");
    if (!texKlass || !byteKlass || !fn_il2cpp_object_new || !fn_il2cpp_array_new) return nullptr;

    void* tex = fn_il2cpp_object_new(texKlass);
    if (!tex) return nullptr;
    g_api.Texture2D_ctor(tex, 4, 4, 4  , true, nullptr);

    void* arr = fn_il2cpp_array_new(byteKlass, (int)len);
    if (!arr) return nullptr;
    memcpy(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(arr) + 0x20), bytes, len);

    if (!g_api.ImageConversion_LoadImage(tex, arr, nullptr)) return nullptr;
    if (g_api.Texture_set_wrapMode) g_api.Texture_set_wrapMode(tex, 0  , nullptr);
    if (g_api.Texture_set_filterMode) g_api.Texture_set_filterMode(tex, 1  , nullptr);
    return tex;
}

inline void* buildMaterial(int matId, void* tex, void* bumpTex) {
    void* matKlass = findClassByName("UnityEngine", "Material");
    if (!matKlass || !fn_il2cpp_object_new || !fn_il2cpp_string_new) return nullptr;

    bool isCutout = (matId == 1 || matId == 9);
    void* shader = nullptr;
    bool isCutoutUnlit = false;
    if (isCutout) {
        shader = g_api.Shader_Find(fn_il2cpp_string_new(OBFUSCATE("Unlit/Transparent Cutout 2Sided")), nullptr);
        if (shader) isCutoutUnlit = true;
    }
    if (!shader) shader = g_api.Shader_Find(fn_il2cpp_string_new(OBFUSCATE("Standard")), nullptr);
    if (!shader) return nullptr;

    void* mat = fn_il2cpp_object_new(matKlass);
    if (!mat) return nullptr;
    g_api.Material_ctor_shader(mat, shader, nullptr);
    if (tex && g_api.Material_set_mainTexture) g_api.Material_set_mainTexture(mat, tex, nullptr);

    if (isCutout) {
        if (g_api.Material_SetFloat) {
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Cutoff"), (matId == 9) ? 0.25f : 0.35f, nullptr);
            if (!isCutoutUnlit) {
                g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Mode"), 1.0f, nullptr);
                g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.0f, nullptr);
                g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.0f, nullptr);
            }
        }
        if (!isCutoutUnlit && g_api.Material_EnableKeyword) {
            g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_ALPHATEST_ON"), nullptr);
        }
        if (g_api.Material_set_renderQueue) g_api.Material_set_renderQueue(mat, 2450, nullptr);
        if (g_api.Material_SetColor) g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), UnityColor{ 1, 1, 1, 1 }, nullptr);
    } else if (matId == 10) {

        if (g_api.Material_SetFloat) {
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Mode"), 3.0f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_SrcBlend"), 5.0f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_DstBlend"), 10.0f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_ZWrite"), 0.0f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.88f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.10f, nullptr);
        }
        if (g_api.Material_EnableKeyword) g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_ALPHABLEND_ON"), nullptr);
        if (g_api.Material_set_renderQueue) g_api.Material_set_renderQueue(mat, 3000, nullptr);
        if (g_api.Material_SetColor) g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), UnityColor{ 0.78f, 0.94f, 0.96f, 0.36f }, nullptr);
    } else if (matId >= 11 && matId <= 13) {

        if (g_api.Material_EnableKeyword) g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_EMISSION"), nullptr);
        if (g_api.Material_SetFloat) {
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.25f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.0f, nullptr);
        }
        if (g_api.Material_SetColor) {
            UnityColor baseCol = (matId == 11) ? UnityColor{ 1.0f, 1.0f, 1.0f, 1.0f }
                : ((matId == 12) ? UnityColor{ 0.31f, 0.16f, 0.47f, 1.0f } : UnityColor{ 1.0f, 0.87f, 0.29f, 1.0f });
            UnityColor emCol = (matId == 11) ? UnityColor{ 0.50f, 0.88f, 0.96f, 1.0f }
                : ((matId == 12) ? UnityColor{ 0.28f, 0.42f, 0.85f, 1.0f } : UnityColor{ 1.15f, 0.78f, 0.35f, 1.0f });
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), baseCol, nullptr);
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_EmissionColor"), emCol, nullptr);
        }
    } else if (matId == 14) {

        if (g_api.Material_EnableKeyword) g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_EMISSION"), nullptr);
        if (g_api.Material_SetFloat) {
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.55f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.0f, nullptr);
        }
        if (g_api.Material_SetColor) {
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), UnityColor{ 1.0f, 1.0f, 1.0f, 1.0f }, nullptr);
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_EmissionColor"), UnityColor{ 0.55f, 0.65f, 0.80f, 1.0f }, nullptr);
        }
    } else {

        if (g_api.Material_SetTexture && bumpTex) {
            g_api.Material_SetTexture(mat, fn_il2cpp_string_new("_BumpMap"), bumpTex, nullptr);
            if (g_api.Material_EnableKeyword) g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_NORMALMAP"), nullptr);
        }
        if (g_api.Material_SetFloat) {
            float gloss = 0.22f;
            float bumpS = 0.70f;
            if (matId == 3 || matId == 4) gloss = 0.08f;
            else if (matId == 2) { gloss = 0.14f; bumpS = 0.80f; }
            else if (matId == 8) gloss = 0.32f;
            else if (matId >= 5 && matId <= 7) gloss = 0.20f;
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_BumpScale"), bumpS, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), gloss, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.0f, nullptr);
        }
        if (g_api.Material_SetColor) {
            UnityColor c = { 1.0f, 1.0f, 1.0f, 1.0f };
            if (matId == 3) c = { 0.87f, 0.84f, 0.75f, 1.0f };
            else if (matId == 4) c = { 0.68f, 0.68f, 0.68f, 1.0f };
            else if (matId == 5) c = { 0.86f, 0.67f, 0.67f, 1.0f };
            else if (matId == 7) c = { 0.45f, 0.65f, 0.68f, 1.0f };
            else if (matId == 8) c = { 0.82f, 0.82f, 0.82f, 1.0f };
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), c, nullptr);
        }
    }
    return mat;
}

inline bool ensureAssetsLoaded() {
    if (areAssetsReady()) return true;
    if (!resolveApi()) return false;

    EpakData epak;
    if (!epakAcquireData(EPAK_TCO_STADIUM, epak) || epak.rawBlob.empty()) {
        int st = epakGetState(EPAK_TCO_STADIUM);
        if (st == EPAK_ERROR) g_tco_st_status = "Ошибка загрузки карты";
        else g_tco_st_status = "Загрузка карты: " + std::to_string(epakGetProgress(EPAK_TCO_STADIUM)) + "%";
        return false;
    }

    const uint8_t* pakBytes = epak.rawBlob.data();
    size_t pakSize = epak.rawBlob.size();
    if (pakSize < sizeof(StPakHeader)) { g_tco_st_status = "ERR: pak size"; return false; }

    StPakHeader hdr{};
    memcpy(&hdr, pakBytes, sizeof(StPakHeader));
    if (memcmp(hdr.magic, "STMP", 4) != 0 || hdr.version != 1 || hdr.texCount != 10) {
        g_tco_st_status = "ERR: pak magic";
        return false;
    }

    uint64_t expectedSize = sizeof(StPakHeader) + (uint64_t)hdr.geomZlibSize;
    for (int i = 0; i < 10; ++i) expectedSize += hdr.texSize[i];
    if (expectedSize != pakSize) { g_tco_st_status = "ERR: pak len"; return false; }

    const uint8_t* payload = pakBytes + sizeof(StPakHeader);
    uint32_t actualCrc = (uint32_t)crc32(0L, payload, (uInt)(pakSize - sizeof(StPakHeader)));
    if (actualCrc != hdr.crc32) { g_tco_st_status = "ERR: pak crc"; return false; }

    freeAssets();

    std::vector<uint8_t> raw(hdr.geomRawSize);
    uLongf destLen = static_cast<uLongf>(hdr.geomRawSize);
    if (uncompress(raw.data(), &destLen, payload, static_cast<uLong>(hdr.geomZlibSize)) != Z_OK) {
        g_tco_st_status = "ERR: zlib";
        return false;
    }

    void* meshKlass  = findClassByName("UnityEngine", "Mesh");
    void* vec3Klass  = findClassByName("UnityEngine", "Vector3");
    void* vec4Klass  = findClassByName("UnityEngine", "Vector4");
    void* vec2Klass  = findClassByName("UnityEngine", "Vector2");
    void* int32Klass = findClassByName("System", "Int32");
    if (!meshKlass || !vec3Klass || !vec2Klass || !int32Klass || !fn_il2cpp_object_new || !fn_il2cpp_array_new) {
        g_tco_st_status = "ERR: il2cpp classes";
        return false;
    }

    const uint8_t* cur = raw.data();
    const uint8_t* end = raw.data() + destLen;
    if (cur + 4 > end) return false;
    uint16_t visCount = 0, colCount = 0;
    memcpy(&visCount, cur, 2);
    memcpy(&colCount, cur + 2, 2);
    cur += 4;
    if (visCount == 0 || visCount > 64 || colCount > 64) return false;

    for (uint16_t ci = 0; ci < visCount; ++ci) {
        if (cur + 9 > end) { freeAssets(); return false; }
        uint8_t matId = cur[0];
        uint32_t vCount = 0, iCount = 0;
        memcpy(&vCount, cur + 1, 4);
        memcpy(&iCount, cur + 5, 4);
        cur += 9;

        size_t need = (size_t)vCount * 12 + (size_t)vCount * 3 + (size_t)vCount * 4 + (size_t)vCount * 8 + (size_t)iCount * 2;
        if (cur + need > end || matId >= 15) { freeAssets(); return false; }

        void* mesh = fn_il2cpp_object_new(meshKlass);
        if (!mesh) { freeAssets(); return false; }
        g_api.Mesh_ctor(mesh, nullptr);

        void* vArr   = fn_il2cpp_array_new(vec3Klass, (int)vCount);
        void* nArr   = fn_il2cpp_array_new(vec3Klass, (int)vCount);
        void* tanArr = (vec4Klass && g_api.Mesh_set_tangents) ? fn_il2cpp_array_new(vec4Klass, (int)vCount) : nullptr;
        void* uvArr  = fn_il2cpp_array_new(vec2Klass, (int)vCount);
        void* tArr   = fn_il2cpp_array_new(int32Klass, (int)iCount);
        if (!vArr || !nArr || !uvArr || !tArr) { freeAssets(); return false; }

        float*   vp  = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(vArr) + 0x20);
        float*   np  = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(nArr) + 0x20);
        float*   uvp = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(uvArr) + 0x20);
        int32_t* tp  = reinterpret_cast<int32_t*>(reinterpret_cast<uintptr_t>(tArr) + 0x20);

        memcpy(vp, cur, (size_t)vCount * 12);
        cur += (size_t)vCount * 12;

        const int8_t* nSrc = reinterpret_cast<const int8_t*>(cur);
        cur += (size_t)vCount * 3;
        for (uint32_t i = 0; i < vCount; ++i) {
            float nx = (float)nSrc[i * 3 + 0] * (1.0f / 127.0f);
            float ny = (float)nSrc[i * 3 + 1] * (1.0f / 127.0f);
            float nz = (float)nSrc[i * 3 + 2] * (1.0f / 127.0f);
            float l = sqrtf(nx * nx + ny * ny + nz * nz);
            if (l > 1e-4f) { float inv = 1.0f / l; nx *= inv; ny *= inv; nz *= inv; }
            else { nx = 0.0f; ny = 1.0f; nz = 0.0f; }
            np[i * 3 + 0] = nx; np[i * 3 + 1] = ny; np[i * 3 + 2] = nz;
        }

        const int8_t* tanSrc = reinterpret_cast<const int8_t*>(cur);
        cur += (size_t)vCount * 4;
        if (tanArr) {
            float* tanP = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(tanArr) + 0x20);
            for (uint32_t i = 0; i < vCount; ++i) {
                tanP[i * 4 + 0] = (float)tanSrc[i * 4 + 0] * (1.0f / 127.0f);
                tanP[i * 4 + 1] = (float)tanSrc[i * 4 + 1] * (1.0f / 127.0f);
                tanP[i * 4 + 2] = (float)tanSrc[i * 4 + 2] * (1.0f / 127.0f);
                tanP[i * 4 + 3] = (tanSrc[i * 4 + 3] < 0) ? -1.0f : 1.0f;
            }
        }

        memcpy(uvp, cur, (size_t)vCount * 8);
        cur += (size_t)vCount * 8;

        const uint16_t* idxSrc = reinterpret_cast<const uint16_t*>(cur);
        cur += (size_t)iCount * 2;
        for (uint32_t i = 0; i < iCount; ++i) tp[i] = (int32_t)idxSrc[i];

        g_api.Mesh_set_vertices(mesh, vArr, nullptr);
        g_api.Mesh_set_normals(mesh, nArr, nullptr);
        if (tanArr && g_api.Mesh_set_tangents) g_api.Mesh_set_tangents(mesh, tanArr, nullptr);
        g_api.Mesh_set_uv(mesh, uvArr, nullptr);
        g_api.Mesh_set_triangles(mesh, tArr, nullptr);
        g_api.Mesh_RecalculateBounds(mesh, nullptr);

        uint32_t mGc = makeGcHandle(mesh);
        if (!mGc) { freeAssets(); return false; }
        g_assets.visChunks.push_back({ matId, mGc });
    }

    for (uint16_t ci = 0; ci < colCount; ++ci) {
        if (cur + 8 > end) { freeAssets(); return false; }
        uint32_t vCount = 0, iCount = 0;
        memcpy(&vCount, cur, 4);
        memcpy(&iCount, cur + 4, 4);
        cur += 8;

        size_t need = (size_t)vCount * 12 + (size_t)iCount * 2;
        if (cur + need > end) { freeAssets(); return false; }

        void* mesh = fn_il2cpp_object_new(meshKlass);
        if (!mesh) { freeAssets(); return false; }
        g_api.Mesh_ctor(mesh, nullptr);

        void* vArr = fn_il2cpp_array_new(vec3Klass, (int)vCount);
        void* tArr = fn_il2cpp_array_new(int32Klass, (int)iCount);
        if (!vArr || !tArr) { freeAssets(); return false; }

        float*   vp = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(vArr) + 0x20);
        int32_t* tp = reinterpret_cast<int32_t*>(reinterpret_cast<uintptr_t>(tArr) + 0x20);
        memcpy(vp, cur, (size_t)vCount * 12);
        cur += (size_t)vCount * 12;

        const uint16_t* idxSrc = reinterpret_cast<const uint16_t*>(cur);
        cur += (size_t)iCount * 2;
        for (uint32_t i = 0; i < iCount; ++i) tp[i] = (int32_t)idxSrc[i];

        g_api.Mesh_set_vertices(mesh, vArr, nullptr);
        g_api.Mesh_set_triangles(mesh, tArr, nullptr);
        g_api.Mesh_RecalculateBounds(mesh, nullptr);

        uint32_t mGc = makeGcHandle(mesh);
        if (!mGc) { freeAssets(); return false; }
        g_assets.colMeshGcs.push_back(mGc);
    }

    raw.clear();
    raw.shrink_to_fit();

    const uint8_t* texPtr = payload + hdr.geomZlibSize;
    for (int i = 0; i < 10; ++i) {
        void* tx = buildTexture(texPtr, hdr.texSize[i]);
        texPtr += hdr.texSize[i];
        if (!tx) { g_tco_st_status = "ERR: tex " + std::to_string(i); freeAssets(); return false; }
        g_assets.texGcs[i] = makeGcHandle(tx);
    }

    static const int matToTex[15] = { 0, 1, 2, 3, 3, 4, 4, 4, 5, 6, -1, -1, -1, -1, 7 };
    for (int i = 0; i < 15; ++i) {
        void* tx = (matToTex[i] >= 0) ? readGcHandle(g_assets.texGcs[matToTex[i]]) : nullptr;
        void* bump = (i == 0) ? readGcHandle(g_assets.texGcs[8]) : ((i == 2) ? readGcHandle(g_assets.texGcs[9]) : nullptr);
        void* mat = buildMaterial(i, tx, bump);
        if (!mat) { g_tco_st_status = "ERR: mat " + std::to_string(i); freeAssets(); return false; }
        g_assets.matGcs[i] = makeGcHandle(mat);
    }

    epakReleaseCpuRam(EPAK_TCO_STADIUM);
    g_assets.loaded = true;
    return areAssetsReady();
}

inline void* createEmptyGo(const char* name, void* parentTf) {
    void* goKlass = findClassByName("UnityEngine", "GameObject");
    if (!goKlass || !fn_il2cpp_object_new || !fn_il2cpp_string_new) return nullptr;
    void* go = fn_il2cpp_object_new(goKlass);
    if (!go) return nullptr;
    g_api.GameObject_ctor_name(go, fn_il2cpp_string_new(name), nullptr);
    void* tf = g_api.GameObject_get_transform(go, nullptr);
    if (tf && parentTf && g_api.Transform_SetParent) {
        g_api.Transform_SetParent(tf, parentTf, false, nullptr);
        if (g_api.Transform_set_localPosition)    g_api.Transform_set_localPosition(tf, {0,0,0}, nullptr);
        if (g_api.Transform_set_localEulerAngles) g_api.Transform_set_localEulerAngles(tf, {0,0,0}, nullptr);
        if (g_api.Transform_set_localScale)       g_api.Transform_set_localScale(tf, {1,1,1}, nullptr);
    }
    return go;
}

inline bool isSafeSkipName(const std::string& name) {
    if (name.empty()) return false;
    std::string s = name;
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s.find("car")      != std::string::npos ||
           s.find("wheel")    != std::string::npos ||
           s.find("player")   != std::string::npos ||
           s.find("skid")     != std::string::npos ||
           s.find("neon")     != std::string::npos ||
           s.find("flame")    != std::string::npos ||
           s.find("particle") != std::string::npos ||
           s.find("smoke")    != std::string::npos ||
           s.find("canvas")   != std::string::npos ||
           s.find("camera")   != std::string::npos ||
           s.find("coin")     != std::string::npos ||
           s.find("crown")    != std::string::npos ||
           s.find("bomb")     != std::string::npos ||
           s.find("fuel")     != std::string::npos ||
           s.find("element")  != std::string::npos ||
           s.find("tco_")     != std::string::npos;
}

inline void collectCarRoots(std::vector<void*>& outTfs) {
    if (!g_api.Object_FindObjectsOfType || !g_api.Component_get_transform) return;
    const char* carTypes[] = { "LerpCar", "RCC_CarControllerV3", "PhotonView" };
    for (const char* tn : carTypes) {
        void* tp = findTypeObject("", tn);
        if (!tp) continue;
        void* arr = g_api.Object_FindObjectsOfType(tp, false, nullptr);
        if (!arr || !isValidPtr((uintptr_t)arr)) continue;
        int len = 0;
        if (KittyMemory::memRead(&len, reinterpret_cast<const void*>((uintptr_t)arr + 0x18), sizeof(int)) != KittyMemory::SUCCESS) continue;
        if (len <= 0 || len > 512) continue;
        for (int i = 0; i < len; ++i) {
            void* comp = nullptr;
            if (KittyMemory::memRead(&comp, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*)) != KittyMemory::SUCCESS) continue;
            if (!isNativeValidUnityObject(comp)) continue;
            void* tf = g_api.Component_get_transform(comp, nullptr);
            if (isNativeValidUnityObject(tf)) outTfs.push_back(tf);
        }
    }
}

inline void hideOldWorld(bool hideColliders) {
    if (!g_api.Object_FindObjectsOfType || !g_api.Component_get_transform || !g_api.Transform_IsChildOf) return;
    void* rootTf = readGcHandle(g_state.rootTfGc);
    void* stGo = g_api.GameObject_Find ? g_api.GameObject_Find(fn_il2cpp_string_new("StadiumSmallNew"), nullptr) : nullptr;
    void* stTf = (isNativeValidUnityObject(stGo) && g_api.GameObject_get_transform)
        ? g_api.GameObject_get_transform(stGo, nullptr) : nullptr;
    void* trampGo = g_api.GameObject_Find ? g_api.GameObject_Find(fn_il2cpp_string_new("Tramplins"), nullptr) : nullptr;
    void* trampTf = (isNativeValidUnityObject(trampGo) && g_api.GameObject_get_transform)
        ? g_api.GameObject_get_transform(trampGo, nullptr) : nullptr;

    std::vector<void*> carTfs;
    if (!isNativeValidUnityObject(stTf)) {
        collectCarRoots(carTfs);
    }

    auto shouldTouch = [&](void* comp, bool checkTrigger) -> bool {
        if (!isNativeValidUnityObject(comp)) return false;
        void* tf = g_api.Component_get_transform(comp, nullptr);
        if (!isNativeValidUnityObject(tf)) return false;
        if (isNativeValidUnityObject(rootTf) && g_api.Transform_IsChildOf(tf, rootTf, nullptr)) return false;
        if (checkTrigger && g_api.Collider_get_isTrigger && g_api.Collider_get_isTrigger(comp, nullptr)) return false;

        if (isNativeValidUnityObject(stTf)) {
            bool underSt = g_api.Transform_IsChildOf(tf, stTf, nullptr);
            bool underTramp = isNativeValidUnityObject(trampTf) && g_api.Transform_IsChildOf(tf, trampTf, nullptr);
            if (!underSt && !underTramp) return false;
        } else {
            for (void* ctf : carTfs) {
                if (g_api.Transform_IsChildOf(tf, ctf, nullptr)) return false;
            }
        }

        if (g_api.Component_get_gameObject && g_api.Object_get_name) {
            void* go = g_api.Component_get_gameObject(comp, nullptr);
            if (isNativeValidUnityObject(go)) {
                void* mName = g_api.Object_get_name(go, nullptr);
                if (mName && isValidPtr((uintptr_t)mName)) {
                    if (isSafeSkipName(readMonoString((uintptr_t)mName))) return false;
                }
            }
        }
        return true;
    };

    void* rendType = findTypeObject("UnityEngine", "Renderer");
    if (rendType && g_api.Renderer_set_enabled) {
        void* arr = g_api.Object_FindObjectsOfType(rendType, false, nullptr);
        int len = 0;
        if (arr && isValidPtr((uintptr_t)arr) &&
            KittyMemory::memRead(&len, reinterpret_cast<const void*>((uintptr_t)arr + 0x18), sizeof(int)) == KittyMemory::SUCCESS &&
            len > 0 && len < 8000) {
            for (int i = 0; i < len; ++i) {
                void* r = nullptr;
                if (KittyMemory::memRead(&r, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*)) != KittyMemory::SUCCESS) continue;
                if (!shouldTouch(r, false)) continue;
                if (g_state.hiddenRends.find(r) != g_state.hiddenRends.end()) continue;
                bool curEn = g_api.Renderer_get_enabled ? g_api.Renderer_get_enabled(r, nullptr) : true;
                if (curEn) {
                    g_api.Renderer_set_enabled(r, false, nullptr);
                    uint32_t gc = makeGcHandle(r);
                    if (gc) g_state.hiddenRends[r] = gc;
                }
            }
        }
    }

    if (hideColliders && g_api.Collider_set_enabled) {
        void* colType = findTypeObject("UnityEngine", "Collider");
        void* wheelColKlass = findClassByName("UnityEngine", "WheelCollider");
        if (colType) {
            void* arr = g_api.Object_FindObjectsOfType(colType, false, nullptr);
            int len = 0;
            if (arr && isValidPtr((uintptr_t)arr) &&
                KittyMemory::memRead(&len, reinterpret_cast<const void*>((uintptr_t)arr + 0x18), sizeof(int)) == KittyMemory::SUCCESS &&
                len > 0 && len < 8000) {
                for (int i = 0; i < len; ++i) {
                    void* c = nullptr;
                    if (KittyMemory::memRead(&c, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*)) != KittyMemory::SUCCESS) continue;
                    if (!shouldTouch(c, true)) continue;
                    if (wheelColKlass && fn_il2cpp_object_get_class && fn_il2cpp_object_get_class(c) == wheelColKlass) continue;
                    if (g_state.hiddenCols.find(c) != g_state.hiddenCols.end()) continue;
                    bool curEn = g_api.Collider_get_enabled ? g_api.Collider_get_enabled(c, nullptr) : true;
                    if (curEn) {
                        g_api.Collider_set_enabled(c, false, nullptr);
                        uint32_t gc = makeGcHandle(c);
                        if (gc) g_state.hiddenCols[c] = gc;
                    }
                }
            }
        }
    }
}

inline void restoreStadiumLighting(bool applyRenderSettings) {
    for (auto& sl : g_state.savedLights) {
        void* lt = readGcHandle(sl.gc);
        if (isNativeValidUnityObject(lt)) {
            if (g_api.Light_set_color_Injected) g_api.Light_set_color_Injected(lt, &sl.color, nullptr);
            if (g_api.Light_set_intensity)      g_api.Light_set_intensity(lt, sl.intensity, nullptr);
        }
        uint32_t tmp = sl.gc;
        freeGcHandle(&tmp);
    }
    g_state.savedLights.clear();

    if (applyRenderSettings && g_state.lightingApplied) {
        if (g_api.RenderSettings_set_fogDensity) {
            g_api.RenderSettings_set_fogDensity(g_state.origFogDensity, nullptr);
        }
        if (g_api.RenderSettings_set_ambientLight_Injected && g_state.isNativeStadium) {
            UnityColor defAmb = { 0.70f, 0.72f, 0.75f, 1.0f };
            g_api.RenderSettings_set_ambientLight_Injected(&defAmb, nullptr);
        }
    }
    g_state.lightingApplied = false;
}

inline void applyStadiumLighting() {
    if (g_state.lightingApplied) return;
    if (g_api.RenderSettings_get_fogDensity && g_api.RenderSettings_set_fogDensity) {
        g_state.origFogDensity = g_api.RenderSettings_get_fogDensity(nullptr);
        g_api.RenderSettings_set_fogDensity(0.0020f, nullptr);
    }
    if (g_api.RenderSettings_set_ambientLight_Injected) {
        UnityColor stAmb = { 0.54f, 0.57f, 0.64f, 1.0f };
        g_api.RenderSettings_set_ambientLight_Injected(&stAmb, nullptr);
    }
    void* lightType = findTypeObject("UnityEngine", "Light");
    if (lightType && g_api.Object_FindObjectsOfType && g_api.Light_get_type) {
        void* arr = g_api.Object_FindObjectsOfType(lightType, false, nullptr);
        int len = 0;
        if (arr && isValidPtr((uintptr_t)arr) &&
            KittyMemory::memRead(&len, reinterpret_cast<const void*>((uintptr_t)arr + 0x18), sizeof(int)) == KittyMemory::SUCCESS &&
            len > 0 && len < 256) {
            for (int i = 0; i < len; ++i) {
                void* lt = nullptr;
                if (KittyMemory::memRead(&lt, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*)) != KittyMemory::SUCCESS) continue;
                if (!isNativeValidUnityObject(lt)) continue;
                if (g_api.Light_get_type(lt, nullptr) != 1  ) continue;

                SavedLightState st{};
                st.gc = makeGcHandle(lt);
                if (g_api.Light_get_color_Injected) g_api.Light_get_color_Injected(lt, &st.color, nullptr);
                if (g_api.Light_get_intensity)      st.intensity = g_api.Light_get_intensity(lt, nullptr);
                if (st.gc) g_state.savedLights.push_back(st);

                UnityColor sunCol = { 1.00f, 0.98f, 0.95f, 1.0f };
                if (g_api.Light_set_color_Injected) g_api.Light_set_color_Injected(lt, &sunCol, nullptr);
                if (g_api.Light_set_intensity) {
                    float newI = st.intensity * 1.10f;
                    if (newI < 0.62f) newI = 0.62f;
                    if (newI > 0.78f) newI = 0.78f;
                    g_api.Light_set_intensity(lt, newI, nullptr);
                }
            }
        }
    }
    g_state.lightingApplied = true;
}

inline void restoreOldColliders() {
    for (auto& kv : g_state.hiddenCols) {
        void* c = readGcHandle(kv.second);
        if (isNativeValidUnityObject(c) && g_api.Collider_set_enabled) {
            g_api.Collider_set_enabled(c, true, nullptr);
        }
        uint32_t tmp = kv.second;
        freeGcHandle(&tmp);
    }
    g_state.hiddenCols.clear();
}

inline void restoreOldWorld(bool destroyRoot) {
    restoreStadiumLighting(true);
    restoreOldColliders();
    for (auto& kv : g_state.hiddenRends) {
        void* r = readGcHandle(kv.second);
        if (isNativeValidUnityObject(r) && g_api.Renderer_set_enabled) {
            g_api.Renderer_set_enabled(r, true, nullptr);
        }
        uint32_t tmp = kv.second;
        freeGcHandle(&tmp);
    }
    g_state.hiddenRends.clear();

    freeGcVec(g_state.colGoGcs);
    if (destroyRoot) {
        void* rootGo = readGcHandle(g_state.rootGoGc);
        if (isNativeValidUnityObject(rootGo) && g_api.Object_Destroy) {
            g_api.Object_Destroy(rootGo, nullptr);
        }
    }
    freeGcHandle(&g_state.rootGoGc);
    freeGcHandle(&g_state.rootTfGc);
    g_state.active = false;
}

inline void resetOnRoomExit() {
    restoreStadiumLighting(false);
    for (auto& kv : g_state.hiddenRends) { uint32_t tmp = kv.second; freeGcHandle(&tmp); }
    g_state.hiddenRends.clear();
    for (auto& kv : g_state.hiddenCols) { uint32_t tmp = kv.second; freeGcHandle(&tmp); }
    g_state.hiddenCols.clear();
    freeGcVec(g_state.colGoGcs);
    freeGcHandle(&g_state.rootGoGc);
    freeGcHandle(&g_state.rootTfGc);
    g_state.active = false;
}

inline bool spawnWorld() {
    if (!ensureAssetsLoaded()) return false;

    void* mfType = findTypeObject("UnityEngine", "MeshFilter");
    void* mrType = findTypeObject("UnityEngine", "MeshRenderer");
    void* mcType = findTypeObject("UnityEngine", "MeshCollider");
    if (!mfType || !mrType || !mcType || !g_api.MeshFilter_set_sharedMesh ||
        !g_api.Renderer_set_sharedMaterial || !g_api.MeshCollider_set_sharedMesh) {
        return false;
    }

    void* rootGo = createEmptyGo("TCO_Stadium_Root", nullptr);
    if (!rootGo) return false;
    void* rootTf = g_api.GameObject_get_transform(rootGo, nullptr);
    if (!rootTf) { g_api.Object_Destroy(rootGo, nullptr); return false; }

    g_state.rootGoGc = makeGcHandle(rootGo);
    g_state.rootTfGc = makeGcHandle(rootTf);

    void* stGo = g_api.GameObject_Find ? g_api.GameObject_Find(fn_il2cpp_string_new("StadiumSmallNew"), nullptr) : nullptr;
    g_state.isNativeStadium = isNativeValidUnityObject(stGo);
    if (g_state.isNativeStadium) {
        g_state.basePos = { -33.08f, 49.47f, -301.52f };
    } else {
        g_state.basePos = { carpos.x, carpos.y - 0.35f, carpos.z };
    }

    Vector3 targetPos = {
        g_state.basePos.x + opt_tco_st_offset_x,
        g_state.basePos.y + opt_tco_st_offset_y,
        g_state.basePos.z + opt_tco_st_offset_z
    };
    g_api.Transform_set_position(rootTf, targetPos, nullptr);
    g_api.Transform_set_localEulerAngles(rootTf, { 0.0f, opt_tco_st_rot_y, 0.0f }, nullptr);
    g_state.lastApplyPos = targetPos;
    g_state.lastApplyRotY = opt_tco_st_rot_y;

    for (size_t i = 0; i < g_assets.visChunks.size(); ++i) {
        const auto& vc = g_assets.visChunks[i];
        void* mesh = readGcHandle(vc.meshGc);
        void* mat  = readGcHandle(g_assets.matGcs[vc.matId]);
        if (!mesh || !mat) continue;

        char nm[48];
        snprintf(nm, sizeof(nm), "TCO_ST_Vis_%zu", i);
        void* go = createEmptyGo(nm, rootTf);
        if (!go) continue;
        void* mf = g_api.GameObject_AddComponent(go, mfType, nullptr);
        void* mr = g_api.GameObject_AddComponent(go, mrType, nullptr);
        if (mf) g_api.MeshFilter_set_sharedMesh(mf, mesh, nullptr);
        if (mr) g_api.Renderer_set_sharedMaterial(mr, mat, nullptr);
    }

    for (size_t i = 0; i < g_assets.colMeshGcs.size(); ++i) {
        void* mesh = readGcHandle(g_assets.colMeshGcs[i]);
        if (!mesh) continue;

        char nm[48];
        snprintf(nm, sizeof(nm), "TCO_ST_Col_%zu", i);
        void* go = createEmptyGo(nm, rootTf);
        if (!go) continue;
        void* mc = g_api.GameObject_AddComponent(go, mcType, nullptr);
        if (mc) {
            g_api.MeshCollider_set_sharedMesh(mc, mesh, nullptr);
            if (g_api.Collider_set_enabled) {
                g_api.Collider_set_enabled(mc, opt_tco_st_colliders, nullptr);
            }
            g_state.colGoGcs.push_back(makeGcHandle(mc));
        }
    }

    g_state.appliedCols = opt_tco_st_colliders;
    g_state.active = true;
    g_state.lastScanMs = 0;
    hideOldWorld(opt_tco_st_colliders);
    applyStadiumLighting();

    char sbuf[96];
    snprintf(sbuf, sizeof(sbuf), "ВКЛ (%s | %zu меш, %zu кол, скрыто %zu)",
        g_state.isNativeStadium ? "Стадион" : "Кастом",
        g_assets.visChunks.size(), g_state.colGoGcs.size(), g_state.hiddenRends.size());
    g_tco_st_status = sbuf;
    return true;
}

inline void tick(void* localRccInstance) {
    if (!opt_tco_stadium) {
        if (g_state.active) {
            restoreOldWorld(true);
        }
        g_tco_st_status = "Выкл";
        return;
    }

    if (g_state.active) {
        void* rGo = readGcHandle(g_state.rootGoGc);
        if (!isNativeValidUnityObject(rGo)) {
            resetOnRoomExit();
        }
    }

    if (!g_state.active) {
        opt_tco_winterlake = false;
        if (!spawnWorld()) return;
    }

    void* rootTf = readGcHandle(g_state.rootTfGc);
    if (isNativeValidUnityObject(rootTf)) {
        Vector3 wantPos = {
            g_state.basePos.x + opt_tco_st_offset_x,
            g_state.basePos.y + opt_tco_st_offset_y,
            g_state.basePos.z + opt_tco_st_offset_z
        };
        if (fabsf(wantPos.x - g_state.lastApplyPos.x) > 0.01f ||
            fabsf(wantPos.y - g_state.lastApplyPos.y) > 0.01f ||
            fabsf(wantPos.z - g_state.lastApplyPos.z) > 0.01f) {
            g_api.Transform_set_position(rootTf, wantPos, nullptr);
            g_state.lastApplyPos = wantPos;
        }
        if (fabsf(opt_tco_st_rot_y - g_state.lastApplyRotY) > 0.05f) {
            g_api.Transform_set_localEulerAngles(rootTf, { 0.0f, opt_tco_st_rot_y, 0.0f }, nullptr);
            g_state.lastApplyRotY = opt_tco_st_rot_y;
        }
    }

    if (opt_tco_st_colliders != g_state.appliedCols) {
        g_state.appliedCols = opt_tco_st_colliders;
        for (uint32_t mcGc : g_state.colGoGcs) {
            void* mc = readGcHandle(mcGc);
            if (isNativeValidUnityObject(mc) && g_api.Collider_set_enabled) {
                g_api.Collider_set_enabled(mc, opt_tco_st_colliders, nullptr);
            }
        }
        if (opt_tco_st_colliders) {
            hideOldWorld(true);
        } else {
            restoreOldColliders();
        }
    }

    uint64_t now = nowMs();
    if (now - g_state.lastScanMs > 2000ULL) {
        g_state.lastScanMs = now;
        hideOldWorld(opt_tco_st_colliders);
    }

    if (g_tco_st_tp_center_req) {
        g_tco_st_tp_center_req = false;
        if (localRccInstance && isNativeValidUnityObject(localRccInstance) && get_transform && g_api.Transform_set_position) {
            void* carTf = get_transform(localRccInstance);
            if (isNativeValidUnityObject(carTf)) {
                Vector3 tp = {
                    g_state.lastApplyPos.x,
                    g_state.lastApplyPos.y + 1.8f,
                    g_state.lastApplyPos.z
                };
                g_api.Transform_set_position(carTf, tp, nullptr);
                safeHeapWrite(reinterpret_cast<uintptr_t>(localRccInstance) + 0x1B4, &tp, sizeof(Vector3));
                carpos = tp;
                void* rb = nullptr;
                KittyMemory::memRead(&rb, reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(localRccInstance) + 0x78), sizeof(void*));
                if (isNativeValidUnityObject(rb) && Rigidbody__set_velocity) {
                    Rigidbody__set_velocity(rb, Vector3{ 0.f, 0.f, 0.f });
                }
            }
        }
    }
}

}

void resetTcoStadiumOnRoomExit() {
    tco_st::resetOnRoomExit();
}

#endif
