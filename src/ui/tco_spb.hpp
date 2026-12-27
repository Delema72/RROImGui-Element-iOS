#ifndef ELEMENT_TCO_SPB_HPP
#define ELEMENT_TCO_SPB_HPP

#include <zlib.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace tco_spb {

#pragma pack(push, 1)
struct SpbPakHeader {
    char     magic[4];
    uint32_t version;
    uint32_t geomRawSize;
    uint32_t geomZlibSize;
    uint32_t texCount;
    uint32_t texSize[16];
    uint32_t crc32;
};
#pragma pack(pop)
static_assert(sizeof(SpbPakHeader) == 88, "SpbPakHeader must be 88 bytes");

struct Quaternion { float x, y, z, w; };
struct Vector2    { float x, y; };

struct SpbApi {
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
    void  (*Transform_set_localRotation_Injected)(void*, Quaternion*, void*) = nullptr;
    void  (*Transform_set_localEulerAngles)(void*, Vector3, void*) = nullptr;
    void  (*Transform_set_localScale)(void*, Vector3, void*) = nullptr;
    bool  (*Transform_IsChildOf)(void*, void*, void*) = nullptr;

    void  (*Mesh_ctor)(void*, void*) = nullptr;
    void  (*Mesh_set_vertices)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_normals)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_tangents)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_uv)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_triangles)(void*, void*, void*) = nullptr;
    void  (*Mesh_set_subMeshCount)(void*, int) = nullptr;
    void  (*Mesh_SetTrianglesImpl)(void*, int, int, void*, int, int, int, bool, int, void*) = nullptr;
    void  (*Mesh_RecalculateBounds)(void*, void*) = nullptr;
    void  (*MeshFilter_set_sharedMesh)(void*, void*, void*) = nullptr;
    void  (*MeshCollider_set_sharedMesh)(void*, void*, void*) = nullptr;

    bool  (*Renderer_get_enabled)(void*, void*) = nullptr;
    void  (*Renderer_set_enabled)(void*, bool, void*) = nullptr;
    void  (*Renderer_set_sharedMaterial)(void*, void*, void*) = nullptr;
    void  (*Renderer_set_sharedMaterials)(void*, void*, void*) = nullptr;

    bool  (*Collider_get_enabled)(void*, void*) = nullptr;
    void  (*Collider_set_enabled)(void*, bool, void*) = nullptr;
    bool  (*Collider_get_isTrigger)(void*, void*) = nullptr;

    void* (*Shader_Find)(void*, void*) = nullptr;
    void  (*Material_ctor_shader)(void*, void*, void*) = nullptr;
    void  (*Material_set_mainTexture)(void*, void*, void*) = nullptr;
    void  (*Material_set_mainTextureScale)(void*, Vector2, void*) = nullptr;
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

    void  (*UILabel_set_text)(void*, void*, void*) = nullptr;
    void  (*UITexture_set_mainTexture)(void*, void*, void*) = nullptr;
    int   (*ObscuredInt_op_Implicit)(uint64_t, uint64_t) = nullptr;
};

inline SpbApi g_api;

inline bool resolveApi() {
    initAuraGcHelpers();
    if (g_api.resolved) return true;
    if (!il2cppLib) { g_tco_spb_status = "ERR: il2cppLib=null"; return false; }
    if (!fn_il2cpp_gchandle_new || !fn_il2cpp_gchandle_get_target) {
        g_tco_spb_status = "ERR: gchandle=null";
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
    g_api.Transform_set_localRotation_Injected = (void(*)(void*, Quaternion*, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_localRotation_Injected", 1);
    g_api.Transform_set_localEulerAngles= (void(*)(void*, Vector3, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_localEulerAngles", 1);
    g_api.Transform_set_localScale      = (void(*)(void*, Vector3, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_localScale", 1);
    g_api.Transform_IsChildOf           = (bool(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "IsChildOf", 1);

    g_api.Mesh_ctor                     = (void(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", ".ctor", 0);
    g_api.Mesh_set_vertices             = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_vertices", 1);
    g_api.Mesh_set_normals              = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_normals", 1);
    g_api.Mesh_set_tangents             = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_tangents", 1);
    g_api.Mesh_set_uv                   = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "set_uv", 1);
    g_api.Mesh_set_triangles            = (void(*)(void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Mesh", "set_triangles", 2, "System.Int32[],System.Int32");
    g_api.Mesh_SetTrianglesImpl         = (void(*)(void*, int, int, void*, int, int, int, bool, int, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "SetTrianglesImpl", 8);
    g_api.Mesh_RecalculateBounds        = (void(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Mesh", "RecalculateBounds", 0);
    g_api.MeshFilter_set_sharedMesh     = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "MeshFilter", "set_sharedMesh", 1);
    g_api.MeshCollider_set_sharedMesh   = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "MeshCollider", "set_sharedMesh", 1);

    g_api.Renderer_get_enabled          = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "get_enabled", 0);
    g_api.Renderer_set_enabled          = (void(*)(void*, bool, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "set_enabled", 1);
    g_api.Renderer_set_sharedMaterial   = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "set_sharedMaterial", 1);
    g_api.Renderer_set_sharedMaterials  = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "set_sharedMaterials", 1);

    g_api.Collider_get_enabled          = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "get_enabled", 0);
    g_api.Collider_set_enabled          = (void(*)(void*, bool, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "set_enabled", 1);
    g_api.Collider_get_isTrigger        = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "get_isTrigger", 0);

    g_api.Shader_Find                   = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Shader", "Find", 1);
    g_api.Material_ctor_shader          = (void(*)(void*, void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Material", ".ctor", 1, "UnityEngine.Shader");
    g_api.Material_set_mainTexture      = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Material", "set_mainTexture", 1);
    g_api.Material_set_mainTextureScale = (void(*)(void*, Vector2, void*))il2cpp_res::resolveMethod("UnityEngine", "Material", "set_mainTextureScale", 1);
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

    g_api.UILabel_set_text              = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("", "UILabel", "set_text", 1);
    g_api.UITexture_set_mainTexture     = (void(*)(void*, void*, void*))il2cpp_res::resolveMethod("", "UITexture", "set_mainTexture", 1);
    g_api.ObscuredInt_op_Implicit       = (int(*)(uint64_t, uint64_t))il2cpp_res::resolveMethodSig("CodeStage.AntiCheat.ObscuredTypes", "ObscuredInt", "op_Implicit", 1, "ObscuredInt");

    if (fn_il2cpp_resolve_icall) {
        g_api.Object_FindObjectsOfType = (void*(*)(void*, bool, void*))fn_il2cpp_resolve_icall(
            OBFUSCATE("UnityEngine.Object::FindObjectsOfType(System.Type,System.Boolean)"));
        if (!g_api.Object_FindObjectsOfType) {
            g_api.Object_FindObjectsOfType = (void*(*)(void*, bool, void*))fn_il2cpp_resolve_icall(
                OBFUSCATE("UnityEngine.Object::FindObjectsOfType"));
        }
        g_api.Mesh_set_subMeshCount = (void(*)(void*, int))fn_il2cpp_resolve_icall(
            OBFUSCATE("UnityEngine.Mesh::set_subMeshCount(System.Int32)"));
        if (!g_api.Mesh_set_subMeshCount) {
            g_api.Mesh_set_subMeshCount = (void(*)(void*, int))fn_il2cpp_resolve_icall(
                OBFUSCATE("UnityEngine.Mesh::set_subMeshCount"));
        }
    }

    g_api.resolved = (g_api.GameObject_ctor_name && g_api.GameObject_AddComponent &&
                      g_api.Mesh_ctor && g_api.Mesh_set_vertices && g_api.Mesh_set_triangles &&
                      g_api.Texture2D_ctor && g_api.ImageConversion_LoadImage &&
                      g_api.Material_ctor_shader && g_api.Shader_Find);
    return g_api.resolved;
}

inline bool findEntryInApk(const char* apkPath, const char* entryName, uint64_t& outOffset, uint32_t& outSize) {
    FILE* fp = fopen(apkPath, "rb");
    if (!fp) return false;
    fseeko(fp, 0, SEEK_END);
    uint64_t fileLen = (uint64_t)ftello(fp);
    if (fileLen < 22) { fclose(fp); return false; }

    size_t tailSz = (fileLen > 65557ULL) ? 65557 : (size_t)fileLen;
    std::vector<uint8_t> tail(tailSz);
    fseeko(fp, (off_t)(fileLen - tailSz), SEEK_SET);
    if (fread(tail.data(), 1, tailSz, fp) != tailSz) { fclose(fp); return false; }

    int eocdPos = -1;
    for (int i = (int)tailSz - 22; i >= 0; --i) {
        if (tail[i] == 0x50 && tail[i+1] == 0x4B && tail[i+2] == 0x05 && tail[i+3] == 0x06) {
            eocdPos = i;
            break;
        }
    }
    if (eocdPos < 0) { fclose(fp); return false; }

    uint32_t cdSize = 0, cdOff = 0;
    memcpy(&cdSize, &tail[eocdPos + 12], 4);
    memcpy(&cdOff,  &tail[eocdPos + 16], 4);
    if ((uint64_t)cdOff + cdSize > fileLen || cdSize > 32U * 1024U * 1024U) { fclose(fp); return false; }

    std::vector<uint8_t> cd(cdSize);
    fseeko(fp, (off_t)cdOff, SEEK_SET);
    if (fread(cd.data(), 1, cdSize, fp) != cdSize) { fclose(fp); return false; }

    size_t targetLen = strlen(entryName);
    size_t p = 0;
    bool found = false;
    while (p + 46 <= cdSize) {
        if (cd[p] != 0x50 || cd[p+1] != 0x4B || cd[p+2] != 0x01 || cd[p+3] != 0x02) break;
        uint16_t method = 0, nLen = 0, eLen = 0, cLen = 0;
        uint32_t compSz = 0, localOff = 0;
        memcpy(&method,   &cd[p + 10], 2);
        memcpy(&compSz,   &cd[p + 20], 4);
        memcpy(&nLen,     &cd[p + 28], 2);
        memcpy(&eLen,     &cd[p + 30], 2);
        memcpy(&cLen,     &cd[p + 32], 2);
        memcpy(&localOff, &cd[p + 42], 4);
        if (p + 46 + nLen <= cdSize && nLen == targetLen && memcmp(&cd[p + 46], entryName, nLen) == 0 && method == 0) {
            uint8_t lfh[30];
            fseeko(fp, (off_t)localOff, SEEK_SET);
            if (fread(lfh, 1, 30, fp) == 30 && lfh[0] == 0x50 && lfh[1] == 0x4B) {
                uint16_t ln = 0, le = 0;
                memcpy(&ln, &lfh[26], 2);
                memcpy(&le, &lfh[28], 2);
                outOffset = (uint64_t)localOff + 30 + ln + le;
                outSize = compSz;
                found = true;
            }
            break;
        }
        p += 46 + nLen + eLen + cLen;
    }
    fclose(fp);
    return found;
}

inline bool loadSpbPakFromApk(std::vector<uint8_t>& outBytes, SpbPakHeader* hdrOnly = nullptr, std::vector<uint8_t>* previewOnly = nullptr) {
    FILE* maps = fopen("/proc/self/maps", "r");
    if (!maps) return false;
    char line[512];
    std::string apkPath;
    while (fgets(line, sizeof(line), maps)) {
        const char* p = strchr(line, '/');
        if (!p) continue;
        std::string s(p);
        while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back();
        if (s.find(".apk") != std::string::npos && (s.find("base.apk") != std::string::npos || s.find("twoheadedshark") != std::string::npos)) {
            uint64_t off = 0; uint32_t sz = 0;
            if (findEntryInApk(s.c_str(), "assets/spb_tco.epak", off, sz)) {
                apkPath = s;
                FILE* fp = fopen(apkPath.c_str(), "rb");
                if (!fp) break;
                if (previewOnly) {
                    if (sz >= sizeof(SpbPakHeader)) {
                        SpbPakHeader hdr{};
                        fseeko(fp, (off_t)off, SEEK_SET);
                        if (fread(&hdr, 1, sizeof(hdr), fp) == sizeof(hdr) && memcmp(hdr.magic, "SPBP", 4) == 0 && hdr.texCount == 16) {
                            if (hdrOnly) *hdrOnly = hdr;
                            uint64_t prevOff = off + sizeof(SpbPakHeader) + hdr.geomZlibSize;
                            for (int i = 0; i < 15; ++i) prevOff += hdr.texSize[i];
                            uint32_t psz = hdr.texSize[15];
                            if (psz > 0 && psz < 2 * 1024 * 1024) {
                                previewOnly->resize(psz);
                                fseeko(fp, (off_t)prevOff, SEEK_SET);
                                bool ok = (fread(previewOnly->data(), 1, psz, fp) == psz);
                                fclose(fp);
                                fclose(maps);
                                return ok;
                            }
                        }
                    }
                    fclose(fp);
                } else {
                    outBytes.resize(sz);
                    fseeko(fp, (off_t)off, SEEK_SET);
                    bool ok = (fread(outBytes.data(), 1, sz, fp) == sz);
                    fclose(fp);
                    fclose(maps);
                    return ok;
                }
            }
        }
    }
    fclose(maps);
    return false;
}

struct SpbInstance {
    uint16_t   meshIdx;
    Vector3    pos;
    Quaternion rot;
    Vector3    scale;
    std::vector<uint8_t> matIds;
};

struct SpbAssets {
    bool loaded = false;
    std::vector<uint32_t>      meshGcs;
    std::vector<SpbInstance>   instances;
    std::vector<uint32_t>      colMeshGcs;
    uint32_t                   texGcs[16] = { 0 };
    uint32_t                   matGcs[14] = { 0 };
};

inline SpbAssets g_assets;
inline uint32_t  g_previewTexGc = 0;

struct SavedLightState {
    uint32_t   gc = 0;
    UnityColor color = { 1.0f, 1.0f, 1.0f, 1.0f };
    float      intensity = 1.0f;
};

struct SpbState {
    bool      active = false;
    bool      isNativeJunk = false;
    bool      junkAutoChecked = false;
    bool      autoEnabledForJunk = false;
    bool      appliedCols = true;
    bool      lightingApplied = false;
    float     origFogDensity = 0.004f;
    uint32_t  rootGoGc = 0;
    uint32_t  rootTfGc = 0;
    Vector3   basePos = { 0.f, 0.f, 0.f };
    Vector3   lastApplyPos = { 0.f, 0.f, 0.f };
    float     lastApplyRotY = 0.0f;
    uint64_t  lastScanMs = 0;

    std::vector<uint32_t> colGoGcs;
    std::vector<SavedLightState> savedLights;
    std::unordered_map<void*, uint32_t> hiddenRends;
    std::unordered_map<void*, uint32_t> hiddenCols;
};

inline SpbState g_state;

inline uint64_t nowMs() {
    return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

inline void freeGcVec(std::vector<uint32_t>& v) {
    for (uint32_t& gc : v) freeGcHandle(&gc);
    v.clear();
}

inline void freeAssets() {
    freeGcVec(g_assets.meshGcs);
    g_assets.instances.clear();
    freeGcVec(g_assets.colMeshGcs);
    for (int i = 0; i < 16; ++i) freeGcHandle(&g_assets.texGcs[i]);
    for (int i = 0; i < 14; ++i) freeGcHandle(&g_assets.matGcs[i]);
    g_assets.loaded = false;
}

inline bool areAssetsReady() {
    if (!g_assets.loaded || g_assets.meshGcs.empty() || g_assets.instances.empty()) return false;
    for (int i = 0; i < 16; ++i) {
        if (!isNativeValidUnityObject(readGcHandle(g_assets.texGcs[i]))) return false;
    }
    for (int i = 0; i < 14; ++i) {
        if (!isNativeValidUnityObject(readGcHandle(g_assets.matGcs[i]))) return false;
    }
    return isNativeValidUnityObject(readGcHandle(g_assets.meshGcs[0]));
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

inline void* getOrBuildPreviewTex() {
    void* existing = readGcHandle(g_previewTexGc);
    if (isNativeValidUnityObject(existing)) return existing;
    if (!resolveApi()) return nullptr;
    std::vector<uint8_t> dummy, prevBytes;
    if (!loadSpbPakFromApk(dummy, nullptr, &prevBytes) || prevBytes.empty()) return nullptr;
    void* tex = buildTexture(prevBytes.data(), prevBytes.size());
    if (tex) {
        if (g_api.Texture_set_wrapMode) g_api.Texture_set_wrapMode(tex, 1  , nullptr);
        g_previewTexGc = makeGcHandle(tex);
    }
    return tex;
}

inline void* buildMaterial(int matId, void* tex, void* bumpTex) {
    void* matKlass = findClassByName("UnityEngine", "Material");
    if (!matKlass || !fn_il2cpp_object_new || !fn_il2cpp_string_new) return nullptr;

    bool isCutout = (matId == 7 || matId == 8 || matId == 12 || matId == 13);
    void* shader = nullptr;
    bool isCutoutUnlit = false;
    bool isRiver = false;

    if (matId == 11) {
        shader = g_api.Shader_Find(fn_il2cpp_string_new(OBFUSCATE("THS/VFX/SPB_River")), nullptr);
        if (shader) isRiver = true;
    } else if (isCutout && matId != 12 && matId != 13) {
        shader = g_api.Shader_Find(fn_il2cpp_string_new(OBFUSCATE("Unlit/Transparent Cutout 2Sided")), nullptr);
        if (shader) isCutoutUnlit = true;
    }
    if (!shader) shader = g_api.Shader_Find(fn_il2cpp_string_new(OBFUSCATE("Standard")), nullptr);
    if (!shader) return nullptr;

    void* mat = fn_il2cpp_object_new(matKlass);
    if (!mat) return nullptr;
    g_api.Material_ctor_shader(mat, shader, nullptr);
    if (tex && g_api.Material_set_mainTexture && !isRiver) {
        g_api.Material_set_mainTexture(mat, tex, nullptr);
    }

    if (isRiver) {
        if (bumpTex && g_api.Material_SetTexture) {
            g_api.Material_SetTexture(mat, fn_il2cpp_string_new("_BumpMap"), bumpTex, nullptr);
        }
        if (g_api.Material_SetColor) {
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), UnityColor{ 0.39f, 0.48f, 0.49f, 1.0f }, nullptr);
        }
    } else if (matId == 11) {

        if (bumpTex && g_api.Material_SetTexture) {
            g_api.Material_SetTexture(mat, fn_il2cpp_string_new("_BumpMap"), bumpTex, nullptr);
            if (g_api.Material_EnableKeyword) g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_NORMALMAP"), nullptr);
        }
        if (g_api.Material_SetFloat) {
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.90f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.35f, nullptr);
        }
        if (g_api.Material_SetColor) {
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), UnityColor{ 0.28f, 0.38f, 0.42f, 1.0f }, nullptr);
        }
    } else if (isCutout) {
        if (g_api.Material_SetFloat) {
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Cutoff"), 0.30f, nullptr);
            if (!isCutoutUnlit) {
                g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Mode"), 1.0f, nullptr);
                g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.0f, nullptr);
                g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.0f, nullptr);
            }
        }
        if (!isCutoutUnlit && g_api.Material_EnableKeyword) {
            g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_ALPHATEST_ON"), nullptr);
        }
        if ((matId == 12 || matId == 13) && g_api.Material_EnableKeyword && g_api.Material_SetColor) {
            g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_EMISSION"), nullptr);
            UnityColor em = (matId == 13) ? UnityColor{ 0.77f, 0.52f, 0.40f, 1.0f } : UnityColor{ 0.60f, 0.65f, 0.70f, 1.0f };
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_EmissionColor"), em, nullptr);
        }
        if (g_api.Material_set_renderQueue) g_api.Material_set_renderQueue(mat, 2450, nullptr);
        if (g_api.Material_SetColor) {
            UnityColor col = (matId == 7) ? UnityColor{ 0.79f, 0.79f, 0.79f, 1.0f } : UnityColor{ 1.0f, 1.0f, 1.0f, 1.0f };
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), col, nullptr);
        }
    } else {
        if (bumpTex && g_api.Material_SetTexture) {
            g_api.Material_SetTexture(mat, fn_il2cpp_string_new("_BumpMap"), bumpTex, nullptr);
            if (g_api.Material_EnableKeyword) g_api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_NORMALMAP"), nullptr);
        }
        if (g_api.Material_set_mainTextureScale) {
            if (matId == 3 || matId == 4 || matId == 5) {
                g_api.Material_set_mainTextureScale(mat, { 800.0f, 800.0f }, nullptr);
            } else if (matId == 6) {
                g_api.Material_set_mainTextureScale(mat, { 300.0f, 300.0f }, nullptr);
            }
        }
        if (g_api.Material_SetFloat) {
            float gloss = 0.16f;
            float met = 0.0f;
            if (matId == 3) { gloss = 0.34f; }
            else if (matId == 4 || matId == 5) { gloss = 0.24f; }
            else if (matId == 10) { gloss = 0.65f; met = 0.20f; }
            else if (matId == 6) { gloss = 0.06f; }
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_BumpScale"), 0.85f, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), gloss, nullptr);
            g_api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), met, nullptr);
        }
        if (g_api.Material_SetColor) {
            UnityColor c = { 1.0f, 1.0f, 1.0f, 1.0f };
            if (matId == 2) c = { 0.90f, 0.90f, 0.90f, 1.0f };
            else if (matId == 3) c = { 0.92f, 0.92f, 0.92f, 1.0f };
            else if (matId == 4) c = { 0.88f, 0.88f, 0.88f, 1.0f };
            else if (matId == 5) c = { 0.97f, 0.97f, 0.97f, 1.0f };
            else if (matId == 6) c = { 0.57f, 0.61f, 0.58f, 1.0f };
            g_api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), c, nullptr);
        }
    }
    return mat;
}

inline bool ensureAssetsLoaded() {
    if (areAssetsReady()) return true;
    if (!resolveApi()) return false;

    std::vector<uint8_t> pakBytes;
    if (!loadSpbPakFromApk(pakBytes)) {
        g_tco_spb_status = "ERR: pak not found";
        return false;
    }
    if (pakBytes.size() < sizeof(SpbPakHeader)) { g_tco_spb_status = "ERR: pak size"; return false; }

    SpbPakHeader hdr{};
    memcpy(&hdr, pakBytes.data(), sizeof(SpbPakHeader));
    if (memcmp(hdr.magic, "SPBP", 4) != 0 || hdr.version != 1 || hdr.texCount != 16) {
        g_tco_spb_status = "ERR: pak magic";
        return false;
    }

    uint64_t expectedSize = sizeof(SpbPakHeader) + (uint64_t)hdr.geomZlibSize;
    for (int i = 0; i < 16; ++i) expectedSize += hdr.texSize[i];
    if (expectedSize != pakBytes.size()) { g_tco_spb_status = "ERR: pak len"; return false; }

    const uint8_t* payload = pakBytes.data() + sizeof(SpbPakHeader);
    uint32_t actualCrc = (uint32_t)crc32(0L, payload, (uInt)(pakBytes.size() - sizeof(SpbPakHeader)));
    if (actualCrc != hdr.crc32) { g_tco_spb_status = "ERR: pak crc"; return false; }

    freeAssets();

    std::vector<uint8_t> raw(hdr.geomRawSize);
    uLongf destLen = static_cast<uLongf>(hdr.geomRawSize);
    if (uncompress(raw.data(), &destLen, payload, static_cast<uLong>(hdr.geomZlibSize)) != Z_OK) {
        g_tco_spb_status = "ERR: zlib";
        return false;
    }

    void* meshKlass  = findClassByName("UnityEngine", "Mesh");
    void* vec3Klass  = findClassByName("UnityEngine", "Vector3");
    void* vec4Klass  = findClassByName("UnityEngine", "Vector4");
    void* vec2Klass  = findClassByName("UnityEngine", "Vector2");
    void* int32Klass = findClassByName("System", "Int32");
    if (!meshKlass || !vec3Klass || !vec2Klass || !int32Klass || !fn_il2cpp_object_new || !fn_il2cpp_array_new) {
        g_tco_spb_status = "ERR: il2cpp classes";
        return false;
    }

    const uint8_t* cur = raw.data();
    const uint8_t* end = raw.data() + destLen;
    if (cur + 8 > end) return false;
    uint16_t meshCount = 0, colCount = 0;
    uint32_t instCount = 0;
    memcpy(&meshCount, cur, 2);
    memcpy(&instCount, cur + 2, 4);
    memcpy(&colCount,  cur + 6, 2);
    cur += 8;
    if (meshCount == 0 || instCount == 0 || colCount > 128) return false;

    g_assets.meshGcs.reserve(meshCount);
    for (uint16_t mi = 0; mi < meshCount; ++mi) {
        if (cur + 6 > end) { freeAssets(); return false; }
        uint32_t vCount = 0;
        uint16_t subCount = 0;
        memcpy(&vCount, cur, 4);
        memcpy(&subCount, cur + 4, 2);
        cur += 6;

        size_t vbytes = (size_t)vCount * 12 + (size_t)vCount * 3 + (size_t)vCount * 4 + (size_t)vCount * 8;
        if (cur + vbytes > end) { freeAssets(); return false; }

        void* mesh = fn_il2cpp_object_new(meshKlass);
        if (!mesh) { freeAssets(); return false; }
        g_api.Mesh_ctor(mesh, nullptr);

        void* vArr   = fn_il2cpp_array_new(vec3Klass, (int)vCount);
        void* nArr   = fn_il2cpp_array_new(vec3Klass, (int)vCount);
        void* tanArr = (vec4Klass && g_api.Mesh_set_tangents) ? fn_il2cpp_array_new(vec4Klass, (int)vCount) : nullptr;
        void* uvArr  = fn_il2cpp_array_new(vec2Klass, (int)vCount);
        if (!vArr || !nArr || !uvArr) { freeAssets(); return false; }

        float* vp  = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(vArr) + 0x20);
        float* np  = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(nArr) + 0x20);
        float* uvp = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(uvArr) + 0x20);

        memcpy(vp, cur, (size_t)vCount * 12); cur += (size_t)vCount * 12;

        const int8_t* nSrc = reinterpret_cast<const int8_t*>(cur); cur += (size_t)vCount * 3;
        for (uint32_t i = 0; i < vCount; ++i) {
            float nx = (float)nSrc[i * 3 + 0] * (1.0f / 127.0f);
            float ny = (float)nSrc[i * 3 + 1] * (1.0f / 127.0f);
            float nz = (float)nSrc[i * 3 + 2] * (1.0f / 127.0f);
            float l = sqrtf(nx * nx + ny * ny + nz * nz);
            if (l > 1e-4f) { float inv = 1.0f / l; nx *= inv; ny *= inv; nz *= inv; }
            else { nx = 0.0f; ny = 1.0f; nz = 0.0f; }
            np[i * 3 + 0] = nx; np[i * 3 + 1] = ny; np[i * 3 + 2] = nz;
        }

        const int8_t* tanSrc = reinterpret_cast<const int8_t*>(cur); cur += (size_t)vCount * 4;
        if (tanArr) {
            float* tanP = reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(tanArr) + 0x20);
            for (uint32_t i = 0; i < vCount; ++i) {
                tanP[i * 4 + 0] = (float)tanSrc[i * 4 + 0] * (1.0f / 127.0f);
                tanP[i * 4 + 1] = (float)tanSrc[i * 4 + 1] * (1.0f / 127.0f);
                tanP[i * 4 + 2] = (float)tanSrc[i * 4 + 2] * (1.0f / 127.0f);
                tanP[i * 4 + 3] = (tanSrc[i * 4 + 3] < 0) ? -1.0f : 1.0f;
            }
        }

        memcpy(uvp, cur, (size_t)vCount * 8); cur += (size_t)vCount * 8;

        g_api.Mesh_set_vertices(mesh, vArr, nullptr);
        g_api.Mesh_set_normals(mesh, nArr, nullptr);
        if (tanArr && g_api.Mesh_set_tangents) g_api.Mesh_set_tangents(mesh, tanArr, nullptr);
        g_api.Mesh_set_uv(mesh, uvArr, nullptr);
        if (subCount > 1 && g_api.Mesh_set_subMeshCount) {
            g_api.Mesh_set_subMeshCount(mesh, (int)subCount);
        }

        for (uint16_t si = 0; si < subCount; ++si) {
            if (cur + 4 > end) { freeAssets(); return false; }
            uint32_t iCount = 0;
            memcpy(&iCount, cur, 4); cur += 4;
            if (cur + (size_t)iCount * 2 > end) { freeAssets(); return false; }
            const uint16_t* idxSrc = reinterpret_cast<const uint16_t*>(cur);
            cur += (size_t)iCount * 2;

            void* tArr = fn_il2cpp_array_new(int32Klass, (int)iCount);
            if (!tArr) { freeAssets(); return false; }
            int32_t* tp = reinterpret_cast<int32_t*>(reinterpret_cast<uintptr_t>(tArr) + 0x20);
            for (uint32_t i = 0; i < iCount; ++i) tp[i] = (int32_t)idxSrc[i];

            if (subCount == 1) {
                g_api.Mesh_set_triangles(mesh, tArr, nullptr);
            } else if (g_api.Mesh_SetTrianglesImpl) {
                g_api.Mesh_SetTrianglesImpl(mesh, (int)si, 1  , tArr, (int)iCount, 0, (int)iCount, (si + 1 == subCount), 0, nullptr);
            } else if (si == 0) {
                g_api.Mesh_set_triangles(mesh, tArr, nullptr);
            }
        }
        g_api.Mesh_RecalculateBounds(mesh, nullptr);

        uint32_t mGc = makeGcHandle(mesh);
        if (!mGc) { freeAssets(); return false; }
        g_assets.meshGcs.push_back(mGc);
    }

    g_assets.instances.reserve(instCount);
    for (uint32_t ii = 0; ii < instCount; ++ii) {
        if (cur + 43 > end) { freeAssets(); return false; }
        SpbInstance inst{};
        memcpy(&inst.meshIdx, cur, 2);
        memcpy(&inst.pos,     cur + 2, 12);
        memcpy(&inst.rot,     cur + 14, 16);
        memcpy(&inst.scale,   cur + 30, 12);
        uint8_t mc = cur[42];
        cur += 43;
        if (cur + mc > end) { freeAssets(); return false; }
        inst.matIds.assign(cur, cur + mc);
        cur += mc;
        g_assets.instances.push_back(std::move(inst));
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
        memcpy(vp, cur, (size_t)vCount * 12); cur += (size_t)vCount * 12;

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
    for (int i = 0; i < 16; ++i) {
        void* tx = buildTexture(texPtr, hdr.texSize[i]);
        texPtr += hdr.texSize[i];
        if (!tx) { g_tco_spb_status = "ERR: tex " + std::to_string(i); freeAssets(); return false; }
        g_assets.texGcs[i] = makeGcHandle(tx);
    }
    if (!isNativeValidUnityObject(readGcHandle(g_previewTexGc))) {
        void* ptx = readGcHandle(g_assets.texGcs[15]);
        if (ptx) g_previewTexGc = makeGcHandle(ptx);
    }

    for (int i = 0; i < 14; ++i) {
        void* tx = readGcHandle(g_assets.texGcs[i]);
        void* bump = nullptr;
        if (i == 3) bump = readGcHandle(g_assets.texGcs[14]);
        else if (i == 11) bump = readGcHandle(g_assets.texGcs[11]);
        void* mat = buildMaterial(i, tx, bump);
        if (!mat) { g_tco_spb_status = "ERR: mat " + std::to_string(i); freeAssets(); return false; }
        g_assets.matGcs[i] = makeGcHandle(mat);
    }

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

inline bool isJunkScene() {
    if (!g_api.GameObject_Find) return false;
    void* cGo = g_api.GameObject_Find(fn_il2cpp_string_new("Collision"), nullptr);
    void* oGo = g_api.GameObject_Find(fn_il2cpp_string_new("Objects"), nullptr);
    void* lGo = g_api.GameObject_Find(fn_il2cpp_string_new("LevelManager"), nullptr);
    return isNativeValidUnityObject(cGo) && isNativeValidUnityObject(oGo) && isNativeValidUnityObject(lGo);
}

inline void hideOldWorld(bool hideColliders) {
    if (!g_api.Object_FindObjectsOfType || !g_api.Component_get_transform || !g_api.Transform_IsChildOf) return;
    void* rootTf = readGcHandle(g_state.rootTfGc);
    auto findTf = [&](const char* nm) -> void* {
        if (!g_api.GameObject_Find || !g_api.GameObject_get_transform) return nullptr;
        void* go = g_api.GameObject_Find(fn_il2cpp_string_new(nm), nullptr);
        return isNativeValidUnityObject(go) ? g_api.GameObject_get_transform(go, nullptr) : nullptr;
    };

    bool inJunk = isJunkScene();
    void* junkTfs[5] = { nullptr, nullptr, nullptr, nullptr, nullptr };
    if (inJunk) {
        junkTfs[0] = findTf("Objects");
        junkTfs[1] = findTf("Collision");
        junkTfs[2] = findTf("Plane");
        junkTfs[3] = findTf("p3");
        junkTfs[4] = findTf("p10");
    }

    std::vector<void*> carTfs;
    if (!inJunk) {
        collectCarRoots(carTfs);
    }

    auto shouldTouch = [&](void* comp, bool checkTrigger) -> bool {
        if (!isNativeValidUnityObject(comp)) return false;
        void* tf = g_api.Component_get_transform(comp, nullptr);
        if (!isNativeValidUnityObject(tf)) return false;
        if (isNativeValidUnityObject(rootTf) && g_api.Transform_IsChildOf(tf, rootTf, nullptr)) return false;
        if (checkTrigger && g_api.Collider_get_isTrigger && g_api.Collider_get_isTrigger(comp, nullptr)) return false;

        if (inJunk) {
            bool underJunk = false;
            for (void* jt : junkTfs) {
                if (isNativeValidUnityObject(jt) && g_api.Transform_IsChildOf(tf, jt, nullptr)) {
                    underJunk = true;
                    break;
                }
            }
            if (!underJunk) return false;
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
            len > 0 && len < 16000) {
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
                len > 0 && len < 16000) {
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

inline void restoreSpbLighting(bool applyRenderSettings) {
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
        if (g_api.RenderSettings_set_ambientLight_Injected && g_state.isNativeJunk) {
            UnityColor defAmb = { 0.70f, 0.72f, 0.75f, 1.0f };
            g_api.RenderSettings_set_ambientLight_Injected(&defAmb, nullptr);
        }
    }
    g_state.lightingApplied = false;
}

inline void applySpbLighting() {
    if (g_state.lightingApplied) return;
    if (g_api.RenderSettings_get_fogDensity && g_api.RenderSettings_set_fogDensity) {
        g_state.origFogDensity = g_api.RenderSettings_get_fogDensity(nullptr);
        g_api.RenderSettings_set_fogDensity(0.0065f, nullptr);
    }
    if (g_api.RenderSettings_set_ambientLight_Injected) {

        UnityColor spbAmb = { 0.56f, 0.52f, 0.52f, 1.0f };
        g_api.RenderSettings_set_ambientLight_Injected(&spbAmb, nullptr);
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

                UnityColor spbSun = { 0.98f, 0.80f, 0.72f, 1.0f };
                if (g_api.Light_set_color_Injected) g_api.Light_set_color_Injected(lt, &spbSun, nullptr);
                if (g_api.Light_set_intensity) {
                    float newI = st.intensity * 1.15f;
                    if (newI < 0.80f) newI = 0.80f;
                    if (newI > 1.05f) newI = 1.05f;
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
    restoreSpbLighting(true);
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
    restoreSpbLighting(false);
    for (auto& kv : g_state.hiddenRends) { uint32_t tmp = kv.second; freeGcHandle(&tmp); }
    g_state.hiddenRends.clear();
    for (auto& kv : g_state.hiddenCols) { uint32_t tmp = kv.second; freeGcHandle(&tmp); }
    g_state.hiddenCols.clear();
    freeGcVec(g_state.colGoGcs);
    freeGcHandle(&g_state.rootGoGc);
    freeGcHandle(&g_state.rootTfGc);
    g_state.active = false;
    g_state.junkAutoChecked = false;
    if (g_state.autoEnabledForJunk) {
        g_state.autoEnabledForJunk = false;
        opt_tco_spb = false;
    }
}

inline bool spawnWorld() {
    if (!ensureAssetsLoaded()) return false;

    void* mfType = findTypeObject("UnityEngine", "MeshFilter");
    void* mrType = findTypeObject("UnityEngine", "MeshRenderer");
    void* mcType = findTypeObject("UnityEngine", "MeshCollider");
    void* matKlass = findClassByName("UnityEngine", "Material");
    if (!mfType || !mrType || !mcType || !matKlass || !g_api.MeshFilter_set_sharedMesh ||
        !g_api.Renderer_set_sharedMaterial || !g_api.MeshCollider_set_sharedMesh) {
        return false;
    }

    void* rootGo = createEmptyGo("TCO_SPB_Root", nullptr);
    if (!rootGo) return false;
    void* rootTf = g_api.GameObject_get_transform(rootGo, nullptr);
    if (!rootTf) { g_api.Object_Destroy(rootGo, nullptr); return false; }

    g_state.rootGoGc = makeGcHandle(rootGo);
    g_state.rootTfGc = makeGcHandle(rootTf);

    g_state.isNativeJunk = isJunkScene();
    g_state.basePos = { carpos.x, carpos.y - 0.35f, carpos.z };

    Vector3 targetPos = {
        g_state.basePos.x + opt_tco_spb_offset_x,
        g_state.basePos.y + opt_tco_spb_offset_y,
        g_state.basePos.z + opt_tco_spb_offset_z
    };
    g_api.Transform_set_position(rootTf, targetPos, nullptr);
    g_api.Transform_set_localEulerAngles(rootTf, { 0.0f, opt_tco_spb_rot_y, 0.0f }, nullptr);
    g_state.lastApplyPos = targetPos;
    g_state.lastApplyRotY = opt_tco_spb_rot_y;

    for (size_t i = 0; i < g_assets.instances.size(); ++i) {
        const auto& inst = g_assets.instances[i];
        if (inst.meshIdx >= g_assets.meshGcs.size() || inst.matIds.empty()) continue;
        void* mesh = readGcHandle(g_assets.meshGcs[inst.meshIdx]);
        if (!mesh) continue;

        char nm[32];
        snprintf(nm, sizeof(nm), "TCO_SPB_V_%zu", i);
        void* go = createEmptyGo(nm, rootTf);
        if (!go) continue;
        void* tf = g_api.GameObject_get_transform(go, nullptr);
        if (tf) {
            if (g_api.Transform_set_localPosition) g_api.Transform_set_localPosition(tf, inst.pos, nullptr);
            if (g_api.Transform_set_localRotation_Injected) {
                Quaternion q = inst.rot;
                g_api.Transform_set_localRotation_Injected(tf, &q, nullptr);
            }
            if (g_api.Transform_set_localScale) g_api.Transform_set_localScale(tf, inst.scale, nullptr);
        }

        void* mf = g_api.GameObject_AddComponent(go, mfType, nullptr);
        void* mr = g_api.GameObject_AddComponent(go, mrType, nullptr);
        if (mf) g_api.MeshFilter_set_sharedMesh(mf, mesh, nullptr);
        if (mr) {
            if (inst.matIds.size() == 1 || !g_api.Renderer_set_sharedMaterials || !fn_il2cpp_array_new) {
                uint8_t mid = inst.matIds[0] < 14 ? inst.matIds[0] : 0;
                void* mat = readGcHandle(g_assets.matGcs[mid]);
                if (mat) g_api.Renderer_set_sharedMaterial(mr, mat, nullptr);
            } else {
                void* mArr = fn_il2cpp_array_new(matKlass, (int)inst.matIds.size());
                if (mArr) {
                    void** mp = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(mArr) + 0x20);
                    for (size_t k = 0; k < inst.matIds.size(); ++k) {
                        uint8_t mid = inst.matIds[k] < 14 ? inst.matIds[k] : 0;
                        mp[k] = readGcHandle(g_assets.matGcs[mid]);
                    }
                    g_api.Renderer_set_sharedMaterials(mr, mArr, nullptr);
                }
            }
        }
    }

    for (size_t i = 0; i < g_assets.colMeshGcs.size(); ++i) {
        void* mesh = readGcHandle(g_assets.colMeshGcs[i]);
        if (!mesh) continue;
        char nm[32];
        snprintf(nm, sizeof(nm), "TCO_SPB_C_%zu", i);
        void* go = createEmptyGo(nm, rootTf);
        if (!go) continue;
        void* tf = g_api.GameObject_get_transform(go, nullptr);
        if (tf) {
            g_api.Transform_set_localPosition(tf, { 0,0,0 }, nullptr);
            g_api.Transform_set_localEulerAngles(tf, { 0,0,0 }, nullptr);
            g_api.Transform_set_localScale(tf, { 1,1,1 }, nullptr);
        }
        void* mc = g_api.GameObject_AddComponent(go, mcType, nullptr);
        if (mc) {
            g_api.MeshCollider_set_sharedMesh(mc, mesh, nullptr);
            if (g_api.Collider_set_enabled) {
                g_api.Collider_set_enabled(mc, opt_tco_spb_colliders, nullptr);
            }
            g_state.colGoGcs.push_back(makeGcHandle(mc));
        }
    }

    g_state.appliedCols = opt_tco_spb_colliders;
    g_state.active = true;
    g_state.lastScanMs = 0;
    hideOldWorld(opt_tco_spb_colliders);
    applySpbLighting();

    char sbuf[96];
    snprintf(sbuf, sizeof(sbuf), "ВКЛ (%s | %zu об., %zu кол)",
        g_state.isNativeJunk ? "Свалка->Питер" : "Кастом",
        g_assets.instances.size(), g_state.colGoGcs.size());
    g_tco_spb_status = sbuf;
    return true;
}

inline void tick(void* localRccInstance) {
    if (!g_state.junkAutoChecked && localRccInstance && isNativeValidUnityObject(localRccInstance) && resolveApi()) {
        if (isJunkScene()) {
            g_state.junkAutoChecked = true;
            if (opt_tco_spb_auto_junk) {
                opt_tco_spb = true;
                g_state.autoEnabledForJunk = true;
                opt_tco_winterlake = false;
                opt_tco_stadium = false;
            }
        }
    }

    if (!opt_tco_spb) {
        if (g_state.active) {
            restoreOldWorld(true);
        }
        g_tco_spb_status = "Выкл";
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
        opt_tco_stadium = false;
        if (!spawnWorld()) return;
    }

    void* rootTf = readGcHandle(g_state.rootTfGc);
    if (isNativeValidUnityObject(rootTf)) {
        Vector3 wantPos = {
            g_state.basePos.x + opt_tco_spb_offset_x,
            g_state.basePos.y + opt_tco_spb_offset_y,
            g_state.basePos.z + opt_tco_spb_offset_z
        };
        if (fabsf(wantPos.x - g_state.lastApplyPos.x) > 0.01f ||
            fabsf(wantPos.y - g_state.lastApplyPos.y) > 0.01f ||
            fabsf(wantPos.z - g_state.lastApplyPos.z) > 0.01f) {
            g_api.Transform_set_position(rootTf, wantPos, nullptr);
            g_state.lastApplyPos = wantPos;
        }
        if (fabsf(opt_tco_spb_rot_y - g_state.lastApplyRotY) > 0.05f) {
            g_api.Transform_set_localEulerAngles(rootTf, { 0.0f, opt_tco_spb_rot_y, 0.0f }, nullptr);
            g_state.lastApplyRotY = opt_tco_spb_rot_y;
        }
    }

    if (opt_tco_spb_colliders != g_state.appliedCols) {
        g_state.appliedCols = opt_tco_spb_colliders;
        for (uint32_t mcGc : g_state.colGoGcs) {
            void* mc = readGcHandle(mcGc);
            if (isNativeValidUnityObject(mc) && g_api.Collider_set_enabled) {
                g_api.Collider_set_enabled(mc, opt_tco_spb_colliders, nullptr);
            }
        }
        if (opt_tco_spb_colliders) {
            hideOldWorld(true);
        } else {
            restoreOldColliders();
        }
    }

    uint64_t now = nowMs();
    if (now - g_state.lastScanMs > 2500ULL) {
        g_state.lastScanMs = now;
        hideOldWorld(opt_tco_spb_colliders);
    }

    if (g_tco_spb_tp_center_req) {
        g_tco_spb_tp_center_req = false;
        if (localRccInstance && isNativeValidUnityObject(localRccInstance) && get_transform && g_api.Transform_set_position) {
            void* carTf = get_transform(localRccInstance);
            if (isNativeValidUnityObject(carTf)) {
                Vector3 tp = {
                    g_state.lastApplyPos.x,
                    g_state.lastApplyPos.y + 1.5f,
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

inline int readObscuredIntAt(void* base, size_t off) {
    if (!base || !g_api.ObscuredInt_op_Implicit) return 0;
    uint64_t lo = 0, hi = 0;
    memcpy(&lo, reinterpret_cast<const uint8_t*>(base) + off, 8);
    memcpy(&hi, reinterpret_cast<const uint8_t*>(base) + off + 8, 8);
    return g_api.ObscuredInt_op_Implicit(lo, hi);
}

inline void ensureSpbMapInjectedInMenu(void* menu) {
    if (!menu || !fn_il2cpp_object_new || !fn_il2cpp_array_new || !fn_il2cpp_string_new) return;
    void* modesArr = nullptr;
    if (KittyMemory::memRead(&modesArr, reinterpret_cast<const uint8_t*>(menu) + 0x20, sizeof(void*)) != KittyMemory::SUCCESS) return;
    if (!modesArr || !isValidPtr((uintptr_t)modesArr)) return;

    int modeLen = 0;
    if (KittyMemory::memRead(&modeLen, reinterpret_cast<const uint8_t*>(modesArr) + 0x18, sizeof(int)) != KittyMemory::SUCCESS) return;
    if (modeLen <= 0 || modeLen > 32) return;

    void* mapKlass = findClassByName("", "Menu/Map");
    if (!mapKlass) mapKlass = findClassByName("", "Map");
    if (!mapKlass) return;

    for (int i = 0; i < modeLen; ++i) {
        void* modeObj = nullptr;
        if (KittyMemory::memRead(&modeObj, reinterpret_cast<const uint8_t*>(modesArr) + 0x20 + i * sizeof(void*), sizeof(void*)) != KittyMemory::SUCCESS) continue;
        if (!modeObj || !isValidPtr((uintptr_t)modeObj)) continue;

        void* mapsArr = nullptr;
        if (KittyMemory::memRead(&mapsArr, reinterpret_cast<const uint8_t*>(modeObj) + 0x48, sizeof(void*)) != KittyMemory::SUCCESS) continue;
        if (!mapsArr || !isValidPtr((uintptr_t)mapsArr)) continue;

        int mapLen = 0;
        if (KittyMemory::memRead(&mapLen, reinterpret_cast<const uint8_t*>(mapsArr) + 0x18, sizeof(int)) != KittyMemory::SUCCESS) continue;
        if (mapLen < 2 || mapLen > 64) continue;

        bool already = false;
        void* elemKlass = nullptr;
        for (int j = 0; j < mapLen; ++j) {
            void* mp = nullptr;
            KittyMemory::memRead(&mp, reinterpret_cast<const uint8_t*>(mapsArr) + 0x20 + j * sizeof(void*), sizeof(void*));
            if (mp && isValidPtr((uintptr_t)mp)) {
                if (!elemKlass && fn_il2cpp_object_get_class) elemKlass = fn_il2cpp_object_get_class(mp);
                int mid = 0;
                KittyMemory::memRead(&mid, reinterpret_cast<const uint8_t*>(mp) + 0x10, sizeof(int));
                if (mid == 99) { already = true; break; }
            }
        }
        if (already) continue;

        void* useKlass = elemKlass ? elemKlass : mapKlass;
        void* spbMap = fn_il2cpp_object_new(useKlass);
        if (!spbMap) continue;
        int id99 = 99;
        memcpy(reinterpret_cast<uint8_t*>(spbMap) + 0x10, &id99, sizeof(int));
        void* lvlStr = fn_il2cpp_string_new("City");
        void* namStr = fn_il2cpp_string_new("Питер");
        memcpy(reinterpret_cast<uint8_t*>(spbMap) + 0x18, &lvlStr, sizeof(void*));
        memcpy(reinterpret_cast<uint8_t*>(spbMap) + 0x20, &namStr, sizeof(void*));

        void* newArr = fn_il2cpp_array_new(useKlass, mapLen + 1);
        if (!newArr) continue;
        for (int j = 0; j < mapLen; ++j) {
            void* mp = nullptr;
            KittyMemory::memRead(&mp, reinterpret_cast<const uint8_t*>(mapsArr) + 0x20 + j * sizeof(void*), sizeof(void*));
            memcpy(reinterpret_cast<uint8_t*>(newArr) + 0x20 + j * sizeof(void*), &mp, sizeof(void*));
        }
        memcpy(reinterpret_cast<uint8_t*>(newArr) + 0x20 + mapLen * sizeof(void*), &spbMap, sizeof(void*));
        memcpy(reinterpret_cast<uint8_t*>(modeObj) + 0x48, &newArr, sizeof(void*));
    }
}

inline int getSelectedRoomMapId(void* menu) {
    if (!menu || !resolveApi()) return -1;
    int mIdx = readObscuredIntAt(menu, 0x3E8);
    int pIdx = readObscuredIntAt(menu, 0x3D8);
    void* modesArr = nullptr;
    if (KittyMemory::memRead(&modesArr, reinterpret_cast<const uint8_t*>(menu) + 0x20, sizeof(void*)) != KittyMemory::SUCCESS || !modesArr) return -1;
    int modeLen = 0;
    KittyMemory::memRead(&modeLen, reinterpret_cast<const uint8_t*>(modesArr) + 0x18, sizeof(int));
    if (mIdx < 0 || mIdx >= modeLen) return -1;
    void* modeObj = nullptr;
    KittyMemory::memRead(&modeObj, reinterpret_cast<const uint8_t*>(modesArr) + 0x20 + mIdx * sizeof(void*), sizeof(void*));
    if (!modeObj) return -1;
    void* mapsArr = nullptr;
    KittyMemory::memRead(&mapsArr, reinterpret_cast<const uint8_t*>(modeObj) + 0x48, sizeof(void*));
    if (!mapsArr) return -1;
    int mapLen = 0;
    KittyMemory::memRead(&mapLen, reinterpret_cast<const uint8_t*>(mapsArr) + 0x18, sizeof(int));
    if (pIdx < 0 || pIdx >= mapLen) return -1;
    void* mp = nullptr;
    KittyMemory::memRead(&mp, reinterpret_cast<const uint8_t*>(mapsArr) + 0x20 + pIdx * sizeof(void*), sizeof(void*));
    if (!mp) return -1;
    int mid = -1;
    KittyMemory::memRead(&mid, reinterpret_cast<const uint8_t*>(mp) + 0x10, sizeof(int));
    return mid;
}

}

void resetTcoSpbOnRoomExit() {
    tco_spb::resetOnRoomExit();
}

#endif
