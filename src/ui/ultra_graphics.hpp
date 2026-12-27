#pragma once

#include "config.hpp"
#include <algorithm>
#include <chrono>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace ultra_graphics {

    struct Api {
        bool  (*isValidObj)(void* obj) = nullptr;
        void* (*findClass)(const char* ns, const char* name) = nullptr;
        void* (*findType)(const char* ns, const char* name) = nullptr;
        void* (*findShader)(const char* name) = nullptr;

        void* (*il2cppObjectNew)(void* klass) = nullptr;
        void* (*il2cppArrayNew)(void* klass, uintptr_t len) = nullptr;
        void* (*il2cppStringNew)(const char* s) = nullptr;

        uint32_t (*gcNew)(void* obj, bool pinned) = nullptr;
        void*    (*gcGet)(uint32_t handle) = nullptr;
        void     (*gcFree)(uint32_t handle) = nullptr;

        void* (*compGetGameObject)(void* comp) = nullptr;
        void* (*compGetTransform)(void* comp) = nullptr;
        void* (*compGetComponent)(void* comp, void* type) = nullptr;
        void* (*goAddComponent)(void* go, void* type) = nullptr;
        bool  (*behGetEnabled)(void* beh) = nullptr;
        void  (*behSetEnabled)(void* beh, bool en) = nullptr;

        Vector3 (*tfGetEuler)(void* tf) = nullptr;
        void    (*tfSetEuler)(void* tf, Vector3 e) = nullptr;

        void*       (*objFindObjectsOfType)(void* type, bool includeInactive) = nullptr;
        void        (*objSetHideFlags)(void* obj, int flags) = nullptr;
        std::string (*objGetNameStr)(void* obj) = nullptr;

        int   (*qsGetLevel)() = nullptr;
        void  (*qsSetLevel)(int idx, bool applyExpensive) = nullptr;
        void  (*qsSetShadows)(int val) = nullptr;
        void  (*qsSetAA)(int val) = nullptr;

        bool  (*camGetAllowHDR)(void* cam) = nullptr;
        void  (*camSetAllowHDR)(void* cam, bool v) = nullptr;
        void  (*camSetAllowMSAA)(void* cam, bool v) = nullptr;

        int   (*lightGetType)(void* l) = nullptr;
        void  (*lightGetColor)(void* l, float* outRgba4) = nullptr;
        void  (*lightSetColor)(void* l, float* rgba4) = nullptr;
        float (*lightGetIntensity)(void* l) = nullptr;
        void  (*lightSetIntensity)(void* l, float val) = nullptr;

        int   (*shaderPropToId)(void* monoStr) = nullptr;
        void* (*rendGetSharedMat)(void* rend) = nullptr;
        void* (*matGetShader)(void* mat) = nullptr;
        void  (*matSetShader)(void* mat, void* shader) = nullptr;
        bool  (*matHasProp)(void* mat, int propId) = nullptr;
        float (*matGetFloat)(void* mat, int propId) = nullptr;
        void  (*matSetFloat)(void* mat, int propId, float v) = nullptr;
        void  (*matSetTexture)(void* mat, int propId, void* tex) = nullptr;
        void  (*matGetColor)(void* mat, int propId, float* outRgba4) = nullptr;
        void  (*matSetColor)(void* mat, int propId, float* rgba4) = nullptr;
        void  (*matEnableKeyword)(void* mat, void* kwStr) = nullptr;
        void  (*matDisableKeyword)(void* mat, void* kwStr) = nullptr;
        bool  (*isMatManagedByBodyShader)(void* mat) = nullptr;
        bool  (*isExcludedBodyMatName)(const std::string& name) = nullptr;

        void  (*tex2dCtor4)(void* tex, int w, int h, int fmt, bool mip) = nullptr;
        void  (*tex2dSetPixels32)(void* tex, void* arr) = nullptr;
        void  (*tex2dApply)(void* tex, bool updateMips) = nullptr;
        void  (*texSetWrapMode)(void* tex, int mode) = nullptr;
        void  (*texSetFilterMode)(void* tex, int mode) = nullptr;

        bool  (*bloomCheckResources)(void* bloom) = nullptr;
        void  (*cclConvert)(void* ccl, void* tex2d, void* pathStr) = nullptr;
        bool  (*cclCheckResources)(void* ccl) = nullptr;
    };

    inline Api g_api{};

    struct SavedLight {
        uint32_t gc = 0;
        float origColor[4]{ 1.0f, 1.0f, 1.0f, 1.0f };
        float origIntensity = 1.0f;
        bool  changedEuler = false;
        Vector3 origEuler{ 0.0f, 0.0f, 0.0f };
    };

    struct SavedMat {
        uint32_t gc = 0;
        bool     swappedShader = false;
        uint32_t origShaderGc = 0;
        bool     enabledNormalKw = false;
        bool     hasColor = false;   float origColor[4]{ 1.0f, 1.0f, 1.0f, 1.0f };
        bool     hasMetal = false;   float origMetal = 0.0f;
        bool     hasSmooth = false;  float origSmooth = 0.0f;
        bool     hasShin = false;    float origShin = 0.0f;
        bool     hasRim = false;     float origRim = 0.0f;
        bool     hasGloss = false;   float origGloss = 0.0f;
        bool     isGarageRoad = false;
    };

    struct State {
        bool wasEnabled = false;
        int  origQualityLevel = 2;

        uint32_t shBlendGc = 0;
        uint32_t shBlurGc = 0;
        uint32_t shBrightGc = 0;
        uint32_t shLensGc = 0;
        uint32_t shLutGc = 0;
        uint32_t shStandardGc = 0;

        uint32_t lutTex2dGc = 0;
        uint32_t asphaltNormTexGc = 0;
        double   lastCacheTrySec = -10.0;

        uint32_t camGc = 0;
        bool     origHdr = false;

        uint32_t bloomGc = 0;
        bool     bloomWeAdded = false;
        bool     bloomOrigEnabled = false;

        uint32_t cclGc = 0;
        bool     cclWeAdded = false;
        bool     cclOrigEnabled = false;

        double   lastSceneScanSec = -10.0;

        bool propIdsCached = false;
        int  idMetallic = -1;
        int  idSmoothness = -1;
        int  idShininess = -1;
        int  idRimValue = -1;
        int  idGlossiness = -1;
        int  idBumpMap = -1;
        int  idBumpScale = -1;
        int  idColor = -1;
        int  idMode = -1;

        std::unordered_map<void*, SavedLight> lights;
        std::unordered_map<void*, SavedMat>   mats;
    };

    inline State g_state{};

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline float smoothstepf(float e0, float e1, float x) {
        float t = clampf((x - e0) / (e1 - e0), 0.0f, 1.0f);
        return t * t * (3.0f - 2.0f * t);
    }

    inline double nowSec() {
        using clock = std::chrono::steady_clock;
        return std::chrono::duration<double>(clock::now().time_since_epoch()).count();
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

    inline void freeGc(uint32_t& handle) {
        if (handle && g_api.gcFree) {
            g_api.gcFree(handle);
        }
        handle = 0;
    }

    inline bool apiReady() {
        return g_api.isValidObj && g_api.findClass && g_api.findType && g_api.findShader &&
               g_api.il2cppObjectNew && g_api.il2cppArrayNew && g_api.il2cppStringNew &&
               g_api.gcNew && g_api.gcGet && g_api.gcFree &&
               g_api.compGetGameObject && g_api.compGetTransform && g_api.compGetComponent &&
               g_api.goAddComponent && g_api.behGetEnabled && g_api.behSetEnabled &&
               g_api.objFindObjectsOfType && g_api.objSetHideFlags && g_api.objGetNameStr &&
               g_api.qsGetLevel && g_api.qsSetLevel && g_api.qsSetShadows && g_api.qsSetAA &&
               g_api.camGetAllowHDR && g_api.camSetAllowHDR && g_api.camSetAllowMSAA &&
               g_api.tex2dCtor4 && g_api.tex2dSetPixels32 && g_api.tex2dApply;
    }

    inline void cacheShaderSlot(uint32_t& slotGc, const char* name) {
        if (readGc(slotGc)) return;
        freeGc(slotGc);
        void* sh = g_api.findShader(name);
        if (sh && g_api.isValidObj(sh)) {
            if (g_api.objSetHideFlags) g_api.objSetHideFlags(sh, 52  );
            slotGc = makeGc(sh);
        }
    }

    inline void warmCache() {
        if (!apiReady()) return;
        if (readGc(g_state.shBlendGc) && readGc(g_state.shBlurGc) &&
            readGc(g_state.shBrightGc) && readGc(g_state.shLensGc) &&
            readGc(g_state.shLutGc) && readGc(g_state.shStandardGc)) {
            return;
        }
        double now = nowSec();
        if ((now - g_state.lastCacheTrySec) < 1.5) return;
        g_state.lastCacheTrySec = now;

        cacheShaderSlot(g_state.shBlendGc,    "Hidden/BlendForBloom");
        cacheShaderSlot(g_state.shBlurGc,     "Hidden/BlurAndFlares");
        cacheShaderSlot(g_state.shBrightGc,   "Hidden/BrightPassFilter2");
        cacheShaderSlot(g_state.shLensGc,     "Hidden/LensFlareCreate");
        cacheShaderSlot(g_state.shLutGc,      "Hidden/ColorCorrection3DLut");
        cacheShaderSlot(g_state.shStandardGc, "Standard");
    }

    inline void ensurePropIds() {
        if (g_state.propIdsCached || !g_api.shaderPropToId) return;
        auto pid = [](const char* name) -> int {
            void* s = g_api.il2cppStringNew(name);
            return s ? g_api.shaderPropToId(s) : -1;
        };
        g_state.idMetallic   = pid("_Metallic");
        g_state.idSmoothness = pid("_Smoothness");
        g_state.idShininess  = pid("_Shininess");
        g_state.idRimValue   = pid("_RimValue");
        g_state.idGlossiness = pid("_Glossiness");
        g_state.idBumpMap    = pid("_BumpMap");
        g_state.idBumpScale  = pid("_BumpScale");
        g_state.idColor      = pid("_Color");
        g_state.idMode       = pid("_Mode");
        g_state.propIdsCached = true;
    }

    inline void gradeFilmicColor(float& r, float& g, float& b) {
        auto acesCurve = [](float x) -> float {
            return (x * (2.51f * x + 0.03f)) / (x * (2.43f * x + 0.59f) + 0.14f);
        };
        constexpr float kExposure = 1.03f;
        const float whiteNorm = acesCurve(kExposure);

        auto toneChannel = [&](float c) -> float {
            float lin = powf(clampf(c, 0.0f, 1.0f), 2.2f);
            float expLin = lin * kExposure;
            float filmic = acesCurve(expLin) / whiteNorm;
            float blended = lin * 0.65f + filmic * 0.35f;
            return powf(clampf(blended, 0.0f, 1.0f), 1.0f / 2.2f);
        };

        r = toneChannel(r);
        g = toneChannel(g);
        b = toneChannel(b);

        float lum = 0.2126f * r + 0.7152f * g + 0.0722f * b;
        float shW = (1.0f - smoothstepf(0.0f, 0.40f, lum)) * smoothstepf(0.0f, 0.08f, lum);
        float hiW = smoothstepf(0.50f, 0.92f, lum) * (1.0f - smoothstepf(0.92f, 1.0f, lum));
        r = clampf(r - 0.004f * shW + 0.004f * hiW, 0.0f, 1.0f);
        g = clampf(g + 0.002f * hiW, 0.0f, 1.0f);
        b = clampf(b + 0.007f * shW - 0.003f * hiW, 0.0f, 1.0f);

        float maxC = std::max(r, std::max(g, b));
        float minC = std::min(r, std::min(g, b));
        float sat = (maxC > 1e-4f) ? ((maxC - minC) / maxC) : 0.0f;
        float avg = (r + g + b) * (1.0f / 3.0f);
        float vibAmt = 0.06f * (1.0f - sat * 0.65f);
        r = clampf(avg + (r - avg) * (1.0f + vibAmt), 0.0f, 1.0f);
        g = clampf(avg + (g - avg) * (1.0f + vibAmt), 0.0f, 1.0f);
        b = clampf(avg + (b - avg) * (1.0f + vibAmt), 0.0f, 1.0f);

        auto sCurve = [](float c) -> float {
            return clampf(c + 0.020f * sinf(c * 6.2831853f - 3.14159265f), 0.0f, 1.0f);
        };
        r = sCurve(r);
        g = sCurve(g);
        b = sCurve(b);
    }

    template <typename PixelFillFn>
    inline void* buildProceduralTexture2D(uint32_t& slotGc, int w, int h, int wrapMode, int filterMode, PixelFillFn fillFn) {
        if (void* existing = readGc(slotGc)) return existing;
        freeGc(slotGc);

        void* texKlass = g_api.findClass("UnityEngine", "Texture2D");
        void* col32Klass = g_api.findClass("UnityEngine", "Color32");
        if (!texKlass || !col32Klass) return nullptr;

        void* tex = g_api.il2cppObjectNew(texKlass);
        if (!tex) return nullptr;
        g_api.tex2dCtor4(tex, w, h, 4  , false);
        if (g_api.objSetHideFlags) g_api.objSetHideFlags(tex, 52  );

        void* arr = g_api.il2cppArrayNew(col32Klass, (uintptr_t)(w * h));
        if (!arr) return nullptr;

        uint8_t* px = reinterpret_cast<uint8_t*>(reinterpret_cast<uintptr_t>(arr) + 0x20);
        fillFn(px, w, h);

        g_api.tex2dSetPixels32(tex, arr);
        g_api.tex2dApply(tex, false);
        if (g_api.texSetWrapMode) g_api.texSetWrapMode(tex, wrapMode);
        if (g_api.texSetFilterMode) g_api.texSetFilterMode(tex, filterMode);

        slotGc = makeGc(tex);
        return readGc(slotGc);
    }

    inline void* ensureLutTexture2D() {
        return buildProceduralTexture2D(g_state.lutTex2dGc, 256, 16, 1  , 1  ,
            [](uint8_t* px, int W, int H) {

                for (int y = 0; y < H; ++y) {
                    int gIdx = (H - 1) - y;
                    for (int x = 0; x < W; ++x) {
                        float r = (float)(x & 15) / 15.0f;
                        float g = (float)gIdx / 15.0f;
                        float b = (float)(x >> 4) / 15.0f;
                        gradeFilmicColor(r, g, b);
                        size_t idx = (size_t)(y * W + x) * 4;
                        px[idx + 0] = (uint8_t)lroundf(clampf(r * 255.0f, 0.0f, 255.0f));
                        px[idx + 1] = (uint8_t)lroundf(clampf(g * 255.0f, 0.0f, 255.0f));
                        px[idx + 2] = (uint8_t)lroundf(clampf(b * 255.0f, 0.0f, 255.0f));
                        px[idx + 3] = 255;
                    }
                }
            }
        );
    }

    inline void* ensureAsphaltNormalTex() {
        return buildProceduralTexture2D(g_state.asphaltNormTexGc, 256, 256, 0  , 2  ,
            [](uint8_t* px, int W, int H) {
                auto hash2 = [](int x, int y) -> float {
                    uint32_t h = (uint32_t)((x & 255) * 374761393u + (y & 255) * 668265263u);
                    h = (h ^ (h >> 13)) * 1274126177u;
                    return (float)((h ^ (h >> 16)) & 0xFFFFu) / 65535.0f;
                };
                auto heightAt = [&](int x, int y) -> float {
                    float u = (float)(x & 255) * (6.2831853f / 256.0f);
                    float v = (float)(y & 255) * (6.2831853f / 256.0f);
                    float wave = 0.25f * sinf(u * 3.0f + cosf(v * 2.0f)) * cosf(v * 3.0f - sinf(u * 2.0f));
                    float med = 0.35f * (hash2(x >> 1, y >> 1) - 0.5f);
                    float fine = 0.55f * (hash2(x, y) - 0.5f);
                    return wave + med + fine;
                };
                constexpr float kStrength = 0.75f;
                for (int y = 0; y < H; ++y) {
                    for (int x = 0; x < W; ++x) {
                        float dx = (heightAt(x + 1, y) - heightAt(x - 1, y)) * kStrength;
                        float dy = (heightAt(x, y + 1) - heightAt(x, y - 1)) * kStrength;
                        float nx = -dx;
                        float ny = -dy;
                        float nz = 1.0f;
                        float invL = 1.0f / sqrtf(nx * nx + ny * ny + nz * nz);
                        size_t idx = (size_t)(y * W + x) * 4;
                        px[idx + 0] = (uint8_t)lroundf(clampf((nx * invL * 0.5f + 0.5f) * 255.0f, 0.0f, 255.0f));
                        px[idx + 1] = (uint8_t)lroundf(clampf((ny * invL * 0.5f + 0.5f) * 255.0f, 0.0f, 255.0f));
                        px[idx + 2] = (uint8_t)lroundf(clampf((nz * invL * 0.5f + 0.5f) * 255.0f, 0.0f, 255.0f));
                        px[idx + 3] = 255;
                    }
                }
            }
        );
    }

    inline void* getOrAddCameraEffect(void* camTf, void* camGo, const char* ns, const char* clsName,
                                      uint32_t& slotGc, bool& outWeAdded, bool& outOrigEnabled) {
        if (void* existing = readGc(slotGc)) return existing;
        freeGc(slotGc);

        void* typeObj = g_api.findType(ns, clsName);
        if (!typeObj) return nullptr;

        void* comp = g_api.compGetComponent(camTf, typeObj);
        if (comp && g_api.isValidObj(comp)) {
            outWeAdded = false;
            outOrigEnabled = g_api.behGetEnabled(comp);
        } else {
            comp = g_api.goAddComponent(camGo, typeObj);
            if (!comp || !g_api.isValidObj(comp)) return nullptr;
            outWeAdded = true;
            outOrigEnabled = false;
        }
        slotGc = makeGc(comp);
        return readGc(slotGc);
    }

    inline void pruneDeadSceneEntries() {
        for (auto it = g_state.lights.begin(); it != g_state.lights.end(); ) {
            if (!readGc(it->second.gc)) {
                freeGc(it->second.gc);
                it = g_state.lights.erase(it);
            } else {
                ++it;
            }
        }
        for (auto it = g_state.mats.begin(); it != g_state.mats.end(); ) {
            if (!readGc(it->second.gc)) {
                freeGc(it->second.origShaderGc);
                freeGc(it->second.gc);
                it = g_state.mats.erase(it);
            } else {
                ++it;
            }
        }
    }

    inline void applyCameraPostFX(void* mainCam, bool enable) {
        if (!mainCam || !g_api.isValidObj(mainCam)) return;

        void* prevCam = readGc(g_state.camGc);
        if (prevCam != mainCam) {
            freeGc(g_state.camGc);
            freeGc(g_state.bloomGc);
            freeGc(g_state.cclGc);
            g_state.bloomWeAdded = false; g_state.bloomOrigEnabled = false;
            g_state.cclWeAdded = false;   g_state.cclOrigEnabled = false;

            pruneDeadSceneEntries();
            g_state.lastSceneScanSec = -10.0;

            g_state.camGc = makeGc(mainCam);
            g_state.origHdr = g_api.camGetAllowHDR(mainCam);
        }

        if (!enable) {
            g_api.camSetAllowHDR(mainCam, g_state.origHdr);
            void* camTf = g_api.compGetTransform(mainCam);
            auto disableEffect = [&](uint32_t& slotGc, bool weAdded, bool origEnabled, const char* clsName) {
                void* comp = readGc(slotGc);
                if (!comp && camTf && g_api.isValidObj(camTf)) {
                    if (void* t = g_api.findType("UnityStandardAssets.ImageEffects", clsName)) {
                        comp = g_api.compGetComponent(camTf, t);
                    }
                }
                if (comp && g_api.isValidObj(comp)) {
                    g_api.behSetEnabled(comp, weAdded ? false : origEnabled);
                }
                freeGc(slotGc);
            };
            disableEffect(g_state.bloomGc, g_state.bloomWeAdded, g_state.bloomOrigEnabled, "Bloom");
            disableEffect(g_state.cclGc, g_state.cclWeAdded, g_state.cclOrigEnabled, "ColorCorrectionLookup");
            return;
        }

        warmCache();

        g_api.camSetAllowHDR(mainCam, true);
        g_api.camSetAllowMSAA(mainCam, true);

        void* camGo = g_api.compGetGameObject(mainCam);
        void* camTf = g_api.compGetTransform(mainCam);
        if (!camGo || !g_api.isValidObj(camGo) || !camTf || !g_api.isValidObj(camTf)) return;

        void* shBlend  = readGc(g_state.shBlendGc);
        void* shBlur   = readGc(g_state.shBlurGc);
        void* shBright = readGc(g_state.shBrightGc);
        void* shLens   = readGc(g_state.shLensGc);
        if (shBlend && shBlur && shBright && shLens) {
            void* bloom = getOrAddCameraEffect(
                camTf, camGo, "UnityStandardAssets.ImageEffects", "Bloom",
                g_state.bloomGc, g_state.bloomWeAdded, g_state.bloomOrigEnabled
            );
            if (bloom) {
                uintptr_t bp = reinterpret_cast<uintptr_t>(bloom);
                *reinterpret_cast<int32_t*>(bp + 0x30) = 0;
                *reinterpret_cast<int32_t*>(bp + 0x34) = 0;
                *reinterpret_cast<int32_t*>(bp + 0x38) = 1;
                *reinterpret_cast<float*>(bp + 0x40)   = 2.25f;
                *reinterpret_cast<int32_t*>(bp + 0x44) = 1;
                *reinterpret_cast<float*>(bp + 0x48)   = 0.28f;
                *reinterpret_cast<float*>(bp + 0x4C)   = 0.92f;
                float* threshCol = reinterpret_cast<float*>(bp + 0x50);
                threshCol[0] = 1.00f; threshCol[1] = 1.00f; threshCol[2] = 1.00f; threshCol[3] = 1.00f;
                *reinterpret_cast<int32_t*>(bp + 0x60) = 3;
                *reinterpret_cast<int32_t*>(bp + 0x64) = 2;
                *reinterpret_cast<int32_t*>(bp + 0x6C) = 0;
                *reinterpret_cast<float*>(bp + 0x74)   = 0.00f;
                *reinterpret_cast<void**>(bp + 0xC8)   = shLens;
                *reinterpret_cast<void**>(bp + 0xD8)   = shBlend;
                *reinterpret_cast<void**>(bp + 0xE8)   = shBlur;
                *reinterpret_cast<void**>(bp + 0xF8)   = shBright;

                bool bloomSupported = *reinterpret_cast<bool*>(bp + 0x22);
                if (!bloomSupported && g_api.bloomCheckResources) {
                    g_api.bloomCheckResources(bloom);
                }
                g_api.behSetEnabled(bloom, true);
            }
        }

        void* shLut = readGc(g_state.shLutGc);
        void* lutTex = shLut ? ensureLutTexture2D() : nullptr;
        if (shLut && lutTex && g_api.cclConvert) {
            void* ccl = getOrAddCameraEffect(
                camTf, camGo, "UnityStandardAssets.ImageEffects", "ColorCorrectionLookup",
                g_state.cclGc, g_state.cclWeAdded, g_state.cclOrigEnabled
            );
            if (ccl) {
                uintptr_t cp = reinterpret_cast<uintptr_t>(ccl);
                *reinterpret_cast<void**>(cp + 0x30) = shLut;
                void* lut3d = *reinterpret_cast<void**>(cp + 0x40);
                if (!g_api.isValidObj(lut3d)) {
                    void* pathStr = g_api.il2cppStringNew("UltraFilmicLUT");
                    if (pathStr) g_api.cclConvert(ccl, lutTex, pathStr);
                }
                bool cclSupported = *reinterpret_cast<bool*>(cp + 0x22);
                if (!cclSupported && g_api.cclCheckResources) {
                    g_api.cclCheckResources(ccl);
                }
                g_api.behSetEnabled(ccl, true);
            }
        }
    }

    inline void applySceneLights() {
        if (!g_api.lightGetType || !g_api.lightGetColor || !g_api.lightSetColor ||
            !g_api.lightGetIntensity || !g_api.lightSetIntensity) {
            return;
        }
        void* lightType = g_api.findType("UnityEngine", "Light");
        if (!lightType) return;
        void* arr = g_api.objFindObjectsOfType(lightType, false);
        if (!arr || reinterpret_cast<uintptr_t>(arr) < 0x10000) return;

        int32_t len = *reinterpret_cast<int32_t*>(reinterpret_cast<uintptr_t>(arr) + 0x18);
        if (len <= 0 || len > 512) return;
        void** items = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(arr) + 0x20);

        for (int i = 0; i < len; ++i) {
            void* l = items[i];
            if (!l || !g_api.isValidObj(l)) continue;
            if (g_api.lightGetType(l) != 1  ) continue;

            auto it = g_state.lights.find(l);
            if (it == g_state.lights.end()) {
                SavedLight sl{};
                sl.gc = makeGc(l);
                if (!sl.gc) continue;
                g_api.lightGetColor(l, sl.origColor);
                sl.origIntensity = g_api.lightGetIntensity(l);
                if (g_api.tfGetEuler && g_api.tfSetEuler) {
                    void* ltf = g_api.compGetTransform(l);
                    if (ltf && g_api.isValidObj(ltf)) {
                        Vector3 e = g_api.tfGetEuler(ltf);
                        if (e.x > 52.0f && e.x < 89.0f) {
                            sl.changedEuler = true;
                            sl.origEuler = e;
                        }
                    }
                }
                it = g_state.lights.emplace(l, sl).first;
            }

            const SavedLight& sl = it->second;
            float newCol[4] = {
                sl.origColor[0] + (1.00f - sl.origColor[0]) * 0.15f,
                sl.origColor[1] + (0.98f - sl.origColor[1]) * 0.15f,
                sl.origColor[2] + (0.94f - sl.origColor[2]) * 0.15f,
                sl.origColor[3]
            };
            float newInt = clampf(sl.origIntensity * 1.15f, 0.85f, 1.40f);
            g_api.lightSetColor(l, newCol);
            g_api.lightSetIntensity(l, newInt);

            if (sl.changedEuler && g_api.tfSetEuler) {
                void* ltf = g_api.compGetTransform(l);
                if (ltf && g_api.isValidObj(ltf)) {
                    g_api.tfSetEuler(ltf, { 35.0f, sl.origEuler.y, sl.origEuler.z });
                }
            }
        }
    }

    inline void restoreSceneLights() {
        if (g_api.lightSetColor && g_api.lightSetIntensity) {
            for (auto& kv : g_state.lights) {
                void* l = readGc(kv.second.gc);
                if (l) {
                    g_api.lightSetColor(l, kv.second.origColor);
                    g_api.lightSetIntensity(l, kv.second.origIntensity);
                    if (kv.second.changedEuler && g_api.tfSetEuler) {
                        void* ltf = g_api.compGetTransform(l);
                        if (ltf && g_api.isValidObj(ltf)) {
                            g_api.tfSetEuler(ltf, kv.second.origEuler);
                        }
                    }
                }
                freeGc(kv.second.gc);
            }
        } else {
            for (auto& kv : g_state.lights) freeGc(kv.second.gc);
        }
        g_state.lights.clear();
    }

    inline std::string toLowerAscii(const std::string& in) {
        std::string out = in;
        for (char& c : out) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        return out;
    }

    inline bool containsAnyToken(const std::string& hay, const char* const* tokens, size_t count) {
        for (size_t i = 0; i < count; ++i) {
            if (hay.find(tokens[i]) != std::string::npos) return true;
        }
        return false;
    }

    inline bool isExcludedWorldMaterial(const std::string& lowerMat, const std::string& lowerRend) {
        static const char* const kSkip[] = {
            "shadow", "glass", "window", "steklo", "flame", "neon", "smoke",
            "light", "lamp", "fara", "headlight", "brake", "turn", "plate", "nomer",
            "tire", "wheel", "transparent", "cutout", "decal", "billboard",
            "grass", "leaf", "leaves", "bush", "foliage", "tree", "bark",
            "terrain", "particle", "sky", "water", "river", "ui", "font", "sprite",
            "wgr_", "wst_", "og_"
        };
        return containsAnyToken(lowerMat, kSkip, sizeof(kSkip) / sizeof(kSkip[0])) ||
               containsAnyToken(lowerRend, kSkip, sizeof(kSkip) / sizeof(kSkip[0]));
    }

    inline bool isRoadOrGroundMaterial(const std::string& lowerMat, const std::string& lowerRend) {
        static const char* const kRoad[] = {
            "road", "asphalt", "asfalt", "floor", "ground", "track", "street",
            "beton", "pave", "plaza", "arena", "sand", "ice", "tile",
            "curb", "parking", "bridge", "runway", "dorog", "pol"
        };
        return containsAnyToken(lowerMat, kRoad, sizeof(kRoad) / sizeof(kRoad[0])) ||
               containsAnyToken(lowerRend, kRoad, sizeof(kRoad) / sizeof(kRoad[0]));
    }

    inline void applyWorldAndCarMaterials() {
        if (!g_api.rendGetSharedMat || !g_api.matGetShader || !g_api.matHasProp ||
            !g_api.matGetFloat || !g_api.matSetFloat) {
            return;
        }
        ensurePropIds();
        if (!g_state.propIdsCached) return;

        void* rendType = g_api.findType("UnityEngine", "Renderer");
        if (!rendType) return;
        void* arr = g_api.objFindObjectsOfType(rendType, false);
        if (!arr || reinterpret_cast<uintptr_t>(arr) < 0x10000) return;

        int32_t len = *reinterpret_cast<int32_t*>(reinterpret_cast<uintptr_t>(arr) + 0x18);
        if (len <= 0) return;
        int scanCount = std::min<int>(len, 1024);
        void** items = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(arr) + 0x20);

        void* shStandard = readGc(g_state.shStandardGc);
        void* normTex = (!opt_snow_colosseum && shStandard) ? ensureAsphaltNormalTex() : nullptr;

        for (int i = 0; i < scanCount; ++i) {
            void* r = items[i];
            if (!r || !g_api.isValidObj(r)) continue;
            void* mat = g_api.rendGetSharedMat(r);
            if (!mat || !g_api.isValidObj(mat)) continue;
            if (g_state.mats.find(mat) != g_state.mats.end()) continue;
            if (g_api.isMatManagedByBodyShader && g_api.isMatManagedByBodyShader(mat)) continue;

            std::string matName = g_api.objGetNameStr(mat);
            if (g_api.isExcludedBodyMatName && g_api.isExcludedBodyMatName(matName)) continue;

            std::string lowerMat = toLowerAscii(matName);
            std::string lowerRend = toLowerAscii(g_api.objGetNameStr(r));
            if (isExcludedWorldMaterial(lowerMat, lowerRend)) continue;

            void* sh = g_api.matGetShader(mat);
            if (!sh || !g_api.isValidObj(sh)) continue;
            std::string shName = g_api.objGetNameStr(sh);

            if (shName == "THS/PrioraShader") {
                SavedMat sm{};
                if (g_state.idMetallic != -1 && g_api.matHasProp(mat, g_state.idMetallic)) {
                    sm.hasMetal = true;
                    sm.origMetal = g_api.matGetFloat(mat, g_state.idMetallic);
                }
                if (g_state.idSmoothness != -1 && g_api.matHasProp(mat, g_state.idSmoothness)) {
                    sm.hasSmooth = true;
                    sm.origSmooth = g_api.matGetFloat(mat, g_state.idSmoothness);
                }
                if (g_state.idShininess != -1 && g_api.matHasProp(mat, g_state.idShininess)) {
                    sm.hasShin = true;
                    sm.origShin = g_api.matGetFloat(mat, g_state.idShininess);
                }
                if (g_state.idRimValue != -1 && g_api.matHasProp(mat, g_state.idRimValue)) {
                    sm.hasRim = true;
                    sm.origRim = g_api.matGetFloat(mat, g_state.idRimValue);
                }
                if (!sm.hasMetal && !sm.hasSmooth && !sm.hasShin && !sm.hasRim) continue;

                sm.gc = makeGc(mat);
                if (!sm.gc) continue;
                g_state.mats.emplace(mat, sm);

                if (sm.hasSmooth) g_api.matSetFloat(mat, g_state.idSmoothness, std::max(sm.origSmooth, 0.96f));
                if (sm.hasMetal)  g_api.matSetFloat(mat, g_state.idMetallic, clampf(sm.origMetal + 0.20f, 0.24f, 0.62f));
                if (sm.hasShin)   g_api.matSetFloat(mat, g_state.idShininess, std::max(sm.origShin, 0.62f));
                if (sm.hasRim)    g_api.matSetFloat(mat, g_state.idRimValue, std::max(sm.origRim, 0.68f));
            } else if (shName == "Standard") {
                SavedMat sm{};
                if (g_state.idGlossiness != -1 && g_api.matHasProp(mat, g_state.idGlossiness)) {
                    sm.hasGloss = true;
                    sm.origGloss = g_api.matGetFloat(mat, g_state.idGlossiness);
                }
                if (!sm.hasGloss || sm.origGloss <= 0.25f) continue;

                if (g_state.idMetallic != -1 && g_api.matHasProp(mat, g_state.idMetallic)) {
                    sm.hasMetal = true;
                    sm.origMetal = g_api.matGetFloat(mat, g_state.idMetallic);
                }
                sm.gc = makeGc(mat);
                if (!sm.gc) continue;
                g_state.mats.emplace(mat, sm);

                g_api.matSetFloat(mat, g_state.idGlossiness, std::min(0.92f, sm.origGloss + 0.20f));
                if (sm.hasMetal) g_api.matSetFloat(mat, g_state.idMetallic, std::min(0.75f, sm.origMetal + 0.14f));
            } else if (shName == "Mobile/Specular") {
                if (g_state.idShininess == -1 || !g_api.matHasProp(mat, g_state.idShininess)) continue;
                SavedMat sm{};
                sm.hasShin = true;
                sm.origShin = g_api.matGetFloat(mat, g_state.idShininess);
                sm.gc = makeGc(mat);
                if (!sm.gc) continue;
                g_state.mats.emplace(mat, sm);

                g_api.matSetFloat(mat, g_state.idShininess, clampf(sm.origShin * 0.55f, 0.04f, 0.22f));
            } else if (!opt_snow_colosseum && shStandard && g_api.matSetShader &&
                       (shName == "Mobile/Diffuse" || shName == "Legacy Shaders/Diffuse" ||
                        shName == "Mobile/VertexLit" || shName == "Legacy Shaders/VertexLit")) {
                SavedMat sm{};
                sm.swappedShader = true;
                sm.origShaderGc = makeGc(sh);
                sm.gc = makeGc(mat);
                if (!sm.gc || !sm.origShaderGc) {
                    freeGc(sm.origShaderGc);
                    freeGc(sm.gc);
                    continue;
                }
                bool hadColor = (g_state.idColor != -1 && g_api.matHasProp(mat, g_state.idColor) && g_api.matGetColor);
                if (hadColor) {
                    sm.hasColor = true;
                    g_api.matGetColor(mat, g_state.idColor, sm.origColor);
                }

                bool isRoad = isRoadOrGroundMaterial(lowerMat, lowerRend);
                g_api.matSetShader(mat, shStandard);
                if (g_state.idMode != -1 && g_api.matHasProp(mat, g_state.idMode)) {
                    g_api.matSetFloat(mat, g_state.idMode, 0.0f  );
                }
                if (!hadColor && g_state.idColor != -1 && g_api.matSetColor) {
                    float white[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
                    g_api.matSetColor(mat, g_state.idColor, white);
                }

                if (isRoad) {
                    const bool isGarageSurf = (lowerMat.find("garage_") != std::string::npos);
                    sm.isGarageRoad = isGarageSurf;
                    const bool isWinterGarageSurf = (opt_rro_winter_garages || opt_rro_old_garages) && isGarageSurf;
                    if (g_state.idGlossiness != -1) g_api.matSetFloat(mat, g_state.idGlossiness, isWinterGarageSurf ? 0.24f : 0.52f);
                    if (g_state.idMetallic != -1)   g_api.matSetFloat(mat, g_state.idMetallic,   isWinterGarageSurf ? 0.02f : 0.08f);
                    if (normTex && g_api.matSetTexture && g_api.matEnableKeyword && g_state.idBumpMap != -1) {
                        g_api.matSetTexture(mat, g_state.idBumpMap, normTex);
                        if (g_state.idBumpScale != -1) g_api.matSetFloat(mat, g_state.idBumpScale, isWinterGarageSurf ? 0.18f : 0.30f);
                        if (void* kw = g_api.il2cppStringNew("_NORMALMAP")) {
                            g_api.matEnableKeyword(mat, kw);
                            sm.enabledNormalKw = true;
                        }
                    }
                } else {
                    if (g_state.idGlossiness != -1) g_api.matSetFloat(mat, g_state.idGlossiness, 0.22f);
                    if (g_state.idMetallic != -1)   g_api.matSetFloat(mat, g_state.idMetallic, 0.04f);
                }

                g_state.mats.emplace(mat, sm);
            }
        }
    }

    inline void restoreCarMaterials() {
        for (auto& kv : g_state.mats) {
            void* mat = readGc(kv.second.gc);
            if (mat && !(g_api.isMatManagedByBodyShader && g_api.isMatManagedByBodyShader(mat))) {
                const SavedMat& sm = kv.second;
                if (sm.swappedShader) {
                    if (sm.enabledNormalKw && g_api.matDisableKeyword) {
                        if (void* kw = g_api.il2cppStringNew("_NORMALMAP")) {
                            g_api.matDisableKeyword(mat, kw);
                        }
                    }
                    if (void* origSh = readGc(sm.origShaderGc)) {
                        if (g_api.matSetShader) g_api.matSetShader(mat, origSh);
                    }
                    if (sm.hasColor && g_state.idColor != -1 && g_api.matSetColor) {
                        float col[4] = { sm.origColor[0], sm.origColor[1], sm.origColor[2], sm.origColor[3] };
                        g_api.matSetColor(mat, g_state.idColor, col);
                    }
                } else if (g_api.matSetFloat) {
                    if (sm.hasMetal && g_state.idMetallic != -1)     g_api.matSetFloat(mat, g_state.idMetallic, sm.origMetal);
                    if (sm.hasSmooth && g_state.idSmoothness != -1)  g_api.matSetFloat(mat, g_state.idSmoothness, sm.origSmooth);
                    if (sm.hasShin && g_state.idShininess != -1)     g_api.matSetFloat(mat, g_state.idShininess, sm.origShin);
                    if (sm.hasRim && g_state.idRimValue != -1)       g_api.matSetFloat(mat, g_state.idRimValue, sm.origRim);
                    if (sm.hasGloss && g_state.idGlossiness != -1)   g_api.matSetFloat(mat, g_state.idGlossiness, sm.origGloss);
                }
            }
            freeGc(kv.second.origShaderGc);
            freeGc(kv.second.gc);
        }
        g_state.mats.clear();
    }

    inline void refreshWinterGarageRoadGloss(bool winterOn) {
        if (!g_state.wasEnabled || !g_api.matSetFloat) return;
        for (auto& kv : g_state.mats) {
            const SavedMat& sm = kv.second;
            if (!sm.swappedShader || !sm.isGarageRoad) continue;
            void* mat = readGc(sm.gc);
            if (!mat) continue;
            if (g_state.idGlossiness != -1) g_api.matSetFloat(mat, g_state.idGlossiness, winterOn ? 0.24f : 0.52f);
            if (g_state.idMetallic != -1)   g_api.matSetFloat(mat, g_state.idMetallic,   winterOn ? 0.02f : 0.08f);
            if (sm.enabledNormalKw && g_state.idBumpScale != -1) {
                g_api.matSetFloat(mat, g_state.idBumpScale, winterOn ? 0.18f : 0.30f);
            }
        }
    }

    inline void tick(void* mainCam) {
        if (!opt_ultra_graphics && !g_state.wasEnabled) return;
        if (!apiReady()) return;

        bool enable = opt_ultra_graphics;

        if (enable) {
            if (!g_state.wasEnabled) {
                g_state.origQualityLevel = g_api.qsGetLevel();
                g_api.qsSetLevel(2, true);
                g_api.qsSetShadows(2  );
                g_api.qsSetAA(4  );
                g_state.wasEnabled = true;
                g_state.lastSceneScanSec = -10.0;
            }

            applyCameraPostFX(mainCam, true);

            double now = nowSec();
            if ((now - g_state.lastSceneScanSec) >= 2.0) {
                g_state.lastSceneScanSec = now;
                g_api.qsSetShadows(2  );
                g_api.qsSetAA(4  );
                applySceneLights();
                applyWorldAndCarMaterials();
            }
        } else if (g_state.wasEnabled) {
            g_state.wasEnabled = false;
            applyCameraPostFX(mainCam, false);
            restoreSceneLights();
            restoreCarMaterials();

            g_api.qsSetLevel(g_state.origQualityLevel, true);
            g_api.qsSetShadows(0  );
        }
    }

    inline void renderVignette() {
        if (!opt_ultra_graphics) return;
        ImGuiIO& io = ImGui::GetIO();
        float sw = io.DisplaySize.x;
        float sh = io.DisplaySize.y;
        if (sw <= 1.0f || sh <= 1.0f) return;

        ImDrawList* dl = ImGui::GetBackgroundDrawList();
        if (!dl) return;

        float edgeW = sw * 0.08f;
        float edgeH = sh * 0.08f;
        constexpr ImU32 cDark = IM_COL32(4, 6, 10, 28);
        constexpr ImU32 cZero = IM_COL32(4, 6, 10, 0);

        dl->AddRectFilledMultiColor(ImVec2(0.0f, 0.0f),       ImVec2(sw, edgeH), cDark, cDark, cZero, cZero);
        dl->AddRectFilledMultiColor(ImVec2(0.0f, sh - edgeH), ImVec2(sw, sh),    cZero, cZero, cDark, cDark);
        dl->AddRectFilledMultiColor(ImVec2(0.0f, 0.0f),       ImVec2(edgeW, sh), cDark, cZero, cZero, cDark);
        dl->AddRectFilledMultiColor(ImVec2(sw - edgeW, 0.0f), ImVec2(sw, sh),    cZero, cDark, cDark, cZero);
    }

}
