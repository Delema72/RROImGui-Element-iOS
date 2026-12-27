#ifndef ELEMENT_SKILL_RAMP_HPP
#define ELEMENT_SKILL_RAMP_HPP

#include <zlib.h>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include <atomic>
#include "ui/anti_coin_tex.hpp"

namespace skill_ramp {

struct Vec2 { float x, y; };

static uint32_t g_rampMeshGc    = 0;
static uint32_t g_rampColMeshGc = 0;
static uint32_t g_rampTexGc     = 0;
static uint32_t g_rampMatGc     = 0;
static std::vector<uint32_t> g_spawnedRampGcs;

static constexpr int kMaxRamps = 16;

inline void appendBE32(std::vector<uint8_t>& out, uint32_t v) {
    out.push_back((uint8_t)((v >> 24) & 0xFF));
    out.push_back((uint8_t)((v >> 16) & 0xFF));
    out.push_back((uint8_t)((v >>  8) & 0xFF));
    out.push_back((uint8_t)( v        & 0xFF));
}

inline void appendPngChunk(std::vector<uint8_t>& out, const char type[4], const uint8_t* data, size_t len) {
    appendBE32(out, (uint32_t)len);
    size_t start = out.size();
    out.insert(out.end(), type, type + 4);
    if (len > 0 && data) out.insert(out.end(), data, data + len);
    uint32_t crc = (uint32_t)crc32(0L, Z_NULL, 0);
    crc = (uint32_t)crc32(crc, out.data() + start, (uInt)(4 + len));
    appendBE32(out, crc);
}

inline std::vector<uint8_t> buildSkillRampPng(int W = 256, int H = 256) {
    std::vector<uint8_t> raw;
    raw.reserve((size_t)H * (1 + W * 4));
    for (int y = 0; y < H; ++y) {
        raw.push_back(0);
        float v = (float)y / (float)(H - 1);
        for (int x = 0; x < W; ++x) {
            float u = (float)x / (float)(W - 1);

            uint32_t h = (uint32_t)(x * 374761393u + y * 668265263u);
            h = (h ^ (h >> 13)) * 1274126177u;
            int grain = (int)((h >> 24) & 15) - 7;
            int r = 34 + grain, g = 37 + grain, b = 44 + grain;

            if (u < 0.14f || u > 0.86f) {
                float diag = fmodf(u * 10.0f + v * 12.0f, 1.0f);
                if (diag < 0.50f) {
                    r = 245; g = 196; b = 18;
                } else {
                    r = 20; g = 22; b = 26;
                }
            } else if (u < 0.155f || u > 0.845f) {

                r = 235; g = 238; b = 245;
            } else {

                float cx = fabsf(u - 0.5f);
                if (cx < 0.24f) {

                    float cv = fmodf(v * 4.0f - cx * 1.45f + 4.0f, 1.0f);
                    if (cv > 0.18f && cv < 0.36f) {
                        r = 250; g = 204; b = 24;
                    } else if (cv >= 0.36f && cv < 0.41f) {
                        r = 255; g = 240; b = 180;
                    }
                }

                if (((y / 8) % 2) == 0) {
                    r = (r * 94) / 100;
                    g = (g * 94) / 100;
                    b = (b * 94) / 100;
                }
            }

            if (r < 0) r = 0; if (r > 255) r = 255;
            if (g < 0) g = 0; if (g > 255) g = 255;
            if (b < 0) b = 0; if (b > 255) b = 255;
            raw.push_back((uint8_t)r);
            raw.push_back((uint8_t)g);
            raw.push_back((uint8_t)b);
            raw.push_back(255);
        }
    }

    uLongf compBound = compressBound((uLong)raw.size());
    std::vector<uint8_t> comp(compBound);
    if (compress2(comp.data(), &compBound, raw.data(), (uLong)raw.size(), Z_BEST_SPEED) != Z_OK) {
        return {};
    }
    comp.resize(compBound);

    std::vector<uint8_t> png;
    static const uint8_t kSig[8] = { 137, 80, 78, 71, 13, 10, 26, 10 };
    png.insert(png.end(), kSig, kSig + 8);

    std::vector<uint8_t> ihdr;
    appendBE32(ihdr, (uint32_t)W);
    appendBE32(ihdr, (uint32_t)H);
    ihdr.push_back(8);
    ihdr.push_back(6);
    ihdr.push_back(0);
    ihdr.push_back(0);
    ihdr.push_back(0);
    appendPngChunk(png, "IHDR", ihdr.data(), ihdr.size());
    appendPngChunk(png, "IDAT", comp.data(), comp.size());
    appendPngChunk(png, "IEND", nullptr, 0);
    return png;
}

inline void* buildRampMesh(bool colliderOnly) {
    if (!tco_wl::resolveApi()) return nullptr;
    auto& api = tco_wl::g_api;
    if (!api.Mesh_ctor || !api.Mesh_set_vertices || !api.Mesh_set_normals ||
        !api.Mesh_set_uv || !api.Mesh_set_triangles || !api.Mesh_RecalculateBounds) {
        return nullptr;
    }

    void* meshKlass = findClassByName("UnityEngine", "Mesh");
    void* vec3Klass = findClassByName("UnityEngine", "Vector3");
    void* vec2Klass = findClassByName("UnityEngine", "Vector2");
    void* intKlass  = findClassByName("System", "Int32");
    if (!meshKlass || !vec3Klass || !vec2Klass || !intKlass || !fn_il2cpp_object_new || !fn_il2cpp_array_new) {
        return nullptr;
    }

    const int SEGS = 24;
    const float HALF_W = 3.20f;
    const float LEN    = 14.0f;
    const float MAX_H  = 4.60f;
    const float CURB_W = 0.24f;
    const float CURB_H = 0.26f;
    const float BASE_Y = -0.35f;

    auto rampY = [&](float t) -> float {
        return MAX_H * powf(t, 1.85f);
    };
    auto rampSlope = [&](float t) -> float {
        if (t < 1e-4f) return 0.0f;
        return (MAX_H * 1.85f * powf(t, 0.85f)) / LEN;
    };

    std::vector<Vector3> verts;
    std::vector<Vector3> norms;
    std::vector<Vec2>    uvs;
    std::vector<int32_t> tris;

    auto addQuadLH = [&](Vector3 a, Vector3 b, Vector3 c, Vector3 d, Vector3 desiredN, Vec2 ua, Vec2 ub, Vec2 uc, Vec2 ud) {
        Vector3 e1 = { b.x - a.x, b.y - a.y, b.z - a.z };
        Vector3 e2 = { c.x - a.x, c.y - a.y, c.z - a.z };
        Vector3 cr = {
            e1.y * e2.z - e1.z * e2.y,
            e1.z * e2.x - e1.x * e2.z,
            e1.x * e2.y - e1.y * e2.x
        };
        float dotN = cr.x * desiredN.x + cr.y * desiredN.y + cr.z * desiredN.z;
        int32_t base = (int32_t)verts.size();
        verts.push_back(a); verts.push_back(b); verts.push_back(c); verts.push_back(d);
        norms.push_back(desiredN); norms.push_back(desiredN); norms.push_back(desiredN); norms.push_back(desiredN);
        uvs.push_back(ua); uvs.push_back(ub); uvs.push_back(uc); uvs.push_back(ud);
        if (dotN >= 0.0f) {
            tris.push_back(base + 0); tris.push_back(base + 1); tris.push_back(base + 2);
            tris.push_back(base + 0); tris.push_back(base + 2); tris.push_back(base + 3);
        } else {
            tris.push_back(base + 0); tris.push_back(base + 2); tris.push_back(base + 1);
            tris.push_back(base + 0); tris.push_back(base + 3); tris.push_back(base + 2);
        }
    };

    {
        Vector3 nLead = { 0.0f, 0.975f, -0.220f };
        addQuadLH({ -HALF_W, -0.18f, -0.80f }, { -HALF_W, 0.0f, 0.0f }, { HALF_W, 0.0f, 0.0f }, { HALF_W, -0.18f, -0.80f },
                  nLead, { 0.0f, 0.0f }, { 0.0f, 0.05f }, { 1.0f, 0.05f }, { 1.0f, 0.0f });
    }

    for (int i = 0; i < SEGS; ++i) {
        float t0 = (float)i / (float)SEGS;
        float t1 = (float)(i + 1) / (float)SEGS;
        float z0 = t0 * LEN, z1 = t1 * LEN;
        float y0 = rampY(t0), y1 = rampY(t1);
        float tm = 0.5f * (t0 + t1);
        float sl = rampSlope(tm);
        float invL = 1.0f / sqrtf(1.0f + sl * sl);
        Vector3 n = { 0.0f, invL, -sl * invL };

        addQuadLH({ -HALF_W, y0, z0 }, { -HALF_W, y1, z1 }, { HALF_W, y1, z1 }, { HALF_W, y0, z0 },
                  n, { 0.0f, t0 }, { 0.0f, t1 }, { 1.0f, t1 }, { 1.0f, t0 });
    }

    for (int i = 0; i < SEGS; ++i) {
        float t0 = (float)i / (float)SEGS;
        float t1 = (float)(i + 1) / (float)SEGS;
        float z0 = t0 * LEN, z1 = t1 * LEN;
        float y0 = rampY(t0), y1 = rampY(t1);
        float c0 = colliderOnly ? y0 : (y0 + CURB_H * t0);
        float c1 = colliderOnly ? y1 : (y1 + CURB_H * t1);

        addQuadLH({ -HALF_W, BASE_Y, z1 }, { -HALF_W, c1, z1 }, { -HALF_W, c0, z0 }, { -HALF_W, BASE_Y, z0 },
                  { -1.0f, 0.0f, 0.0f }, { 0.02f, t1 }, { 0.12f, t1 }, { 0.12f, t0 }, { 0.02f, t0 });

        addQuadLH({  HALF_W, BASE_Y, z0 }, {  HALF_W, c0, z0 }, {  HALF_W, c1, z1 }, {  HALF_W, BASE_Y, z1 },
                  {  1.0f, 0.0f, 0.0f }, { 0.88f, t0 }, { 0.98f, t0 }, { 0.98f, t1 }, { 0.88f, t1 });

        if (!colliderOnly) {

            addQuadLH({ -HALF_W, c0, z0 }, { -HALF_W, c1, z1 }, { -HALF_W + CURB_W, c1, z1 }, { -HALF_W + CURB_W, c0, z0 },
                      { 0.0f, 1.0f, 0.0f }, { 0.02f, t0 }, { 0.02f, t1 }, { 0.12f, t1 }, { 0.12f, t0 });
            addQuadLH({ -HALF_W + CURB_W, y0, z0 }, { -HALF_W + CURB_W, c0, z0 }, { -HALF_W + CURB_W, c1, z1 }, { -HALF_W + CURB_W, y1, z1 },
                      { 1.0f, 0.0f, 0.0f }, { 0.02f, t0 }, { 0.12f, t0 }, { 0.12f, t1 }, { 0.02f, t1 });

            addQuadLH({ HALF_W - CURB_W, c0, z0 }, { HALF_W - CURB_W, c1, z1 }, { HALF_W, c1, z1 }, { HALF_W, c0, z0 },
                      { 0.0f, 1.0f, 0.0f }, { 0.88f, t0 }, { 0.88f, t1 }, { 0.98f, t1 }, { 0.98f, t0 });
            addQuadLH({ HALF_W - CURB_W, y1, z1 }, { HALF_W - CURB_W, c1, z1 }, { HALF_W - CURB_W, c0, z0 }, { HALF_W - CURB_W, y0, z0 },
                      { -1.0f, 0.0f, 0.0f }, { 0.88f, t1 }, { 0.98f, t1 }, { 0.98f, t0 }, { 0.88f, t0 });
        }
    }

    float backTopY = colliderOnly ? MAX_H : (MAX_H + CURB_H);
    addQuadLH({ -HALF_W, BASE_Y, LEN }, { HALF_W, BASE_Y, LEN }, { HALF_W, backTopY, LEN }, { -HALF_W, backTopY, LEN },
              { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f });
    addQuadLH({ -HALF_W, BASE_Y, LEN }, { HALF_W, BASE_Y, LEN }, { HALF_W, BASE_Y, 0.0f }, { -HALF_W, BASE_Y, 0.0f },
              { 0.0f, -1.0f, 0.0f }, { 0.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 0.0f }, { 0.0f, 0.0f });

    void* mesh = fn_il2cpp_object_new(meshKlass);
    if (!mesh) return nullptr;
    api.Mesh_ctor(mesh, nullptr);

    void* vArr = fn_il2cpp_array_new(vec3Klass, verts.size());
    void* nArr = fn_il2cpp_array_new(vec3Klass, norms.size());
    void* uArr = fn_il2cpp_array_new(vec2Klass, uvs.size());
    void* tArr = fn_il2cpp_array_new(intKlass,  tris.size());
    if (!vArr || !nArr || !uArr || !tArr) return nullptr;

    memcpy(reinterpret_cast<uint8_t*>(vArr) + 0x20, verts.data(), verts.size() * sizeof(Vector3));
    memcpy(reinterpret_cast<uint8_t*>(nArr) + 0x20, norms.data(), norms.size() * sizeof(Vector3));
    memcpy(reinterpret_cast<uint8_t*>(uArr) + 0x20, uvs.data(),   uvs.size()   * sizeof(Vec2));
    memcpy(reinterpret_cast<uint8_t*>(tArr) + 0x20, tris.data(),  tris.size()  * sizeof(int32_t));

    api.Mesh_set_vertices(mesh, vArr, nullptr);
    api.Mesh_set_normals(mesh, nArr, nullptr);
    api.Mesh_set_uv(mesh, uArr, nullptr);
    api.Mesh_set_triangles(mesh, tArr, nullptr);
    api.Mesh_RecalculateBounds(mesh, nullptr);
    return mesh;
}

inline bool ensureAssets() {
    if (!tco_wl::resolveApi()) return false;
    auto& api = tco_wl::g_api;

    void* mesh = readGcHandle(g_rampMeshGc);
    if (!isNativeValidUnityObject(mesh)) {
        freeGcHandle(&g_rampMeshGc);
        mesh = buildRampMesh(false);
        if (!mesh) return false;
        g_rampMeshGc = makeGcHandle(mesh);
    }

    void* colMesh = readGcHandle(g_rampColMeshGc);
    if (!isNativeValidUnityObject(colMesh)) {
        freeGcHandle(&g_rampColMeshGc);
        colMesh = buildRampMesh(true);
        if (!colMesh) return false;
        g_rampColMeshGc = makeGcHandle(colMesh);
    }

    void* tex = readGcHandle(g_rampTexGc);
    if (!isNativeValidUnityObject(tex)) {
        freeGcHandle(&g_rampTexGc);
        void* texKlass  = findClassByName("UnityEngine", "Texture2D");
        void* byteKlass = findClassByName("System", "Byte");
        if (texKlass && byteKlass && api.Texture2D_ctor && api.ImageConversion_LoadImage &&
            fn_il2cpp_object_new && fn_il2cpp_array_new) {
            std::vector<uint8_t> png = buildSkillRampPng(256, 256);
            if (!png.empty()) {
                tex = fn_il2cpp_object_new(texKlass);
                if (tex) {
                    api.Texture2D_ctor(tex, 2, 2, 4  , true, nullptr);
                    void* bArr = fn_il2cpp_array_new(byteKlass, png.size());
                    if (bArr) {
                        memcpy(reinterpret_cast<uint8_t*>(bArr) + 0x20, png.data(), png.size());
                        if (api.ImageConversion_LoadImage(tex, bArr, nullptr)) {
                            if (api.Texture_set_wrapMode) api.Texture_set_wrapMode(tex, 0  , nullptr);
                            if (api.Texture_set_filterMode) api.Texture_set_filterMode(tex, 2  , nullptr);
                            g_rampTexGc = makeGcHandle(tex);
                        }
                    }
                }
            }
        }
    }

    void* mat = readGcHandle(g_rampMatGc);
    if (!isNativeValidUnityObject(mat)) {
        freeGcHandle(&g_rampMatGc);
        void* matKlass = findClassByName("UnityEngine", "Material");
        if (!matKlass || !api.Shader_Find || !api.Material_ctor_shader || !fn_il2cpp_object_new || !fn_il2cpp_string_new) {
            return false;
        }
        void* sh = api.Shader_Find(fn_il2cpp_string_new("Standard"), nullptr);
        if (!sh) sh = api.Shader_Find(fn_il2cpp_string_new("Mobile/Diffuse"), nullptr);
        if (!sh) return false;
        mat = fn_il2cpp_object_new(matKlass);
        if (!mat) return false;
        api.Material_ctor_shader(mat, sh, nullptr);
        void* tObj = readGcHandle(g_rampTexGc);
        if (isNativeValidUnityObject(tObj) && api.Material_set_mainTexture) {
            api.Material_set_mainTexture(mat, tObj, nullptr);
        }
        if (api.Material_SetColor) {
            api.Material_SetColor(mat, fn_il2cpp_string_new("_Color"), { 1.0f, 1.0f, 1.0f, 1.0f }, nullptr);
        }
        if (api.Material_SetFloat) {
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.14f, nullptr);
            api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.36f, nullptr);
        }
        g_rampMatGc = makeGcHandle(mat);
    }

    return isNativeValidUnityObject(readGcHandle(g_rampMeshGc)) &&
           isNativeValidUnityObject(readGcHandle(g_rampColMeshGc)) &&
           isNativeValidUnityObject(readGcHandle(g_rampMatGc));
}

inline int getCount() {
    int alive = 0;
    for (uint32_t gc : g_spawnedRampGcs) {
        if (isNativeValidUnityObject(readGcHandle(gc))) alive++;
    }
    return alive;
}

inline void destroyAll() {
    if (tco_wl::resolveApi() && tco_wl::g_api.Object_Destroy) {
        for (uint32_t& gc : g_spawnedRampGcs) {
            void* go = readGcHandle(gc);
            if (isNativeValidUnityObject(go)) {
                tco_wl::g_api.Object_Destroy(go, nullptr);
            }
            freeGcHandle(&gc);
        }
    } else {
        for (uint32_t& gc : g_spawnedRampGcs) freeGcHandle(&gc);
    }
    g_spawnedRampGcs.clear();
}

inline void resetOnRoomExit() {
    for (uint32_t& gc : g_spawnedRampGcs) freeGcHandle(&gc);
    g_spawnedRampGcs.clear();
}

inline bool spawnAhead(Vector3 carPos, float sinY, float cosY, float distAhead = 5.0f) {
    if (!ensureAssets()) return false;
    auto& api = tco_wl::g_api;

    void* goKlass = findClassByName("UnityEngine", "GameObject");
    void* mfType  = findTypeObject("UnityEngine", "MeshFilter");
    void* mrType  = findTypeObject("UnityEngine", "MeshRenderer");
    void* mcType  = findTypeObject("UnityEngine", "MeshCollider");
    void* mesh    = readGcHandle(g_rampMeshGc);
    void* colMesh = readGcHandle(g_rampColMeshGc);
    void* mat     = readGcHandle(g_rampMatGc);
    if (!goKlass || !mfType || !mrType || !mcType || !mesh || !colMesh || !mat ||
        !api.GameObject_ctor_name || !api.GameObject_AddComponent || !api.GameObject_get_transform ||
        !api.Transform_set_position || !api.Transform_set_localEulerAngles ||
        !api.MeshFilter_set_sharedMesh || !api.Renderer_set_sharedMaterial || !api.MeshCollider_set_sharedMesh) {
        return false;
    }

    while ((int)g_spawnedRampGcs.size() >= kMaxRamps) {
        uint32_t oldGc = g_spawnedRampGcs.front();
        g_spawnedRampGcs.erase(g_spawnedRampGcs.begin());
        void* oldGo = readGcHandle(oldGc);
        if (isNativeValidUnityObject(oldGo) && api.Object_Destroy) {
            api.Object_Destroy(oldGo, nullptr);
        }
        freeGcHandle(&oldGc);
    }

    void* go = fn_il2cpp_object_new(goKlass);
    if (!go) return false;
    api.GameObject_ctor_name(go, fn_il2cpp_string_new("Element_SkillRamp"), nullptr);
    void* tf = api.GameObject_get_transform(go, nullptr);
    if (!tf) {
        if (api.Object_Destroy) api.Object_Destroy(go, nullptr);
        return false;
    }

    Vector3 pos = {
        carPos.x + sinY * distAhead,
        carPos.y - 0.19f,
        carPos.z + cosY * distAhead
    };
    float yawDeg = atan2f(sinY, cosY) * 57.2957795f;
    api.Transform_set_position(tf, pos, nullptr);
    api.Transform_set_localEulerAngles(tf, { 0.0f, yawDeg, 0.0f }, nullptr);

    void* mf = api.GameObject_AddComponent(go, mfType, nullptr);
    void* mr = api.GameObject_AddComponent(go, mrType, nullptr);
    void* mc = api.GameObject_AddComponent(go, mcType, nullptr);
    if (mf) api.MeshFilter_set_sharedMesh(mf, mesh, nullptr);
    if (mr) api.Renderer_set_sharedMaterial(mr, mat, nullptr);
    if (mc) {
        api.MeshCollider_set_sharedMesh(mc, colMesh, nullptr);
        if (api.Collider_set_enabled) {
            api.Collider_set_enabled(mc, true, nullptr);
        }
    }

    g_spawnedRampGcs.push_back(makeGcHandle(go));
    return true;
}

}

namespace anti_tp_cube {

static uint32_t g_lastRendGc  = 0;
static uint32_t g_origMatGc   = 0;
static uint32_t g_redTexGc    = 0;
static uint32_t g_redMatGc    = 0;
static bool     g_isRedNow    = false;

static void (*fn_Mat_set_color)(void*, UnityColor) = nullptr;

inline void* ensureRedCoinMat() {
    if (!tco_wl::resolveApi()) return nullptr;
    auto& api = tco_wl::g_api;
    if (!fn_Mat_set_color) fn_Mat_set_color = (void(*)(void*, UnityColor))il2cpp_res::resolveMethod("UnityEngine", "Material", "set_color", 1);

    void* mat = readGcHandle(g_redMatGc);
    if (isNativeValidUnityObject(mat)) return mat;
    freeGcHandle(&g_redMatGc);

    void* tex = readGcHandle(g_redTexGc);
    if (!isNativeValidUnityObject(tex)) {
        freeGcHandle(&g_redTexGc);
        void* texKlass  = findClassByName("UnityEngine", "Texture2D");
        void* byteKlass = findClassByName("System", "Byte");
        if (texKlass && byteKlass && api.Texture2D_ctor && api.ImageConversion_LoadImage &&
            fn_il2cpp_object_new && fn_il2cpp_array_new) {
            tex = fn_il2cpp_object_new(texKlass);
            if (tex) {
                api.Texture2D_ctor(tex, 2, 2, 4  , true, nullptr);
                void* bArr = fn_il2cpp_array_new(byteKlass, kAntiCoinJpgSize);
                if (bArr) {
                    memcpy(reinterpret_cast<uint8_t*>(bArr) + 0x20, kAntiCoinJpg, kAntiCoinJpgSize);
                    if (api.ImageConversion_LoadImage(tex, bArr, nullptr)) {
                        if (api.Texture_set_wrapMode) api.Texture_set_wrapMode(tex, 1  , nullptr);
                        if (api.Texture_set_filterMode) api.Texture_set_filterMode(tex, 2  , nullptr);
                        g_redTexGc = makeGcHandle(tex);
                    }
                }
            }
        }
    }

    void* matKlass = findClassByName("UnityEngine", "Material");
    if (!matKlass || !api.Shader_Find || !api.Material_ctor_shader || !fn_il2cpp_object_new || !fn_il2cpp_string_new) return nullptr;
    void* stdSh = api.Shader_Find(fn_il2cpp_string_new("Standard"), nullptr);
    if (!stdSh) stdSh = api.Shader_Find(fn_il2cpp_string_new("Mobile/Diffuse"), nullptr);
    if (!stdSh) return nullptr;

    mat = fn_il2cpp_object_new(matKlass);
    if (!mat) return nullptr;
    api.Material_ctor_shader(mat, stdSh, nullptr);
    void* tObj = readGcHandle(g_redTexGc);
    if (isNativeValidUnityObject(tObj) && api.Material_set_mainTexture) {
        api.Material_set_mainTexture(mat, tObj, nullptr);
        if (fn_Mat_set_color) fn_Mat_set_color(mat, { 1.0f, 1.0f, 1.0f, 1.0f });
    } else if (fn_Mat_set_color) {
        fn_Mat_set_color(mat, { 0.96f, 0.08f, 0.08f, 1.0f });
    }
    if (api.Material_SetFloat) {
        api.Material_SetFloat(mat, fn_il2cpp_string_new("_Metallic"), 0.42f, nullptr);
        api.Material_SetFloat(mat, fn_il2cpp_string_new("_Glossiness"), 0.78f, nullptr);
    }
    g_redMatGc = makeGcHandle(mat);
    return mat;
}

inline void resetOnRoomExit() {
    freeGcHandle(&g_lastRendGc);
    freeGcHandle(&g_origMatGc);
    g_isRedNow = false;
}

inline void updateCoinColor(void* coinGo, bool makeRed) {
    if (!coinGo || !isNativeValidUnityObject(coinGo)) return;
    if (!tco_wl::resolveApi()) return;
    auto& api = tco_wl::g_api;
    if (!api.GameObject_get_transform || !api.Renderer_set_sharedMaterial) return;

    void* ctf = api.GameObject_get_transform(coinGo, nullptr);
    if (!ctf || !isNativeValidUnityObject(ctf)) return;

    void* rendType = findTypeObject("UnityEngine", "Renderer");
    if (!rendType) return;

    void* rend = nullptr;
    if (api.Component_GetComponent) {
        rend = api.Component_GetComponent(ctf, rendType, nullptr);
    }
    if ((!rend || !isNativeValidUnityObject(rend)) && Component__GetComponentInChildren) {
        rend = Component__GetComponentInChildren(ctf, rendType);
    }
    if (!rend || !isNativeValidUnityObject(rend)) return;

    void* lastRend = readGcHandle(g_lastRendGc);
    if (lastRend != rend) {

        freeGcHandle(&g_lastRendGc);
        freeGcHandle(&g_origMatGc);
        g_lastRendGc = makeGcHandle(rend);
        if (Renderer__get_material) {
            void* origM = Renderer__get_material(rend);
            if (isNativeValidUnityObject(origM)) {
                g_origMatGc = makeGcHandle(origM);
            }
        }
        g_isRedNow = false;
    }

    if (makeRed) {
        if (!g_isRedNow) {
            void* redMat = ensureRedCoinMat();
            if (isNativeValidUnityObject(redMat)) {
                api.Renderer_set_sharedMaterial(rend, redMat, nullptr);
                g_isRedNow = true;
            }
        }
    } else {
        if (g_isRedNow) {
            void* origMat = readGcHandle(g_origMatGc);
            if (isNativeValidUnityObject(origMat)) {
                api.Renderer_set_sharedMaterial(rend, origMat, nullptr);
            }
            g_isRedNow = false;
        }
    }
}

}

#endif
