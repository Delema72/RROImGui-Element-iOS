#ifndef ELEMENT_GARAGE_TREES_HPP
#define ELEMENT_GARAGE_TREES_HPP

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <utility>
#include <vector>
#include <zlib.h>

namespace garage_trees {

using Vector2 = tco_spb::Vector2;

struct CachedGarageLight {
    uint32_t   lightGc = 0;
    UnityColor origCol{ 1.0f, 1.0f, 1.0f, 1.0f };
    float      origIntensity = 1.0f;
    Vector3    pos{ 0.0f, 0.0f, 0.0f };
};

struct SnowFlake {
    uint32_t tfGc = 0;
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float speed = 0.30f;
    float phase = 0.0f;
    float amp = 0.14f;
    float scale = 0.024f;
};

struct CachedGarageMat {
    uint32_t matGc     = 0;
    uint32_t origTexGc = 0;
    bool     isMain    = true;
};

struct WinterGarageState {

    uint32_t branchMeshGc = 0;
    uint32_t branchTexGc  = 0;
    uint32_t branchMatGc  = 0;
    uint32_t trunkMeshGc  = 0;
    uint32_t trunkMatGc   = 0;
    uint32_t starMeshGc   = 0;
    uint32_t starMatGc    = 0;
    uint32_t ornMeshGc[3] = { 0, 0, 0 };
    uint32_t ornMatGc[3]  = { 0, 0, 0 };

    bool     pakReady = false;
    uint32_t texAlbGc = 0;
    uint32_t texMgGc  = 0;
    uint32_t texNrmGc = 0;
    uint32_t texGarageMainGc  = 0;
    uint32_t texGaragePropsGc = 0;

    uint32_t matSnowFadeGc = 0;
    uint32_t matCutGc      = 0;
    uint32_t matMatGc      = 0;
    uint32_t matGlsGc      = 0;
    uint32_t matGoldGc     = 0;
    uint32_t matMulGc      = 0;

    std::vector<std::pair<uint8_t, uint32_t>> chunks;
    uint32_t rootGoGc = 0;

    bool matsCached  = false;
    bool matsApplied = false;
    std::vector<CachedGarageMat> mats;

    bool lightsCached  = false;
    bool lightsApplied = false;
    std::vector<CachedGarageLight> lights;

    uint32_t flakeMeshGc = 0;
    uint32_t flakeMatGc  = 0;
    uint32_t flakeRootGc = 0;
    std::vector<SnowFlake> flakes;
    uint64_t lastTickMs  = 0;
};

inline WinterGarageState g_state;

inline void* gcTarget(uint32_t h) {
    if (!h || !fn_il2cpp_gchandle_get_target) return nullptr;
    void* obj = fn_il2cpp_gchandle_get_target(h);
    return isNativeValidUnityObject(obj) ? obj : nullptr;
}

inline uint32_t gcPin(void* obj) {
    if (!obj || !fn_il2cpp_gchandle_new) return 0;
    return fn_il2cpp_gchandle_new(obj, true);
}

inline void destroyGoHandle(uint32_t& h) {
    void* go = gcTarget(h);
    if (go && tco_spb::g_api.Object_Destroy) {
        tco_spb::g_api.Object_Destroy(go, nullptr);
    }
    if (h) freeGcHandle(&h);
    h = 0;
}

inline uint64_t wgNowMs() {
    return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

inline void* buildMeshFromArrays(
    const std::vector<Vector3>& verts,
    const std::vector<Vector3>& norms,
    const std::vector<Vector2>& uvs,
    const std::vector<int32_t>& tris
) {
    auto& api = tco_spb::g_api;
    static void* s_meshKlass = nullptr;
    static void* s_v3Klass   = nullptr;
    static void* s_v2Klass   = nullptr;
    static void* s_i32Klass  = nullptr;
    if (!s_meshKlass) s_meshKlass = findClassByName("UnityEngine", "Mesh");
    if (!s_v3Klass)   s_v3Klass   = findClassByName("UnityEngine", "Vector3");
    if (!s_v2Klass)   s_v2Klass   = findClassByName("UnityEngine", "Vector2");
    if (!s_i32Klass)  s_i32Klass  = findClassByName("System", "Int32");
    if (!s_meshKlass || !s_v3Klass || !s_v2Klass || !s_i32Klass) return nullptr;

    void* mesh = fn_il2cpp_object_new(s_meshKlass);
    if (!mesh) return nullptr;
    api.Mesh_ctor(mesh, nullptr);

    int vc = (int)verts.size();
    int ic = (int)tris.size();

    void* vArr = fn_il2cpp_array_new(s_v3Klass, vc);
    void* nArr = fn_il2cpp_array_new(s_v3Klass, vc);
    void* uArr = fn_il2cpp_array_new(s_v2Klass, vc);
    void* iArr = fn_il2cpp_array_new(s_i32Klass, ic);
    if (!vArr || !nArr || !uArr || !iArr) return nullptr;

    memcpy(reinterpret_cast<uint8_t*>(vArr) + 0x20, verts.data(), (size_t)vc * sizeof(Vector3));
    memcpy(reinterpret_cast<uint8_t*>(nArr) + 0x20, norms.data(), (size_t)vc * sizeof(Vector3));
    memcpy(reinterpret_cast<uint8_t*>(uArr) + 0x20, uvs.data(),   (size_t)vc * sizeof(Vector2));
    memcpy(reinterpret_cast<uint8_t*>(iArr) + 0x20, tris.data(),  (size_t)ic * sizeof(int32_t));

    api.Mesh_set_vertices(mesh, vArr, nullptr);
    api.Mesh_set_normals(mesh, nArr, nullptr);
    api.Mesh_set_uv(mesh, uArr, nullptr);
    if (api.Mesh_set_subMeshCount) api.Mesh_set_subMeshCount(mesh, 1);
    api.Mesh_set_triangles(mesh, iArr, nullptr);
    if (api.Mesh_RecalculateBounds) api.Mesh_RecalculateBounds(mesh, nullptr);
    return mesh;
}

inline void* makeEmissiveMaterial(UnityColor col, UnityColor emis) {
    auto& api = tco_spb::g_api;
    static void* s_matKlass = nullptr;
    if (!s_matKlass) s_matKlass = findClassByName("UnityEngine", "Material");
    void* sh = api.Shader_Find ? api.Shader_Find(fn_il2cpp_string_new("Standard"), nullptr) : nullptr;
    if (!s_matKlass || !sh || !api.Material_ctor_shader) return nullptr;

    void* mat = fn_il2cpp_object_new(s_matKlass);
    if (!mat) return nullptr;
    api.Material_ctor_shader(mat, sh, nullptr);
    if (api.Material_SetColor) {
        api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), col, nullptr);
        if (emis.r > 0.001f || emis.g > 0.001f || emis.b > 0.001f) {
            if (api.Material_EnableKeyword) api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_EMISSION"), nullptr);
            api.Material_SetColor(mat, fn_il2cpp_string_new("_EmissionColor"), emis, nullptr);
        }
    }
    return mat;
}

inline void* loadTexturePng(const uint8_t* pngData, size_t len, bool linear, int wrapMode = 1  ) {
    if (!pngData || len == 0 || !fn_il2cpp_object_new || !fn_il2cpp_array_new) return nullptr;
    auto& api = tco_spb::g_api;
    void* texKlass  = findClassByName("UnityEngine", "Texture2D");
    void* byteKlass = findClassByName("System", "Byte");
    if (!texKlass || !byteKlass || !api.ImageConversion_LoadImage) return nullptr;

    static void (*s_texCtor5)(void*, int, int, int, bool, bool) = nullptr;
    if (!s_texCtor5 && il2cppLib) {
        s_texCtor5 = (void(*)(void*, int, int, int, bool, bool))il2cpp_res::resolveMethodSig("UnityEngine", "Texture2D", ".ctor", 5, "Int32,System.Int32,UnityEngine.TextureFormat,System.Boolean,System.Boolean");
    }

    void* tex = fn_il2cpp_object_new(texKlass);
    if (!tex) return nullptr;
    if (s_texCtor5) {
        s_texCtor5(tex, 4, 4, 4  , true, linear);
    } else if (api.Texture2D_ctor) {
        api.Texture2D_ctor(tex, 4, 4, 4, true, nullptr);
    } else {
        return nullptr;
    }

    void* bArr = fn_il2cpp_array_new(byteKlass, (int)len);
    if (!bArr) return nullptr;
    memcpy(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(bArr) + 0x20), pngData, len);
    api.ImageConversion_LoadImage(tex, bArr, nullptr);
    if (api.Texture_set_wrapMode)   api.Texture_set_wrapMode(tex, wrapMode, nullptr);
    if (api.Texture_set_filterMode) api.Texture_set_filterMode(tex, 2  , nullptr);
    return tex;
}

inline bool encodeRgbaPng(const uint8_t* rgba, int w, int h, std::vector<uint8_t>& outPng) {
    size_t rowBytes = 1 + (size_t)w * 4;
    std::vector<uint8_t> raw(rowBytes * (size_t)h);
    for (int y = 0; y < h; ++y) {
        raw[(size_t)y * rowBytes] = 0;
        memcpy(&raw[(size_t)y * rowBytes + 1], rgba + (size_t)y * (size_t)w * 4, (size_t)w * 4);
    }
    uLongf zCap = compressBound((uLong)raw.size());
    std::vector<uint8_t> zBuf(zCap);
    if (compress(zBuf.data(), &zCap, raw.data(), (uLong)raw.size()) != Z_OK) return false;
    zBuf.resize(zCap);

    outPng.clear();
    const uint8_t sig[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };
    outPng.insert(outPng.end(), sig, sig + 8);
    auto pushBe32 = [&](uint32_t v) {
        outPng.push_back((uint8_t)(v >> 24));
        outPng.push_back((uint8_t)(v >> 16));
        outPng.push_back((uint8_t)(v >> 8));
        outPng.push_back((uint8_t)v);
    };
    auto pushChunk = [&](const char tag[4], const uint8_t* data, uint32_t len) {
        pushBe32(len);
        size_t start = outPng.size();
        outPng.insert(outPng.end(), tag, tag + 4);
        if (len > 0 && data) outPng.insert(outPng.end(), data, data + len);
        uint32_t c = (uint32_t)crc32(0L, &outPng[start], 4 + len);
        pushBe32(c);
    };
    uint8_t ihdr[13] = {
        (uint8_t)(w >> 24), (uint8_t)(w >> 16), (uint8_t)(w >> 8), (uint8_t)w,
        (uint8_t)(h >> 24), (uint8_t)(h >> 16), (uint8_t)(h >> 8), (uint8_t)h,
        8, 6, 0, 0, 0
    };
    pushChunk("IHDR", ihdr, 13);
    pushChunk("IDAT", zBuf.data(), (uint32_t)zBuf.size());
    pushChunk("IEND", nullptr, 0);
    return true;
}

inline void appendUnitCylinder(
    std::vector<Vector3>& verts, std::vector<Vector3>& norms,
    std::vector<Vector2>& uvs, std::vector<int32_t>& tris,
    float y0, float y1, float r0, float r1, int segs
) {
    int base = (int)verts.size();
    float dy = y1 - y0, dr = r0 - r1;
    for (int k = 0; k <= 1; ++k) {
        float y = k ? y1 : y0;
        float r = k ? r1 : r0;
        for (int i = 0; i <= segs; ++i) {
            float u = (float)i / (float)segs;
            float a = u * 6.2831853f;
            float cx = cosf(a), sz = sinf(a);
            Vector3 n = { cx * dy, dr, sz * dy };
            float l = sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
            if (l > 1e-5f) { n.x /= l; n.y /= l; n.z /= l; }
            verts.push_back({ cx * r, y, sz * r });
            norms.push_back(n);
            uvs.push_back({ u, (float)k });
        }
    }
    int st = segs + 1;
    for (int i = 0; i < segs; ++i) {
        int a = base + i, b = a + 1, c = base + st + i, d = c + 1;
        tris.push_back(a); tris.push_back(c); tris.push_back(d);
        tris.push_back(a); tris.push_back(d); tris.push_back(b);
    }
}

inline void appendSphereAt(
    std::vector<Vector3>& verts, std::vector<Vector3>& norms,
    std::vector<Vector2>& uvs, std::vector<int32_t>& tris,
    Vector3 center, float rad
) {
    const int rings = 5, segs = 8;
    int base = (int)verts.size();
    for (int r = 0; r <= rings; ++r) {
        float phi = 3.1415926f * (float)r / (float)rings;
        float sp = sinf(phi), cp = cosf(phi);
        for (int s = 0; s <= segs; ++s) {
            float th = 6.2831853f * (float)s / (float)segs;
            Vector3 n = { sp * cosf(th), cp, sp * sinf(th) };
            verts.push_back({ center.x + n.x * rad, center.y + n.y * rad, center.z + n.z * rad });
            norms.push_back(n);
            uvs.push_back({ (float)s / segs, (float)r / rings });
        }
    }
    int st = segs + 1;
    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < segs; ++s) {
            int a = base + r * st + s, b = a + 1, c = a + st, d = c + 1;
            if (r > 0) { tris.push_back(a); tris.push_back(b); tris.push_back(d); }
            if (r < rings - 1) { tris.push_back(a); tris.push_back(d); tris.push_back(c); }
        }
    }
}

inline bool ensureAssetsBuilt() {
    if (!tco_spb::resolveApi()) return false;
    if (gcTarget(g_state.trunkMeshGc) && gcTarget(g_state.branchMeshGc) &&
        gcTarget(g_state.branchTexGc) && gcTarget(g_state.trunkMatGc) &&
        gcTarget(g_state.starMeshGc) && gcTarget(g_state.starMatGc) &&
        gcTarget(g_state.ornMeshGc[0]) && gcTarget(g_state.ornMatGc[0]) &&
        gcTarget(g_state.ornMeshGc[1]) && gcTarget(g_state.ornMatGc[1]) &&
        gcTarget(g_state.ornMeshGc[2]) && gcTarget(g_state.ornMatGc[2])) {
        return true;
    }

    if (!gcTarget(g_state.branchTexGc)) {
        const int S = 128;
        std::vector<uint8_t> rgba((size_t)S * S * 4, 0);
        for (int y = 0; y < S; ++y) {
            float vf = (float)y / (float)(S - 1);
            float halfW = 0.08f + 0.42f * vf;
            for (int x = 0; x < S; ++x) {
                float uf = ((float)x / (float)(S - 1)) - 0.5f;
                float ax = fabsf(uf);
                size_t idx = ((size_t)y * S + x) * 4;
                if (ax < 0.032f && vf > 0.12f) {
                    rgba[idx+0] = 74; rgba[idx+1] = 48; rgba[idx+2] = 28; rgba[idx+3] = 255;
                } else if (ax <= halfW) {
                    float rib = sinf((vf * 16.0f - ax * 18.0f) * 3.14159f);
                    if (rib > -0.35f) {
                        bool frost = (rib > 0.65f) || (vf < 0.16f && (x + y) % 3 == 0);
                        rgba[idx+0] = frost ? 228 : 24;
                        rgba[idx+1] = frost ? 238 : (uint8_t)(72 + (int)(22 * vf));
                        rgba[idx+2] = frost ? 248 : 34;
                        rgba[idx+3] = 255;
                    }
                }
            }
        }
        std::vector<uint8_t> png;
        if (encodeRgbaPng(rgba.data(), S, S, png)) {
            void* tex = loadTexturePng(png.data(), png.size(), false);
            if (tex) g_state.branchTexGc = gcPin(tex);
        }
        if (!gcTarget(g_state.branchTexGc)) return false;
    }

    if (!gcTarget(g_state.trunkMeshGc)) {
        std::vector<Vector3> v, n; std::vector<Vector2> u; std::vector<int32_t> t;
        appendUnitCylinder(v, n, u, t, 0.0f, 3.05f, 0.11f, 0.02f, 10);
        void* m = buildMeshFromArrays(v, n, u, t);
        if (!m) return false;
        g_state.trunkMeshGc = gcPin(m);
    }
    if (!gcTarget(g_state.trunkMatGc)) {
        void* mat = makeEmissiveMaterial({ 0.34f, 0.21f, 0.12f, 1.0f }, { 0, 0, 0, 0 });
        if (!mat) return false;
        g_state.trunkMatGc = gcPin(mat);
    }

    if (!gcTarget(g_state.branchMeshGc)) {
        std::vector<Vector3> v, n; std::vector<Vector2> u; std::vector<int32_t> t;
        for (int tier = 0; tier < 7; ++tier) {
            float tf = (float)tier / 6.0f;
            float yt = 0.55f + tf * 2.35f;
            float bl = 1.05f * (1.0f - 0.72f * tf) + 0.18f;
            float bw = bl * 0.65f;
            int nb = 10 - tier;
            for (int bi = 0; bi < nb; ++bi) {
                float a = (float)bi * (6.2831853f / (float)nb) + tf * 1.1f;
                float ca = cosf(a), sa = sinf(a);
                Vector3 fwd = { sa, -0.34f, ca };
                Vector3 right = { ca, 0.0f, -sa };
                Vector3 up = { -sa * 0.2f, 0.96f, -ca * 0.2f };
                int base = (int)v.size();
                v.push_back({ right.x * (-bw*0.5f), yt, right.z * (-bw*0.5f) });
                v.push_back({ right.x * ( bw*0.5f), yt, right.z * ( bw*0.5f) });
                v.push_back({ fwd.x * bl + right.x * ( bw*0.4f), yt + fwd.y * bl, fwd.z * bl + right.z * ( bw*0.4f) });
                v.push_back({ fwd.x * bl + right.x * (-bw*0.4f), yt + fwd.y * bl, fwd.z * bl + right.z * (-bw*0.4f) });
                for (int k = 0; k < 4; ++k) n.push_back(up);
                u.push_back({ 0, 0 }); u.push_back({ 1, 0 }); u.push_back({ 1, 1 }); u.push_back({ 0, 1 });
                t.push_back(base); t.push_back(base+2); t.push_back(base+1);
                t.push_back(base); t.push_back(base+3); t.push_back(base+2);
                t.push_back(base); t.push_back(base+1); t.push_back(base+2);
                t.push_back(base); t.push_back(base+2); t.push_back(base+3);
            }
        }
        void* m = buildMeshFromArrays(v, n, u, t);
        if (!m) return false;
        g_state.branchMeshGc = gcPin(m);
    }

    if (!gcTarget(g_state.starMeshGc)) {
        std::vector<Vector3> v, n; std::vector<Vector2> u; std::vector<int32_t> t;
        appendSphereAt(v, n, u, t, { 0.0f, 3.16f, 0.0f }, 0.13f);
        void* m = buildMeshFromArrays(v, n, u, t);
        if (!m) return false;
        g_state.starMeshGc = gcPin(m);
    }
    if (!gcTarget(g_state.starMatGc)) {
        void* mat = makeEmissiveMaterial({ 1.0f, 0.84f, 0.25f, 1.0f }, { 1.15f, 0.92f, 0.22f, 1.0f });
        if (!mat) return false;
        g_state.starMatGc = gcPin(mat);
    }

    const UnityColor ornCols[3] = {
        { 0.90f, 0.14f, 0.18f, 1.0f },
        { 0.96f, 0.78f, 0.24f, 1.0f },
        { 0.20f, 0.54f, 0.95f, 1.0f }
    };
    for (int k = 0; k < 3; ++k) {
        if (!gcTarget(g_state.ornMeshGc[k])) {
            std::vector<Vector3> v, n; std::vector<Vector2> u; std::vector<int32_t> t;
            for (int tier = 0; tier < 5; ++tier) {
                float tf = (float)tier / 4.0f;
                float r = 0.88f * (1.0f - 0.65f * tf);
                float y = 0.65f + tf * 2.0f;
                float a = tf * 2.1f + (float)k * 2.094f;
                appendSphereAt(v, n, u, t, { sinf(a) * r, y, cosf(a) * r }, 0.052f);
            }
            void* m = buildMeshFromArrays(v, n, u, t);
            if (!m) return false;
            g_state.ornMeshGc[k] = gcPin(m);
        }
        if (!gcTarget(g_state.ornMatGc[k])) {
            void* mat = makeEmissiveMaterial(ornCols[k], { ornCols[k].r * 0.2f, ornCols[k].g * 0.2f, ornCols[k].b * 0.2f, 1.0f });
            if (!mat) return false;
            g_state.ornMatGc[k] = gcPin(mat);
        }
    }
    return true;
}

inline void* createWinterStdMat(
    void* albTex, void* nrmTex, void* mgTex,
    float metal, float gloss,
    bool cutout, bool emissive, UnityColor emisCol, float bumpScale = 0.90f, bool fadeBlend = false
) {
    auto& api = tco_spb::g_api;
    void* stdSh = api.Shader_Find ? api.Shader_Find(fn_il2cpp_string_new("Standard"), nullptr) : nullptr;
    if (!stdSh) return nullptr;
    void* matKlass = findClassByName("UnityEngine", "Material");
    if (!matKlass || !api.Material_ctor_shader) return nullptr;

    void* mat = fn_il2cpp_object_new(matKlass);
    if (!mat) return nullptr;
    api.Material_ctor_shader(mat, stdSh, nullptr);

    if (api.Material_set_mainTexture && albTex) api.Material_set_mainTexture(mat, albTex, nullptr);
    if (api.Material_SetColor) {
        api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), { 1.0f, 1.0f, 1.0f, 1.0f }, nullptr);
    }
    if (api.Material_SetFloat) {
        api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), metal, nullptr);
        api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), gloss, nullptr);
    }

    if (nrmTex && api.Material_SetTexture) {
        api.Material_SetTexture(mat, fn_il2cpp_string_new("_BumpMap"), nrmTex, nullptr);
        if (api.Material_EnableKeyword) api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_NORMALMAP"), nullptr);
        if (api.Material_SetFloat) api.Material_SetFloat(mat, fn_il2cpp_string_new("_BumpScale"), bumpScale, nullptr);
    }
    if (mgTex && api.Material_SetTexture) {
        api.Material_SetTexture(mat, fn_il2cpp_string_new("_MetallicGlossMap"), mgTex, nullptr);
        if (api.Material_EnableKeyword) api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_METALLICGLOSSMAP"), nullptr);
    }

    if (fadeBlend) {
        if (api.Material_SetFloat) {
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_Mode"), 2.0f, nullptr);
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_SrcBlend"), 5.0f, nullptr);
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_DstBlend"), 10.0f, nullptr);
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_ZWrite"), 0.0f, nullptr);
        }
        if (api.Material_EnableKeyword) api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_ALPHABLEND_ON"), nullptr);
        if (api.Material_set_renderQueue) api.Material_set_renderQueue(mat, 3000, nullptr);
    } else if (cutout) {
        if (api.Material_SetFloat) {
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_Mode"), 1.0f, nullptr);
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_Cutoff"), 0.40f, nullptr);
        }
        if (api.Material_EnableKeyword) api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_ALPHATEST_ON"), nullptr);
        if (api.Material_set_renderQueue) api.Material_set_renderQueue(mat, 2450, nullptr);
    }

    if (emissive && api.Material_EnableKeyword) {
        api.Material_EnableKeyword(mat, fn_il2cpp_string_new("_EMISSION"), nullptr);
        if (api.Material_SetTexture && albTex) {
            api.Material_SetTexture(mat, fn_il2cpp_string_new("_EmissionMap"), albTex, nullptr);
        }
        if (api.Material_SetColor) {
            api.Material_SetColor(mat, fn_il2cpp_string_new("_EmissionColor"), emisCol, nullptr);
        }
    }
    return mat;
}

inline bool areEpakAssetsReady() {
    if (!g_state.pakReady || g_state.chunks.empty()) return false;
    if (!gcTarget(g_state.matSnowFadeGc) || !gcTarget(g_state.matCutGc) ||
        !gcTarget(g_state.matMatGc) || !gcTarget(g_state.matGlsGc) ||
        !gcTarget(g_state.matGoldGc) || !gcTarget(g_state.matMulGc)) {
        return false;
    }
    for (auto& kv : g_state.chunks) {
        if (!gcTarget(kv.second)) return false;
    }
    return true;
}

inline bool ensureWinterGarageLoaded() {
    if (areEpakAssetsReady()) return true;
    if (!tco_spb::resolveApi()) return false;

    EpakData pak;
    if (!epakAcquireData(EPAK_WINTER_GARAGE, pak)) {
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
    freeGcHandle(&g_state.texGarageMainGc);
    freeGcHandle(&g_state.texGaragePropsGc);
    freeGcHandle(&g_state.matSnowFadeGc);
    freeGcHandle(&g_state.matCutGc);
    freeGcHandle(&g_state.matMatGc);
    freeGcHandle(&g_state.matGlsGc);
    freeGcHandle(&g_state.matGoldGc);
    freeGcHandle(&g_state.matMulGc);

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

    const uint8_t* tex3Ptr = nullptr; uint32_t tex3Len = 0;
    const uint8_t* tex4Ptr = nullptr; uint32_t tex4Len = 0;
    const uint8_t* tex5Ptr = nullptr; uint32_t tex5Len = 0;
    auto readOptPng = [&](const uint8_t*& outPtr, uint32_t& outLen) {
        if (cur + 4 <= end) {
            uint32_t l = 0;
            memcpy(&l, cur, 4);
            cur += 4;
            if (l > 0 && cur + l <= end) {
                outPtr = cur; outLen = l;
                cur += l;
            }
        }
    };
    if (isPbrV2) {
        readOptPng(tex3Ptr, tex3Len);
        readOptPng(tex4Ptr, tex4Len);
        readOptPng(tex5Ptr, tex5Len);
    }

    void* texAlb = loadTexturePng(pak.tex1.data(), pak.tex1.size(), false, 1);
    void* texMg  = !pak.tex2.empty() ? loadTexturePng(pak.tex2.data(), pak.tex2.size(), true, 1) : nullptr;
    void* texNrm = (tex3Ptr && tex3Len > 0) ? loadTexturePng(tex3Ptr, tex3Len, true, 1) : nullptr;
    void* texGarM = (tex4Ptr && tex4Len > 0) ? loadTexturePng(tex4Ptr, tex4Len, false, 0  ) : nullptr;
    void* texGarP = (tex5Ptr && tex5Len > 0) ? loadTexturePng(tex5Ptr, tex5Len, false, 0  ) : nullptr;
    if (!texAlb) return false;

    g_state.texAlbGc = gcPin(texAlb);
    if (texMg)   g_state.texMgGc  = gcPin(texMg);
    if (texNrm)  g_state.texNrmGc = gcPin(texNrm);
    if (texGarM) g_state.texGarageMainGc  = gcPin(texGarM);
    if (texGarP) g_state.texGaragePropsGc = gcPin(texGarP);

    void* mFade = createWinterStdMat(texAlb, texNrm, texMg, 0.02f, 0.34f, false, false, {0,0,0,0}, 0.80f, true);
    void* mCut  = createWinterStdMat(texAlb, texNrm, texMg, 0.0f,  0.30f, true,  false, {0,0,0,0}, 0.90f);
    void* mMat  = createWinterStdMat(texAlb, texNrm, texMg, 0.04f, 0.32f, false, false, {0,0,0,0}, 0.95f);
    void* mGls  = createWinterStdMat(texAlb, texNrm, texMg, 0.35f, 0.88f, false, false, {0,0,0,0}, 0.70f);
    void* mGold = createWinterStdMat(texAlb, nullptr, nullptr, 0.05f, 0.55f, false, true, { 1.35f, 1.35f, 1.35f, 1.0f });
    void* mMul  = createWinterStdMat(texAlb, nullptr, nullptr, 0.05f, 0.55f, false, true, { 1.30f, 1.30f, 1.30f, 1.0f });
    if (!mFade || !mCut || !mMat || !mGls || !mGold || !mMul) return false;

    g_state.matSnowFadeGc = gcPin(mFade);
    g_state.matCutGc  = gcPin(mCut);
    g_state.matMatGc  = gcPin(mMat);
    g_state.matGlsGc  = gcPin(mGls);
    g_state.matGoldGc = gcPin(mGold);
    g_state.matMulGc  = gcPin(mMul);
    g_state.pakReady  = true;

    epakReleaseCpuRam(EPAK_WINTER_GARAGE);
    return true;
}

inline void* addChildMesh(void* parentTf, const char* name, void* mesh, void* mat) {
    auto& api = tco_spb::g_api;
    static void* s_goKlass = nullptr;
    static void* s_mfType  = nullptr;
    static void* s_mrType  = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_mfType)  s_mfType  = findTypeObject("UnityEngine", "MeshFilter");
    if (!s_mrType)  s_mrType  = findTypeObject("UnityEngine", "MeshRenderer");
    if (!s_goKlass || !s_mfType || !s_mrType) return nullptr;

    void* go = fn_il2cpp_object_new(s_goKlass);
    if (!go) return nullptr;
    api.GameObject_ctor_name(go, fn_il2cpp_string_new(name), nullptr);
    void* tf = api.GameObject_get_transform(go, nullptr);
    if (tf && parentTf && api.Transform_SetParent) {
        api.Transform_SetParent(tf, parentTf, false, nullptr);
        if (api.Transform_set_localPosition) api.Transform_set_localPosition(tf, { 0.0f, 0.0f, 0.0f }, nullptr);
        if (api.Transform_set_localScale)    api.Transform_set_localScale(tf, { 1.0f, 1.0f, 1.0f }, nullptr);
    }
    void* mf = api.GameObject_AddComponent(go, s_mfType, nullptr);
    void* mr = api.GameObject_AddComponent(go, s_mrType, nullptr);
    if (mf && mesh) api.MeshFilter_set_sharedMesh(mf, mesh, nullptr);
    if (mr && mat)  api.Renderer_set_sharedMaterial(mr, mat, nullptr);
    return go;
}

inline void spawnWinterGarageRoot() {
    auto& api = tco_spb::g_api;
    static void* s_goKlass = nullptr;
    if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
    if (!s_goKlass) return;

    void* root = fn_il2cpp_object_new(s_goKlass);
    if (!root) return;
    api.GameObject_ctor_name(root, fn_il2cpp_string_new("ElementWinterGarage"), nullptr);
    void* rootTf = api.GameObject_get_transform(root, nullptr);
    if (!rootTf) return;

    if (api.Transform_set_position)   api.Transform_set_position(rootTf, { 4.20f, 0.90f, -5.60f }, nullptr);
    if (api.Transform_set_localScale) api.Transform_set_localScale(rootTf, { 2.0f, 2.0f, 2.0f }, nullptr);

    for (auto& kv : g_state.chunks) {
        void* mesh = gcTarget(kv.second);
        void* mat  = nullptr;
        const char* nm = "Part";
        switch (kv.first) {
            case 4:  mat = gcTarget(g_state.matSnowFadeGc); nm = "WG_SnowPowderFade"; break;
            case 5:  mat = gcTarget(g_state.matCutGc);      nm = "WG_PineCutout";     break;
            case 7:  mat = gcTarget(g_state.matMatGc);      nm = "WG_SnowMatte";      break;
            case 8:  mat = gcTarget(g_state.matGlsGc);      nm = "WG_OrnGifts";       break;
            case 9:  mat = gcTarget(g_state.matGoldGc);     nm = "WG_LightsGold";     break;
            case 20: mat = gcTarget(g_state.matMulGc);      nm = "WG_LightsMulti";    break;
            default: break;
        }
        if (mesh && mat) addChildMesh(rootTf, nm, mesh, mat);
    }

    g_state.rootGoGc = gcPin(root);
}

inline void restoreGarageLights() {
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

inline void updateWinterLighting(void* garageTf, bool enable) {
    if (!enable) {
        restoreGarageLights();
        return;
    }
    auto& api = tco_spb::g_api;
    if (!garageTf || !api.Object_FindObjectsOfType || !api.Light_get_type ||
        !api.Light_get_color_Injected || !api.Light_set_color_Injected ||
        !api.Light_get_intensity || !api.Light_set_intensity ||
        !api.Component_get_transform || !api.Transform_IsChildOf || !get_position_tf) {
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
            if (api.Light_get_type(lt, nullptr) != 2  ) continue;
            void* ltf = api.Component_get_transform(lt, nullptr);
            if (!ltf || !api.Transform_IsChildOf(ltf, garageTf, nullptr)) continue;

            CachedGarageLight cl;
            cl.lightGc = gcPin(lt);
            api.Light_get_color_Injected(lt, &cl.origCol, nullptr);
            cl.origIntensity = api.Light_get_intensity(lt, nullptr);
            cl.pos = get_position_tf(ltf);
            g_state.lights.push_back(cl);
        }
        g_state.lightsCached = !g_state.lights.empty();
    }

    if (!g_state.lightsApplied && g_state.lightsCached) {
        for (auto& cl : g_state.lights) {
            void* lt = gcTarget(cl.lightGc);
            if (!lt) continue;
            UnityColor nc = cl.origCol;
            float ni = cl.origIntensity;
            if (cl.pos.x < 1.5f && cl.pos.z < -8.5f) {
                nc = { 1.0f, 0.78f, 0.44f, 1.0f };
                ni = cl.origIntensity * 1.24f;
            } else if (cl.pos.z < -11.4f && cl.pos.x > 4.5f) {
                nc = { 1.0f, 0.80f, 0.48f, 1.0f };
                ni = cl.origIntensity * 1.18f;
            } else if (cl.pos.y > 5.0f) {
                nc = {
                    cl.origCol.r * 0.82f,
                    cl.origCol.g * 0.92f,
                    std::fminf(1.0f, cl.origCol.b * 1.08f + 0.06f),
                    1.0f
                };
                ni = cl.origIntensity * 0.92f;
            }
            api.Light_set_color_Injected(lt, &nc, nullptr);
            api.Light_set_intensity(lt, ni, nullptr);
        }
        g_state.lightsApplied = true;
    }
}

inline bool ensureSnowFlakeAssets() {
    if (gcTarget(g_state.flakeMeshGc) && gcTarget(g_state.flakeMatGc)) return true;

    if (!gcTarget(g_state.flakeMeshGc)) {
        std::vector<Vector3> v = {
            { 0.0f,  0.5f, 0.0f }, { 0.42f, 0.0f, 0.0f }, { 0.0f, -0.5f, 0.0f }, { -0.42f, 0.0f, 0.0f },
            { 0.0f,  0.5f, 0.0f }, { 0.0f, 0.0f, 0.42f }, { 0.0f, -0.5f, 0.0f }, { 0.0f, 0.0f, -0.42f }
        };
        std::vector<Vector3> n = {
            { 0,0,-1 }, { 0,0,-1 }, { 0,0,-1 }, { 0,0,-1 },
            { 1,0,0 },  { 1,0,0 },  { 1,0,0 },  { 1,0,0 }
        };
        std::vector<Vector2> uv(8, { 0.5f, 0.5f });
        std::vector<int32_t> tr = {
            0,1,2, 0,2,3, 0,2,1, 0,3,2,
            4,5,6, 4,6,7, 4,6,5, 4,7,6
        };
        void* m = buildMeshFromArrays(v, n, uv, tr);
        if (!m) return false;
        g_state.flakeMeshGc = gcPin(m);
    }

    if (!gcTarget(g_state.flakeMatGc)) {
        void* mat = makeEmissiveMaterial({ 0.90f, 0.96f, 1.0f, 1.0f }, { 0.70f, 0.80f, 0.92f, 1.0f });
        if (!mat) return false;
        g_state.flakeMatGc = gcPin(mat);
    }
    return true;
}

inline void destroySnowFlakes() {
    destroyGoHandle(g_state.flakeRootGc);
    for (auto& fl : g_state.flakes) {
        if (fl.tfGc) freeGcHandle(&fl.tfGc);
    }
    g_state.flakes.clear();
}

inline void updateGarageSnowflakes(bool enable, uint64_t nowMs) {
    if (!enable) {
        destroySnowFlakes();
        return;
    }
    if (!ensureSnowFlakeAssets()) return;
    auto& api = tco_spb::g_api;

    if (!gcTarget(g_state.flakeRootGc)) {
        static void* s_goKlass = nullptr;
        if (!s_goKlass) s_goKlass = findClassByName("UnityEngine", "GameObject");
        if (!s_goKlass) return;

        void* froot = fn_il2cpp_object_new(s_goKlass);
        if (!froot) return;
        api.GameObject_ctor_name(froot, fn_il2cpp_string_new("ElementGarageSnow"), nullptr);
        void* frTf = api.GameObject_get_transform(froot, nullptr);
        if (!frTf) return;
        g_state.flakeRootGc = gcPin(froot);

        void* fmesh = gcTarget(g_state.flakeMeshGc);
        void* fmat  = gcTarget(g_state.flakeMatGc);
        g_state.flakes.clear();
        const int kCount = 52;
        g_state.flakes.reserve(kCount);
        for (int i = 0; i < kCount; ++i) {
            uint32_t h = (uint32_t)(i * 2654435761u ^ 0x9E3779B9u);
            auto rnd = [&](float lo, float hi) {
                h = h * 1664525u + 1013904223u;
                float u = (float)(h & 0xFFFFu) / 65535.0f;
                return lo + u * (hi - lo);
            };
            SnowFlake sf;
            sf.x = rnd(-2.4f, 7.3f);
            sf.y = rnd(1.2f, 5.8f);
            sf.z = rnd(-11.8f, 1.0f);
            sf.speed = rnd(0.24f, 0.42f);
            sf.phase = rnd(0.0f, 6.28f);
            sf.amp   = rnd(0.08f, 0.20f);
            sf.scale = rnd(0.018f, 0.032f);

            void* go = addChildMesh(frTf, "Flake", fmesh, fmat);
            void* tf = go ? api.GameObject_get_transform(go, nullptr) : nullptr;
            if (tf) {
                sf.tfGc = gcPin(tf);
                if (api.Transform_set_localScale) {
                    api.Transform_set_localScale(tf, { sf.scale, sf.scale, sf.scale }, nullptr);
                }
                if (api.Transform_set_localPosition) {
                    api.Transform_set_localPosition(tf, { sf.x, sf.y, sf.z }, nullptr);
                }
                g_state.flakes.push_back(sf);
            }
        }
    }

    float dt = 0.016f;
    if (g_state.lastTickMs > 0 && nowMs > g_state.lastTickMs) {
        dt = (float)(nowMs - g_state.lastTickMs) * 0.001f;
        if (dt > 0.10f) dt = 0.10f;
    }
    float tSec = (float)(nowMs % 600000ULL) * 0.001f;

    for (auto& sf : g_state.flakes) {
        sf.y -= sf.speed * dt;
        if (sf.y < 1.05f) sf.y = 5.85f;
        float wx = sf.x + sinf(tSec * 1.15f + sf.phase) * sf.amp;
        float wz = sf.z + cosf(tSec * 0.90f + sf.phase) * sf.amp;
        void* tf = gcTarget(sf.tfGc);
        if (tf && api.Transform_set_localPosition) {
            api.Transform_set_localPosition(tf, { wx, sf.y, wz }, nullptr);
        }
    }
}

inline void restoreGarageFrostTextures() {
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

inline void applyGarageFrostTextures(bool enable) {
    if (!enable) {
        restoreGarageFrostTextures();
        return;
    }
    void* texMain  = gcTarget(g_state.texGarageMainGc);
    void* texProps = gcTarget(g_state.texGaragePropsGc);
    if (!texMain && !texProps) return;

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
            len <= 0 || len > 4000) {
            return;
        }
        for (int i = 0; i < len; ++i) {
            void* m = nullptr;
            KittyMemory::memRead(&m, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + (size_t)i * sizeof(void*)), sizeof(void*));
            if (!m || !isNativeValidUnityObject(m) || !Object__GetName) continue;
            void* nmObj = Object__GetName(m);
            if (!nmObj || !isValidPtr((uintptr_t)nmObj)) continue;
            std::string nm = readMonoString((uintptr_t)nmObj);
            bool isMain  = (nm.rfind("MainMaterial", 0) == 0);
            bool isProps = (nm.rfind("G18_AT", 0) == 0);
            if (!isMain && !isProps) continue;

            void* origTex = Material__GetTextureImpl(m, s_id_MainTex);
            if (!origTex || !isNativeValidUnityObject(origTex)) continue;

            CachedGarageMat cm;
            cm.matGc     = gcPin(m);
            cm.origTexGc = gcPin(origTex);
            cm.isMain    = isMain;
            g_state.mats.push_back(cm);
        }
        g_state.matsCached = !g_state.mats.empty();
    }

    if (!g_state.matsApplied && g_state.matsCached) {
        auto& api = tco_spb::g_api;
        for (auto& cm : g_state.mats) {
            void* mat = gcTarget(cm.matGc);
            void* newTex = cm.isMain ? texMain : texProps;
            if (!mat || !newTex) continue;
            Material__SetTextureImpl(mat, s_id_MainTex, newTex);
            if (api.Material_set_mainTexture) api.Material_set_mainTexture(mat, newTex, nullptr);
        }
        g_state.matsApplied = true;
    }
}

inline void resetOnRoomEnter() {
    restoreGarageFrostTextures();
    for (auto& cm : g_state.mats) {
        if (cm.matGc) freeGcHandle(&cm.matGc);
        if (cm.origTexGc) freeGcHandle(&cm.origTexGc);
    }
    g_state.mats.clear();
    g_state.matsCached = false;
    restoreGarageLights();
    for (auto& cl : g_state.lights) {
        if (cl.lightGc) freeGcHandle(&cl.lightGc);
    }
    g_state.lights.clear();
    g_state.lightsCached = false;
    destroyGoHandle(g_state.rootGoGc);
    destroySnowFlakes();
    g_state.lastTickMs = 0;
}

inline void tick(void* carSelectInst) {
    if (!opt_garage_trees || !carSelectInst || !isNativeValidUnityObject(carSelectInst)) {
        resetOnRoomEnter();
        return;
    }
    if (!tco_spb::resolveApi()) return;

    auto& api = tco_spb::g_api;
    void* garageGo = api.GameObject_Find ? api.GameObject_Find(fn_il2cpp_string_new("RRO_Garage_2019"), nullptr) : nullptr;
    if (!garageGo || !isNativeValidUnityObject(garageGo)) {
        return;
    }
    void* garageTf = api.GameObject_get_transform ? api.GameObject_get_transform(garageGo, nullptr) : nullptr;

    if (!ensureWinterGarageLoaded()) return;

    if (!gcTarget(g_state.rootGoGc)) {
        spawnWinterGarageRoot();
    }

    uint64_t nowMs = wgNowMs();
    if (g_state.lastTickMs == 0) g_state.lastTickMs = nowMs;

    void* mGold = gcTarget(g_state.matGoldGc);
    void* mMul  = gcTarget(g_state.matMulGc);
    if (api.Material_SetColor) {
        if (opt_garage_winter_twinkle) {
            float t = (float)(nowMs % 600000ULL) * 0.001f;
            float gGlow = 1.08f + 0.34f * sinf(t * 2.1f);
            float mGlow = 1.06f + 0.32f * cosf(t * 1.7f + 0.8f);
            if (mGold) api.Material_SetColor(mGold, fn_il2cpp_string_new("_EmissionColor"), { gGlow, gGlow * 0.96f, gGlow * 0.88f, 1.0f }, nullptr);
            if (mMul)  api.Material_SetColor(mMul,  fn_il2cpp_string_new("_EmissionColor"), { mGlow, mGlow, mGlow, 1.0f }, nullptr);
        } else {
            if (mGold) api.Material_SetColor(mGold, fn_il2cpp_string_new("_EmissionColor"), { 1.25f, 1.20f, 1.12f, 1.0f }, nullptr);
            if (mMul)  api.Material_SetColor(mMul,  fn_il2cpp_string_new("_EmissionColor"), { 1.20f, 1.20f, 1.20f, 1.0f }, nullptr);
        }
    }

    applyGarageFrostTextures(true);
    updateWinterLighting(garageTf, opt_garage_winter_lights);
    updateGarageSnowflakes(opt_garage_winter_snow, nowMs);

    g_state.lastTickMs = nowMs;
}

}

void tickGarageTreesInMenu(void* carSelectInst) {
    garage_trees::tick(carSelectInst);
}

void resetGarageTreesOnRoomEnter() {
    garage_trees::resetOnRoomEnter();
}

#endif
