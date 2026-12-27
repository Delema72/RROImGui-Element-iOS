#pragma once

#include "../ios_compat.hpp"
#include "../il2cpp_resolver.hpp"
#include <sys/stat.h>
#include <unistd.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <chrono>
#include <string>
#include <vector>
#include <deque>
#include <unordered_map>
#include <unordered_set>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <utility>

#ifndef STBI_INCLUDE_STB_IMAGE_H
#include "stb_image.h"
#endif



namespace car_skin_previews {

    constexpr int      kPreviewW        = 480;
    constexpr int      kPreviewH        = 300;
    constexpr size_t   kMaxGlTextures   = 72;
    constexpr int      kWorkerCount     = 3;
    constexpr uint64_t kRetryDelayMs    = 15000ULL;

    constexpr int   kStudioLayer     = 31;
    constexpr int   kStudioLayerMask = (1 << kStudioLayer);
    constexpr float kStudioAnchorX   = 0.0f;
    constexpr float kStudioAnchorY   = -450.0f;
    constexpr float kStudioAnchorZ   = 0.0f;

    struct PreviewVec3   { float x, y, z; };
    struct PreviewQuat   { float x, y, z, w; };
    struct PreviewColor  { float r, g, b, a; };
    struct PreviewRect   { float x, y, width, height; };
    struct PreviewBounds { float cx, cy, cz, ex, ey, ez; };

    struct PreviewRequest {
        std::string      key;
        std::string      prefabName;
        int              skinIdx = 0;
        bool             applyModStance = true;
        bool             isModCar = false;
        CustomCarModelId modKind = CUSTOM_CAR_NONE;
        int              modPaintMode = 0;
    };

    struct PendingGlUpload {
        std::string          key;
        int                  w = 0;
        int                  h = 0;
        std::vector<uint8_t> rgba;
    };

    struct GlPreviewEntry {
        void*       texId = nullptr;
        ImTextureID imTex = nullptr;
        int         w = 0;
        int         h = 0;
        uint64_t    lastUsedFrame = 0;
    };

    struct StudioApi {
        bool inited = false;

        void (*Camera_set_nearClipPlane)(void* cam, float v) = nullptr;
        void (*Camera_set_farClipPlane)(void* cam, float v) = nullptr;
        void (*Camera_set_fieldOfView)(void* cam, float v) = nullptr;
        void (*Camera_set_aspect)(void* cam, float v) = nullptr;
        void (*Camera_set_cullingMask)(void* cam, int mask) = nullptr;
        void (*Camera_set_backgroundColor_Injected)(void* cam, PreviewColor* c) = nullptr;
        void (*Camera_set_clearFlags)(void* cam, int flags) = nullptr;
        void (*Camera_set_targetTexture)(void* cam, void* rt) = nullptr;
        void (*Camera_Render)(void* cam) = nullptr;
        void (*Camera_set_allowHDR)(void* cam, bool v) = nullptr;
        void (*Camera_set_allowMSAA)(void* cam, bool v) = nullptr;

        void  (*RenderTexture_ctor3)(void* rt, int w, int h, int depth) = nullptr;
        bool  (*RenderTexture_Create)(void* rt) = nullptr;
        void* (*RenderTexture_get_active)() = nullptr;
        void  (*RenderTexture_set_active)(void* rt) = nullptr;

        void  (*Texture2D_ctor4)(void* tex, int w, int h, int fmt, bool mipChain) = nullptr;
        void  (*Texture2D_ReadPixelsImpl_Injected)(void* tex, PreviewRect* src, int destX, int destY, bool recalcMips) = nullptr;
        void  (*Texture2D_Apply)(void* tex, bool updateMipmaps) = nullptr;
        void* (*Texture2D_GetPixels32)(void* tex) = nullptr;

        void  (*GameObject_ctor1)(void* go, void* nameStr) = nullptr;
        void* (*GameObject_AddComponent)(void* go, void* type) = nullptr;
        void  (*GameObject_SetActive)(void* go, bool v) = nullptr;
        void  (*GameObject_set_layer)(void* go, int layer) = nullptr;
        void* (*GameObject_get_transform)(void* go) = nullptr;
        void* (*GameObject_GetComponentInChildren)(void* go, void* type, bool includeInactive) = nullptr;
        void* (*GameObject_GetComponentsInternal)(void* go, void* type, bool useSearchTypeAsArrayReturnType,
                                                  bool recursive, bool includeInactive, bool reverse, void* resultList) = nullptr;

        void* (*Component_get_gameObject)(void* comp) = nullptr;
        void  (*Behaviour_set_enabled)(void* beh, bool v) = nullptr;

        void  (*Renderer_get_bounds_Injected)(void* rend, PreviewBounds* outBounds) = nullptr;
        bool  (*Renderer_get_enabled)(void* rend) = nullptr;

        void  (*Light_set_color_Injected)(void* light, PreviewColor* c) = nullptr;
        void  (*Light_set_intensity)(void* light, float v) = nullptr;
        void  (*Light_set_cullingMask)(void* light, int mask) = nullptr;

        void  (*Rigidbody_set_useGravity)(void* rb, bool v) = nullptr;
        void  (*Rigidbody_set_isKinematic)(void* rb, bool v) = nullptr;
        void  (*Rigidbody_set_constraints)(void* rb, int c) = nullptr;

        void  (*Transform_set_position_Injected)(void* tf, PreviewVec3* pos) = nullptr;
        void  (*Transform_set_rotation_Injected)(void* tf, PreviewQuat* rot) = nullptr;
        void  (*Transform_get_localRotation_Injected)(void* tf, PreviewQuat* outRot) = nullptr;
        void  (*Transform_set_localRotation_Injected)(void* tf, PreviewQuat* rot) = nullptr;
        void  (*Transform_Internal_LookAt_Injected)(void* tf, PreviewVec3* worldPos, PreviewVec3* worldUp) = nullptr;
        void  (*Transform_SetParent)(void* tf, void* parent, bool worldPositionStays) = nullptr;
        int   (*Transform_get_childCount)(void* tf) = nullptr;
        void* (*Transform_GetChild)(void* tf, int idx) = nullptr;

        void  (*Object_DestroyImmediate)(void* obj) = nullptr;
        void  (*Object_DontDestroyOnLoad)(void* obj) = nullptr;
        void* (*Object_Instantiate_parent)(void* orig, void* parent, bool instantiateInWorldSpace) = nullptr;
        void* (*Resources_Load)(void* pathStr) = nullptr;
    };

    inline StudioApi g_api;

    inline uint32_t g_inactiveRootGoGc = 0;
    inline uint32_t g_camGoGc          = 0;
    inline uint32_t g_camCompGc        = 0;
    inline uint32_t g_keyLightGoGc     = 0;
    inline uint32_t g_keyLightCompGc   = 0;
    inline uint32_t g_fillLightGoGc    = 0;
    inline uint32_t g_fillLightCompGc  = 0;
    inline uint32_t g_rimLightGoGc     = 0;
    inline uint32_t g_rimLightCompGc   = 0;
    inline uint32_t g_studioRtGc       = 0;
    inline uint32_t g_readbackTexGc    = 0;

    inline std::mutex                                   g_queueMutex;
    inline std::condition_variable                      g_fetchCv;
    inline std::once_flag                               g_workersOnce;
    inline std::mutex                                   g_stbiMutex;

    inline std::deque<PreviewRequest>                   g_fetchQueue;
    inline std::unordered_set<std::string>              g_queuedKeys;
    inline std::unordered_set<std::string>              g_inFlightKeys;
    inline std::unordered_map<std::string, uint64_t>    g_failedUntilMs;

    inline std::deque<PreviewRequest>                   g_unityFallbackQueue;
    inline std::unordered_set<std::string>              g_unityFallbackKeys;
    inline std::atomic<bool>                            g_hasUnityFallback{false};

    inline std::deque<PendingGlUpload>                  g_pendingUploads;
    inline std::atomic<int>                             g_pendingCount{0};

    inline std::unordered_map<std::string, GlPreviewEntry> g_glCache;
    inline uint64_t                                        g_glFrameCounter = 0;

    inline uint64_t nowMs() {
        return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
    }

    inline void updatePendingCountLocked() {
        g_pendingCount.store(
            static_cast<int>(g_queuedKeys.size() + g_inFlightKeys.size() + g_unityFallbackQueue.size()),
            std::memory_order_relaxed
        );
    }

    inline std::string sanitizeKeyPart(const std::string& raw) {
        std::string out;
        out.reserve(raw.size());
        for (char c : raw) {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') || c == '_' || c == '-') {
                out.push_back(c);
            } else if (c == ' ' || c == '/') {
                out.push_back('_');
            }
        }
        if (out.empty()) out = "car";
        return out;
    }

    inline std::string makeKey(const std::string& prefabName, int skinIdx) {
        int sIdx = (skinIdx < 0) ? 0 : skinIdx;
        return "c_" + sanitizeKeyPart(prefabName) + "_s" + std::to_string(sIdx);
    }

    inline std::string makeModKey(CustomCarModelId modKind, int paintMode) {
        int pm = (paintMode < 0) ? 0 : paintMode;
        std::string key = "mod_" + std::to_string(static_cast<int>(modKind)) + "_p" + std::to_string(pm);
        if (modKind == CUSTOM_CAR_AZIMUT) {
            key += (opt_azimut_black_roof ? "_br1" : "_br0");
        } else if (modKind == CUSTOM_CAR_M3) {
            key += "_v5";
        } else if (modKind == CUSTOM_CAR_ROSSA) {
            key += "_v7";
        } else if (modKind == CUSTOM_CAR_R33) {
            key += "_v3";
        } else if (modKind == CUSTOM_CAR_CHARGER) {
            key += "_v2";
        } else if (modKind == CUSTOM_CAR_S1000RR) {
            key += "_v1";
        } else if (modKind == CUSTOM_CAR_PEELP50) {
            key += "_v1";
        } else if (modKind == CUSTOM_CAR_VAZ2115 || modKind == CUSTOM_CAR_VAZ2115_SPORT) {
            key += "_v1";
        } else if (modKind == CUSTOM_CAR_C219 || modKind == CUSTOM_CAR_PARTA || modKind == CUSTOM_CAR_KALINA) {
            key += "_v1";
        } else if (modKind == CUSTOM_CAR_X7 || modKind == CUSTOM_CAR_GLS600) {
            key += "_v2";
        } else if (modKind == CUSTOM_CAR_GRANTA_FL) {
            key += "_v3";
        } else if (modKind == CUSTOM_CAR_R35_LE || modKind == CUSTOM_CAR_M2) {
            key += "_v4";
        }
        return key;
    }

    inline std::string getCacheDir() {
        static std::mutex s_dirMutex;
        static std::string s_dir;
        std::lock_guard<std::mutex> lk(s_dirMutex);
        if (!s_dir.empty()) return s_dir;
        std::string filesDir = std::string(RRO_GetCacheDir());
        mkdir(filesDir.c_str(), 0755);
        std::string dir = filesDir + "/element_previews_v2";
        mkdir(dir.c_str(), 0755);
        s_dir = dir;
        return s_dir;
    }

    inline std::string getCachePath(const std::string& key) {
        return getCacheDir() + "/" + key + ".jpg";
    }

    inline bool isValidJpegBytes(const std::vector<uint8_t>& buf) {
        return buf.size() >= 64 && buf[0] == 0xFF && buf[1] == 0xD8 && buf[2] == 0xFF;
    }

    inline bool loadRawJpgFromDisk(const std::string& key, std::vector<uint8_t>& outJpg) {
        std::string path = getCachePath(key);
        FILE* fp = fopen(path.c_str(), "rb");
        if (!fp) return false;
        if (fseek(fp, 0, SEEK_END) != 0) {
            fclose(fp);
            return false;
        }
        long sz = ftell(fp);
        if (sz < 64 || sz > 2L * 1024L * 1024L) {
            fclose(fp);
            unlink(path.c_str());
            return false;
        }
        rewind(fp);
        outJpg.resize(static_cast<size_t>(sz));
        size_t got = fread(outJpg.data(), 1, static_cast<size_t>(sz), fp);
        fclose(fp);
        if (got != static_cast<size_t>(sz) || !isValidJpegBytes(outJpg)) {
            outJpg.clear();
            unlink(path.c_str());
            return false;
        }
        return true;
    }

    inline bool saveRawJpgToDisk(const std::string& key, const std::vector<uint8_t>& jpg) {
        if (!isValidJpegBytes(jpg)) return false;
        std::string path = getCachePath(key);
        std::string tmpPath = path + ".tmp";
        FILE* fp = fopen(tmpPath.c_str(), "wb");
        if (!fp) return false;
        size_t written = fwrite(jpg.data(), 1, jpg.size(), fp);
        int flushOk = fflush(fp);
        fclose(fp);
        if (written != jpg.size() || flushOk != 0) {
            unlink(tmpPath.c_str());
            return false;
        }
        unlink(path.c_str());
        if (rename(tmpPath.c_str(), path.c_str()) != 0) {
            unlink(tmpPath.c_str());
            return false;
        }
        return true;
    }

    inline void deleteDiskCache(const std::string& key) {
        std::string path = getCachePath(key);
        unlink(path.c_str());
    }

    inline bool decodeJpegToRgba(const std::vector<uint8_t>& jpg, std::vector<uint8_t>& outRgba, int& outW, int& outH) {
        if (!isValidJpegBytes(jpg)) return false;
        int w = 0, h = 0, ch = 0;
        stbi_uc* pixels = nullptr;
        {
            std::lock_guard<std::mutex> lk(g_stbiMutex);
            pixels = stbi_load_from_memory(jpg.data(), static_cast<int>(jpg.size()), &w, &h, &ch, 4);
        }
        if (!pixels || w <= 0 || h <= 0 || w > 1024 || h > 1024) {
            if (pixels) stbi_image_free(pixels);
            return false;
        }
        size_t totalBytes = static_cast<size_t>(w) * static_cast<size_t>(h) * 4u;
        outRgba.assign(pixels, pixels + totalBytes);
        stbi_image_free(pixels);
        outW = w;
        outH = h;
        return true;
    }

#if defined(__ANDROID__)
    inline bool downloadJpgViaJni(JNIEnv* env, const std::string& urlStr, std::vector<uint8_t>& outRaw, int& outHttpCode) {
        outHttpCode = 0;
        if (!env || urlStr.empty()) return false;
        if (env->ExceptionCheck()) env->ExceptionClear();

        bool ok = false;
        jclass urlCls    = env->FindClass(OBF_STR("java/net/URL"));
        jclass connCls   = env->FindClass(OBF_STR("java/net/HttpURLConnection"));
        jclass streamCls = env->FindClass(OBF_STR("java/io/InputStream"));
        if (!urlCls || !connCls || !streamCls) {
            if (env->ExceptionCheck()) env->ExceptionClear();
            if (urlCls) env->DeleteLocalRef(urlCls);
            if (connCls) env->DeleteLocalRef(connCls);
            if (streamCls) env->DeleteLocalRef(streamCls);
            return false;
        }

        jmethodID midUrlCtor    = env->GetMethodID(urlCls, "<init>", "(Ljava/lang/String;)V");
        jmethodID midOpenConn   = env->GetMethodID(urlCls, "openConnection", "()Ljava/net/URLConnection;");
        jmethodID midConnTO     = env->GetMethodID(connCls, "setConnectTimeout", "(I)V");
        jmethodID midReadTO     = env->GetMethodID(connCls, "setReadTimeout", "(I)V");
        jmethodID midRedirects  = env->GetMethodID(connCls, "setInstanceFollowRedirects", "(Z)V");
        jmethodID midReqMethod  = env->GetMethodID(connCls, "setRequestMethod", "(Ljava/lang/String;)V");
        jmethodID midReqProp    = env->GetMethodID(connCls, "setRequestProperty", "(Ljava/lang/String;Ljava/lang/String;)V");
        jmethodID midRespCode   = env->GetMethodID(connCls, "getResponseCode", "()I");
        jmethodID midContentLen = env->GetMethodID(connCls, "getContentLength", "()I");
        jmethodID midGetStream  = env->GetMethodID(connCls, "getInputStream", "()Ljava/io/InputStream;");
        jmethodID midDisconnect = env->GetMethodID(connCls, "disconnect", "()V");
        jmethodID midRead       = env->GetMethodID(streamCls, "read", "([B)I");
        jmethodID midClose      = env->GetMethodID(streamCls, "close", "()V");

        if (!midUrlCtor || !midOpenConn || !midConnTO || !midReadTO || !midRedirects ||
            !midReqMethod || !midReqProp || !midRespCode || !midContentLen ||
            !midGetStream || !midDisconnect || !midRead || !midClose) {
            if (env->ExceptionCheck()) env->ExceptionClear();
            env->DeleteLocalRef(urlCls);
            env->DeleteLocalRef(connCls);
            env->DeleteLocalRef(streamCls);
            return false;
        }

        jstring jUrl     = env->NewStringUTF(urlStr.c_str());
        jstring jGet     = env->NewStringUTF("GET");
        jstring jUaKey   = env->NewStringUTF("User-Agent");
        jstring jUaVal   = env->NewStringUTF("ElementRRO/1.0");
        jobject urlObj   = env->NewObject(urlCls, midUrlCtor, jUrl);
        jobject connObj  = (urlObj && !env->ExceptionCheck()) ? env->CallObjectMethod(urlObj, midOpenConn) : nullptr;
        jobject inStream = nullptr;
        jbyteArray jBuf  = nullptr;

        if (connObj && !env->ExceptionCheck() && env->IsInstanceOf(connObj, connCls)) {
            env->CallVoidMethod(connObj, midConnTO, 4500);
            env->CallVoidMethod(connObj, midReadTO, 8000);
            env->CallVoidMethod(connObj, midRedirects, JNI_TRUE);
            env->CallVoidMethod(connObj, midReqMethod, jGet);
            env->CallVoidMethod(connObj, midReqProp, jUaKey, jUaVal);

            jint code = env->CallIntMethod(connObj, midRespCode);
            if (!env->ExceptionCheck()) {
                outHttpCode = static_cast<int>(code);
            }
            if (!env->ExceptionCheck() && code == 200) {
                jint totalLen = env->CallIntMethod(connObj, midContentLen);
                inStream = env->CallObjectMethod(connObj, midGetStream);
                if (inStream && !env->ExceptionCheck()) {
                    const jsize chunkCap = 16384;
                    jBuf = env->NewByteArray(chunkCap);
                    if (jBuf) {
                        outRaw.clear();
                        if (totalLen > 0 && totalLen < 2 * 1024 * 1024) {
                            outRaw.reserve(static_cast<size_t>(totalLen));
                        }
                        std::vector<uint8_t> tmpChunk(static_cast<size_t>(chunkCap));
                        bool streamErr = false;
                        while (true) {
                            jint n = env->CallIntMethod(inStream, midRead, jBuf);
                            if (env->ExceptionCheck()) {
                                env->ExceptionClear();
                                streamErr = true;
                                break;
                            }
                            if (n <= 0) break;
                            if (outRaw.size() + static_cast<size_t>(n) > 2ULL * 1024ULL * 1024ULL) {
                                streamErr = true;
                                break;
                            }
                            env->GetByteArrayRegion(jBuf, 0, n, reinterpret_cast<jbyte*>(tmpChunk.data()));
                            outRaw.insert(outRaw.end(), tmpChunk.begin(), tmpChunk.begin() + static_cast<size_t>(n));
                        }
                        if (!streamErr && isValidJpegBytes(outRaw)) {
                            ok = true;
                        }
                    }
                }
            }
            if (env->ExceptionCheck()) env->ExceptionClear();
            if (inStream) {
                env->CallVoidMethod(inStream, midClose);
                if (env->ExceptionCheck()) env->ExceptionClear();
                env->DeleteLocalRef(inStream);
            }
            env->CallVoidMethod(connObj, midDisconnect);
            if (env->ExceptionCheck()) env->ExceptionClear();
        } else if (env->ExceptionCheck()) {
            env->ExceptionClear();
        }

        if (jBuf)    env->DeleteLocalRef(jBuf);
        if (connObj) env->DeleteLocalRef(connObj);
        if (urlObj)  env->DeleteLocalRef(urlObj);
        if (jUaVal)  env->DeleteLocalRef(jUaVal);
        if (jUaKey)  env->DeleteLocalRef(jUaKey);
        if (jGet)    env->DeleteLocalRef(jGet);
        if (jUrl)    env->DeleteLocalRef(jUrl);
        env->DeleteLocalRef(streamCls);
        env->DeleteLocalRef(connCls);
        env->DeleteLocalRef(urlCls);

        if (!ok) outRaw.clear();
        return ok;
    }
#endif

    inline void workerLoop() {
        while (true) {
            PreviewRequest req;
            {
                std::unique_lock<std::mutex> lk(g_queueMutex);
                g_fetchCv.wait(lk, [] { return !g_fetchQueue.empty(); });
                req = std::move(g_fetchQueue.front());
                g_fetchQueue.pop_front();
                g_queuedKeys.erase(req.key);
                g_inFlightKeys.insert(req.key);
                updatePendingCountLocked();
            }

            std::vector<uint8_t> jpg;
            std::vector<uint8_t> rgba;
            int w = 0, h = 0;
            bool decodedOk = false;
            bool all404 = false;

            if (loadRawJpgFromDisk(req.key, jpg)) {
                decodedOk = decodeJpegToRgba(jpg, rgba, w, h);
                if (!decodedOk) {
                    deleteDiskCache(req.key);
                    jpg.clear();
                }
            }

            if (!decodedOk) {
                const std::string filePart = req.key + ".jpg";
                const std::string urls[5] = {
                    std::string(OBF_STR("https://elementmod.ru/previews/")) + filePart,
                    std::string(OBF_STR("http://87.120.166.16/previews/")) + filePart,
                    std::string(OBF_STR("http://87.120.166.232/models/")) + filePart,
                    std::string(OBF_STR("http://primeworlds.ru/models/")) + filePart,
                    std::string(OBF_STR("https://primeworlds.ru:8443/models/")) + filePart
                };
                int saw404 = 0;
                int attempts = 0;
                for (const std::string& url : urls) {
                    attempts++;
                    jpg.clear();
                    int httpCode = 0;
                    if (RRO_HttpGetBytes(url, jpg, httpCode)) {
                        if (decodeJpegToRgba(jpg, rgba, w, h)) {
                            saveRawJpgToDisk(req.key, jpg);
                            decodedOk = true;
                            break;
                        }
                    } else if (httpCode == 404) {
                        saw404++;
                    }
                }
                if (!decodedOk && saw404 > 0 && saw404 == attempts) {
                    all404 = true;
                }
            }

            {
                std::lock_guard<std::mutex> lk(g_queueMutex);
                g_inFlightKeys.erase(req.key);

                if (decodedOk) {
                    g_failedUntilMs.erase(req.key);
                    if (g_pendingUploads.size() < 96) {
                        PendingGlUpload up;
                        up.key  = req.key;
                        up.w    = w;
                        up.h    = h;
                        up.rgba = std::move(rgba);
                        g_pendingUploads.push_back(std::move(up));
                    }
                } else if (all404 && !req.isModCar) {
                    if (g_unityFallbackKeys.find(req.key) == g_unityFallbackKeys.end() &&
                        g_unityFallbackQueue.size() < 24) {
                        g_unityFallbackKeys.insert(req.key);
                        g_unityFallbackQueue.push_back(std::move(req));
                        g_hasUnityFallback.store(true, std::memory_order_release);
                    }
                } else {
                    g_failedUntilMs[req.key] = nowMs() + kRetryDelayMs;
                }
                updatePendingCountLocked();
            }
        }
    }

    inline void ensureWorkersStarted() {
        std::call_once(g_workersOnce, []() {
            for (int i = 0; i < kWorkerCount; ++i) {
                std::thread(workerLoop).detach();
            }
        });
    }

    inline bool initApi() {
        if (g_api.inited) return true;
        initAuraGcHelpers();
        if (!fn_il2cpp_gchandle_new || !fn_il2cpp_gchandle_get_target ||
            !fn_il2cpp_string_new || !fn_il2cpp_object_new ||
            !fn_il2cpp_object_get_class || !fn_il2cpp_class_get_method_from_name ||
            !fn_il2cpp_runtime_invoke) {
            return false;
        }

        g_api.Camera_set_nearClipPlane           = (void (*)(void*, float))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_nearClipPlane", 1);
        g_api.Camera_set_farClipPlane            = (void (*)(void*, float))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_farClipPlane", 1);
        g_api.Camera_set_fieldOfView             = (void (*)(void*, float))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_fieldOfView", 1);
        g_api.Camera_set_aspect                  = (void (*)(void*, float))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_aspect", 1);
        g_api.Camera_set_cullingMask             = (void (*)(void*, int))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_cullingMask", 1);
        g_api.Camera_set_backgroundColor_Injected= (void (*)(void*, PreviewColor*))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_backgroundColor_Injected", 1);
        g_api.Camera_set_clearFlags              = (void (*)(void*, int))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_clearFlags", 1);
        g_api.Camera_set_targetTexture           = (void (*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_targetTexture", 1);
        g_api.Camera_Render                      = (void (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "Camera", "Render", 0);
        g_api.Camera_set_allowHDR                = (void (*)(void*, bool))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_allowHDR", 1);
        g_api.Camera_set_allowMSAA               = (void (*)(void*, bool))il2cpp_res::resolveMethod("UnityEngine", "Camera", "set_allowMSAA", 1);

        g_api.RenderTexture_ctor3                = (void (*)(void*, int, int, int))il2cpp_res::resolveMethodSig("UnityEngine", "RenderTexture", ".ctor", 3, "Int32,System.Int32,System.Int32");
        g_api.RenderTexture_Create               = (bool (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "RenderTexture", "Create", 0);
        g_api.RenderTexture_get_active           = (void* (*)())il2cpp_res::resolveMethod("UnityEngine", "RenderTexture", "get_active", 0);
        g_api.RenderTexture_set_active           = (void (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "RenderTexture", "set_active", 1);

        g_api.Texture2D_ctor4                    = (void (*)(void*, int, int, int, bool))il2cpp_res::resolveMethodSig("UnityEngine", "Texture2D", ".ctor", 4, "Int32,System.Int32,UnityEngine.TextureFormat,System.Boolean");
        g_api.Texture2D_ReadPixelsImpl_Injected  = (void (*)(void*, PreviewRect*, int, int, bool))il2cpp_res::resolveMethod("UnityEngine", "Texture2D", "ReadPixelsImpl_Injected", 4);
        g_api.Texture2D_Apply                    = (void (*)(void*, bool))il2cpp_res::resolveMethodSig("UnityEngine", "Texture2D", "Apply", 1, "Boolean");
        g_api.Texture2D_GetPixels32              = (void* (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "Texture2D", "GetPixels32", 0);

        g_api.GameObject_ctor1                   = (void (*)(void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "GameObject", ".ctor", 1, "String");
        g_api.GameObject_AddComponent            = (void* (*)(void*, void*))il2cpp_res::resolveMethodSig("UnityEngine", "GameObject", "AddComponent", 1, "Type");
        g_api.GameObject_SetActive               = (void (*)(void*, bool))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "SetActive", 1);
        g_api.GameObject_set_layer               = (void (*)(void*, int))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "set_layer", 1);
        g_api.GameObject_get_transform           = (void* (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "get_transform", 0);
        g_api.GameObject_GetComponentInChildren  = (void* (*)(void*, void*, bool))il2cpp_res::resolveMethodSig("UnityEngine", "GameObject", "GetComponentInChildren", 2, "Type,System.Boolean");
        g_api.GameObject_GetComponentsInternal   = (void* (*)(void*, void*, bool, bool, bool, bool, void*))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "GetComponentsInternal", 6);

        g_api.Component_get_gameObject           = (void* (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "Component", "get_gameObject", 0);
        g_api.Behaviour_set_enabled              = (void (*)(void*, bool))il2cpp_res::resolveMethod("UnityEngine", "Behaviour", "set_enabled", 1);

        g_api.Renderer_get_bounds_Injected       = (void (*)(void*, PreviewBounds*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "get_bounds_Injected", 1);
        g_api.Renderer_get_enabled               = (bool (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "get_enabled", 0);

        g_api.Light_set_color_Injected           = (void (*)(void*, PreviewColor*))il2cpp_res::resolveMethod("UnityEngine", "Light", "set_color_Injected", 1);
        g_api.Light_set_intensity                = (void (*)(void*, float))il2cpp_res::resolveMethod("UnityEngine", "Light", "set_intensity", 1);
        g_api.Light_set_cullingMask              = (void (*)(void*, int))il2cpp_res::resolveMethod("UnityEngine", "Light", "set_cullingMask", 1);

        g_api.Rigidbody_set_useGravity           = (void (*)(void*, bool))il2cpp_res::resolveMethod("UnityEngine", "Rigidbody", "set_useGravity", 1);
        g_api.Rigidbody_set_isKinematic          = (void (*)(void*, bool))il2cpp_res::resolveMethod("UnityEngine", "Rigidbody", "set_isKinematic", 1);
        g_api.Rigidbody_set_constraints          = (void (*)(void*, int))il2cpp_res::resolveMethod("UnityEngine", "Rigidbody", "set_constraints", 1);

        g_api.Transform_set_position_Injected      = (void (*)(void*, PreviewVec3*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_position_Injected", 1);
        g_api.Transform_set_rotation_Injected      = (void (*)(void*, PreviewQuat*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_rotation_Injected", 1);
        g_api.Transform_get_localRotation_Injected = (void (*)(void*, PreviewQuat*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "get_localRotation_Injected", 1);
        g_api.Transform_set_localRotation_Injected = (void (*)(void*, PreviewQuat*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "set_localRotation_Injected", 1);
        g_api.Transform_Internal_LookAt_Injected   = (void (*)(void*, PreviewVec3*, PreviewVec3*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "Internal_LookAt_Injected", 2);
        g_api.Transform_SetParent                  = (void (*)(void*, void*, bool))il2cpp_res::resolveMethodSig("UnityEngine", "Transform", "SetParent", 2, "Transform,System.Boolean");
        g_api.Transform_get_childCount             = (int (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "get_childCount", 0);
        g_api.Transform_GetChild                   = (void* (*)(void*, int))il2cpp_res::resolveMethod("UnityEngine", "Transform", "GetChild", 1);

        g_api.Object_DestroyImmediate              = (void (*)(void*))il2cpp_res::resolveMethodSig("UnityEngine", "Object", "DestroyImmediate", 1, "Object");
        g_api.Object_DontDestroyOnLoad             = (void (*)(void*))il2cpp_res::resolveMethod("UnityEngine", "Object", "DontDestroyOnLoad", 1);
        g_api.Object_Instantiate_parent            = (void* (*)(void*, void*, bool))il2cpp_res::resolveMethodSig("UnityEngine", "Object", "Instantiate", 3, "Object,UnityEngine.Transform,System.Boolean");
        g_api.Resources_Load                       = (void* (*)(void*))il2cpp_res::resolveMethodSig("UnityEngine", "Resources", "Load", 1, "String");

        g_api.inited = (g_api.Camera_Render && g_api.Camera_set_targetTexture &&
                        g_api.RenderTexture_ctor3 && g_api.RenderTexture_Create &&
                        g_api.Texture2D_ctor4 && g_api.Texture2D_ReadPixelsImpl_Injected &&
                        g_api.Texture2D_GetPixels32 && g_api.GameObject_ctor1 &&
                        g_api.GameObject_AddComponent && g_api.GameObject_SetActive &&
                        g_api.GameObject_set_layer && g_api.GameObject_get_transform &&
                        g_api.GameObject_GetComponentsInternal &&
                        g_api.Object_DestroyImmediate && g_api.Object_Instantiate_parent &&
                        g_api.Resources_Load);
        return g_api.inited;
    }

    inline void setLayerRecursive(void* tf, int layer, int depth = 0) {
        if (!tf || !isNativeValidUnityObject(tf) || depth > 16) return;
        if (g_api.Component_get_gameObject && g_api.GameObject_set_layer) {
            void* go = g_api.Component_get_gameObject(tf);
            if (go && isNativeValidUnityObject(go)) {
                g_api.GameObject_set_layer(go, layer);
            }
        }
        if (g_api.Transform_get_childCount && g_api.Transform_GetChild) {
            int cnt = g_api.Transform_get_childCount(tf);
            if (cnt > 0 && cnt <= 256) {
                for (int i = 0; i < cnt; ++i) {
                    void* ch = g_api.Transform_GetChild(tf, i);
                    if (ch) setLayerRecursive(ch, layer, depth + 1);
                }
            }
        }
    }

    inline void destroyComponentsOfType(void* go, void* typeObj) {
        if (!go || !typeObj || !g_api.GameObject_GetComponentsInternal || !g_api.Object_DestroyImmediate) return;
        void* arr = g_api.GameObject_GetComponentsInternal(go, typeObj, true, true, true, false, nullptr);
        if (!arr || !isValidPtr((uintptr_t)arr)) return;
        int len = 0;
        if (KittyMemory::memRead(&len, reinterpret_cast<void*>((uintptr_t)arr + 0x18), sizeof(int)) != KittyMemory::SUCCESS) return;
        if (len <= 0 || len > 512) return;
        for (int i = 0; i < len; ++i) {
            void* comp = nullptr;
            KittyMemory::memRead(&comp, reinterpret_cast<void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*));
            if (comp && isNativeValidUnityObject(comp)) {
                g_api.Object_DestroyImmediate(comp);
            }
        }
    }

    inline void freezeRigidbodies(void* go) {
        void* rbType = findTypeObject("UnityEngine", "Rigidbody");
        if (!go || !rbType || !g_api.GameObject_GetComponentsInternal) return;
        void* arr = g_api.GameObject_GetComponentsInternal(go, rbType, true, true, true, false, nullptr);
        if (!arr || !isValidPtr((uintptr_t)arr)) return;
        int len = 0;
        if (KittyMemory::memRead(&len, reinterpret_cast<void*>((uintptr_t)arr + 0x18), sizeof(int)) != KittyMemory::SUCCESS) return;
        if (len <= 0 || len > 128) return;
        for (int i = 0; i < len; ++i) {
            void* rb = nullptr;
            KittyMemory::memRead(&rb, reinterpret_cast<void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*));
            if (rb && isNativeValidUnityObject(rb)) {
                if (g_api.Rigidbody_set_useGravity)  g_api.Rigidbody_set_useGravity(rb, false);
                if (g_api.Rigidbody_set_isKinematic) g_api.Rigidbody_set_isKinematic(rb, true);
                if (g_api.Rigidbody_set_constraints) g_api.Rigidbody_set_constraints(rb, 126);
            }
        }
    }

    inline bool safeInvokeMethod(void* klass, const char* name, int argCount, void* instance, void** params) {
        if (!klass || !name || !fn_il2cpp_class_get_method_from_name || !fn_il2cpp_runtime_invoke) return false;
        const void* method = fn_il2cpp_class_get_method_from_name(klass, name, argCount);
        if (!method) return false;
        void* exc = nullptr;
        fn_il2cpp_runtime_invoke(method, instance, params, &exc);
        return (exc == nullptr);
    }

    inline void* safeInvokeReturn(void* klass, const char* name, int argCount, void* instance, void** params) {
        if (!klass || !name || !fn_il2cpp_class_get_method_from_name || !fn_il2cpp_runtime_invoke) return nullptr;
        const void* method = fn_il2cpp_class_get_method_from_name(klass, name, argCount);
        if (!method) return nullptr;
        void* exc = nullptr;
        void* res = fn_il2cpp_runtime_invoke(method, instance, params, &exc);
        if (exc != nullptr) return nullptr;
        return res;
    }

    inline void stripUnsafeMonoBehaviours(void* cloneGo) {
        if (!cloneGo || !isNativeValidUnityObject(cloneGo)) return;
        static const char* const kOrderedUnsafeTypes[] = {
            "PhotonView", "LerpCar", "AudioSource", "Camera",
            "MobileCarController", "MobileArrowCarController", "WheelCarController",
            "AxisCarController", "PhotonCarConroller", "CarController",
            "SoundController", "BrakeLights", "DashBoard", "SteeringWheel",
            "Drivetrain", "CarDynamics"
        };
        for (const char* tName : kOrderedUnsafeTypes) {
            const char* ns = (std::strcmp(tName, "AudioSource") == 0 || std::strcmp(tName, "Camera") == 0) ? "UnityEngine" : "";
            if (void* tp = findTypeObject(ns, tName)) {
                destroyComponentsOfType(cloneGo, tp);
            }
        }
        void* mbType = findTypeObject("UnityEngine", "MonoBehaviour");
        if (!mbType || !g_api.GameObject_GetComponentsInternal || !g_api.Object_DestroyImmediate) return;
        void* carSkinKlass = findClassByName("", "CarSkin");
        void* axlesKlass   = findClassByName("", "Axles");
        void* wheelKlass   = findClassByName("", "Wheel");
        void* platesKlass  = findClassByName("", "Plates");
        void* arr = g_api.GameObject_GetComponentsInternal(cloneGo, mbType, true, true, true, false, nullptr);
        if (!arr || !isValidPtr((uintptr_t)arr)) return;
        int len = 0;
        if (KittyMemory::memRead(&len, reinterpret_cast<void*>((uintptr_t)arr + 0x18), sizeof(int)) != KittyMemory::SUCCESS) return;
        if (len <= 0 || len > 1024) return;
        for (int i = len - 1; i >= 0; --i) {
            void* mb = nullptr;
            KittyMemory::memRead(&mb, reinterpret_cast<void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*));
            if (!mb || !isNativeValidUnityObject(mb)) continue;
            void* kl = fn_il2cpp_object_get_class ? fn_il2cpp_object_get_class(mb) : nullptr;
            if (kl && (kl == carSkinKlass || kl == axlesKlass || kl == wheelKlass || kl == platesKlass)) {
                if (g_api.Behaviour_set_enabled) g_api.Behaviour_set_enabled(mb, false);
            } else {
                g_api.Object_DestroyImmediate(mb);
            }
        }
    }

    inline bool createStudioLight(const char* name, float r, float g, float b, float intensity,
                                  uint32_t* outGoGc, uint32_t* outCompGc) {
        void* goKlass   = findClassByName("UnityEngine", "GameObject");
        void* lightType = findTypeObject("UnityEngine", "Light");
        if (!goKlass || !lightType) return false;
        void* go = fn_il2cpp_object_new(goKlass);
        if (!go) return false;
        g_api.GameObject_ctor1(go, fn_il2cpp_string_new(name));
        if (g_api.Object_DontDestroyOnLoad) g_api.Object_DontDestroyOnLoad(go);
        if (g_api.GameObject_set_layer)     g_api.GameObject_set_layer(go, kStudioLayer);
        void* lt = g_api.GameObject_AddComponent(go, lightType);
        if (!lt || !isNativeValidUnityObject(lt)) {
            g_api.Object_DestroyImmediate(go);
            return false;
        }
        if (g_api.Light_set_cullingMask)    g_api.Light_set_cullingMask(lt, kStudioLayerMask);
        if (g_api.Light_set_intensity)      g_api.Light_set_intensity(lt, intensity);
        if (g_api.Light_set_color_Injected) {
            PreviewColor col{ r, g, b, 1.0f };
            g_api.Light_set_color_Injected(lt, &col);
        }
        if (g_api.Behaviour_set_enabled)    g_api.Behaviour_set_enabled(lt, false);
        *outGoGc   = makeGcHandle(go);
        *outCompGc = makeGcHandle(lt);
        return (*outGoGc != 0 && *outCompGc != 0);
    }

    inline bool ensureStudioRig() {
        if (!initApi()) return false;
        void* goKlass    = findClassByName("UnityEngine", "GameObject");
        void* camType    = findTypeObject("UnityEngine", "Camera");
        void* rtKlass    = findClassByName("UnityEngine", "RenderTexture");
        void* tex2dKlass = findClassByName("UnityEngine", "Texture2D");
        if (!goKlass || !camType || !rtKlass || !tex2dKlass) return false;

        void* rootGo = readGcHandle(g_inactiveRootGoGc);
        if (!rootGo) {
            freeGcHandle(&g_inactiveRootGoGc);
            rootGo = fn_il2cpp_object_new(goKlass);
            if (!rootGo) return false;
            g_api.GameObject_ctor1(rootGo, fn_il2cpp_string_new("ElementStudioInactiveRoot"));
            g_api.GameObject_SetActive(rootGo, false);
            if (g_api.Object_DontDestroyOnLoad) g_api.Object_DontDestroyOnLoad(rootGo);
            g_inactiveRootGoGc = makeGcHandle(rootGo);
            if (!g_inactiveRootGoGc) return false;
        } else {
            g_api.GameObject_SetActive(rootGo, false);
        }

        void* camGo   = readGcHandle(g_camGoGc);
        void* camComp = readGcHandle(g_camCompGc);
        if (!camGo || !camComp) {
            freeGcHandle(&g_camCompGc);
            freeGcHandle(&g_camGoGc);
            if (camGo) g_api.Object_DestroyImmediate(camGo);
            camGo = fn_il2cpp_object_new(goKlass);
            if (!camGo) return false;
            g_api.GameObject_ctor1(camGo, fn_il2cpp_string_new("ElementStudioCamera"));
            if (g_api.Object_DontDestroyOnLoad) g_api.Object_DontDestroyOnLoad(camGo);
            g_api.GameObject_set_layer(camGo, kStudioLayer);
            camComp = g_api.GameObject_AddComponent(camGo, camType);
            if (!camComp || !isNativeValidUnityObject(camComp)) {
                g_api.Object_DestroyImmediate(camGo);
                return false;
            }
            if (g_api.Behaviour_set_enabled)          g_api.Behaviour_set_enabled(camComp, false);
            if (g_api.Camera_set_clearFlags)          g_api.Camera_set_clearFlags(camComp, 2);
            if (g_api.Camera_set_backgroundColor_Injected) {
                PreviewColor bg{ 17.0f / 255.0f, 19.0f / 255.0f, 25.0f / 255.0f, 1.0f };
                g_api.Camera_set_backgroundColor_Injected(camComp, &bg);
            }
            if (g_api.Camera_set_cullingMask)         g_api.Camera_set_cullingMask(camComp, kStudioLayerMask);
            if (g_api.Camera_set_fieldOfView)         g_api.Camera_set_fieldOfView(camComp, 28.0f);
            if (g_api.Camera_set_aspect)              g_api.Camera_set_aspect(camComp, (float)kPreviewW / (float)kPreviewH);
            if (g_api.Camera_set_nearClipPlane)       g_api.Camera_set_nearClipPlane(camComp, 0.1f);
            if (g_api.Camera_set_farClipPlane)        g_api.Camera_set_farClipPlane(camComp, 65.0f);
            if (g_api.Camera_set_allowHDR)            g_api.Camera_set_allowHDR(camComp, false);
            if (g_api.Camera_set_allowMSAA)           g_api.Camera_set_allowMSAA(camComp, false);
            g_camGoGc   = makeGcHandle(camGo);
            g_camCompGc = makeGcHandle(camComp);
            if (!g_camGoGc || !g_camCompGc) return false;
        }

        if (!readGcHandle(g_keyLightCompGc) || !readGcHandle(g_keyLightGoGc)) {
            freeGcHandle(&g_keyLightCompGc); freeGcHandle(&g_keyLightGoGc);
            if (!createStudioLight("ElementStudioKeyLight", 1.0f, 0.96f, 0.90f, 2.20f, &g_keyLightGoGc, &g_keyLightCompGc))
                return false;
        }
        if (!readGcHandle(g_fillLightCompGc) || !readGcHandle(g_fillLightGoGc)) {
            freeGcHandle(&g_fillLightCompGc); freeGcHandle(&g_fillLightGoGc);
            if (!createStudioLight("ElementStudioFillLight", 0.72f, 0.84f, 1.0f, 1.30f, &g_fillLightGoGc, &g_fillLightCompGc))
                return false;
        }
        if (!readGcHandle(g_rimLightCompGc) || !readGcHandle(g_rimLightGoGc)) {
            freeGcHandle(&g_rimLightCompGc); freeGcHandle(&g_rimLightGoGc);
            if (!createStudioLight("ElementStudioRimLight", 0.86f, 0.94f, 1.0f, 1.65f, &g_rimLightGoGc, &g_rimLightCompGc))
                return false;
        }

        void* rt = readGcHandle(g_studioRtGc);
        if (!rt) {
            freeGcHandle(&g_studioRtGc);
            rt = fn_il2cpp_object_new(rtKlass);
            if (!rt) return false;
            g_api.RenderTexture_ctor3(rt, kPreviewW, kPreviewH, 24);
            g_api.RenderTexture_Create(rt);
            if (g_api.Object_DontDestroyOnLoad) g_api.Object_DontDestroyOnLoad(rt);
            g_studioRtGc = makeGcHandle(rt);
            if (!g_studioRtGc) return false;
        }

        void* tex = readGcHandle(g_readbackTexGc);
        if (!tex) {
            freeGcHandle(&g_readbackTexGc);
            tex = fn_il2cpp_object_new(tex2dKlass);
            if (!tex) return false;
            g_api.Texture2D_ctor4(tex, kPreviewW, kPreviewH, 4, false);
            if (g_api.Object_DontDestroyOnLoad) g_api.Object_DontDestroyOnLoad(tex);
            g_readbackTexGc = makeGcHandle(tex);
            if (!g_readbackTexGc) return false;
        }
        return true;
    }

    inline void captureOneFallback(const PreviewRequest& req) {
        if (!ensureStudioRig()) return;
        void* rootGo = readGcHandle(g_inactiveRootGoGc);
        if (!rootGo) return;
        void* rootTf = g_api.GameObject_get_transform(rootGo);
        if (!rootTf) return;

        void* prefab = g_api.Resources_Load(fn_il2cpp_string_new(req.prefabName.c_str()));
        if (!prefab || !isNativeValidUnityObject(prefab)) {
            std::string altPath = "Game/" + req.prefabName;
            prefab = g_api.Resources_Load(fn_il2cpp_string_new(altPath.c_str()));
        }
        if (!prefab || !isNativeValidUnityObject(prefab)) {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            g_failedUntilMs[req.key] = nowMs() + kRetryDelayMs;
            return;
        }

        void* cloneGo = g_api.Object_Instantiate_parent(prefab, rootTf, false);
        if (!cloneGo || !isNativeValidUnityObject(cloneGo)) {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            g_failedUntilMs[req.key] = nowMs() + kRetryDelayMs;
            return;
        }
        void* cloneTf = g_api.GameObject_get_transform(cloneGo);
        if (!cloneTf || !isNativeValidUnityObject(cloneTf)) {
            g_api.Object_DestroyImmediate(cloneGo);
            return;
        }

        stripUnsafeMonoBehaviours(cloneGo);
        freezeRigidbodies(cloneGo);

        if (g_api.Transform_SetParent) g_api.Transform_SetParent(cloneTf, nullptr, false);
        if (g_api.Transform_set_position_Injected) {
            PreviewVec3 anchor{ kStudioAnchorX, kStudioAnchorY, kStudioAnchorZ };
            g_api.Transform_set_position_Injected(cloneTf, &anchor);
        }
        if (g_api.Transform_set_rotation_Injected) {
            PreviewQuat idRot{ 0.0f, 0.0f, 0.0f, 1.0f };
            g_api.Transform_set_rotation_Injected(cloneTf, &idRot);
        }
        g_api.GameObject_SetActive(cloneGo, true);

        void* carSkinType = findTypeObject("", "CarSkin");
        void* carSkin = (carSkinType && g_api.GameObject_GetComponentInChildren)
                        ? g_api.GameObject_GetComponentInChildren(cloneGo, carSkinType, true)
                        : nullptr;
        if (carSkin && isNativeValidUnityObject(carSkin) && req.skinIdx >= 0) {
            uintptr_t skinsArray = 0;
            KittyMemory::memRead(&skinsArray, reinterpret_cast<void*>((uintptr_t)carSkin + 0x30), sizeof(uintptr_t));
            int skinsLen = 0;
            if (isValidPtr(skinsArray)) {
                KittyMemory::memRead(&skinsLen, reinterpret_cast<void*>(skinsArray + 0x18), sizeof(int));
            }
            int sIdx = req.skinIdx;
            if (skinsLen > 0 && skinsLen <= 64) {
                if (sIdx >= skinsLen) sIdx = skinsLen - 1;
                *reinterpret_cast<int*>((uintptr_t)carSkin + 0x48) = sIdx;
                void* carSkinKlass = fn_il2cpp_object_get_class ? fn_il2cpp_object_get_class(carSkin) : nullptr;
                if (!carSkinKlass) carSkinKlass = findClassByName("", "CarSkin");
                safeInvokeMethod(carSkinKlass, "SetSkin",         0, carSkin, nullptr);
                safeInvokeMethod(carSkinKlass, "ViewClearance",   0, carSkin, nullptr);
                safeInvokeMethod(carSkinKlass, "ViewOffset",      0, carSkin, nullptr);
                safeInvokeMethod(carSkinKlass, "SetPlates",       0, carSkin, nullptr);
                safeInvokeMethod(carSkinKlass, "ViewDefaultNeon", 0, carSkin, nullptr);
            }
        }
        stripUnsafeMonoBehaviours(cloneGo);

        void* camGo       = readGcHandle(g_camGoGc);
        void* camComp     = readGcHandle(g_camCompGc);
        void* keyLightGo  = readGcHandle(g_keyLightGoGc);
        void* keyLight    = readGcHandle(g_keyLightCompGc);
        void* fillLightGo = readGcHandle(g_fillLightGoGc);
        void* fillLight   = readGcHandle(g_fillLightCompGc);
        void* rimLightGo  = readGcHandle(g_rimLightGoGc);
        void* rimLight    = readGcHandle(g_rimLightCompGc);
        void* studioRT    = readGcHandle(g_studioRtGc);
        void* readbackTex = readGcHandle(g_readbackTexGc);
        if (!camGo || !camComp || !keyLight || !fillLight || !rimLight || !studioRT || !readbackTex) {
            g_api.Object_DestroyImmediate(cloneGo);
            return;
        }
        void* camTf = g_api.GameObject_get_transform(camGo);
        setLayerRecursive(cloneTf, kStudioLayer);

        PreviewVec3 bMin{  1e9f,  1e9f,  1e9f };
        PreviewVec3 bMax{ -1e9f, -1e9f, -1e9f };
        bool hasBounds = false;
        void* rendType = findTypeObject("UnityEngine", "Renderer");
        if (rendType && g_api.Renderer_get_bounds_Injected) {
            void* rArr = g_api.GameObject_GetComponentsInternal(cloneGo, rendType, true, true, false, false, nullptr);
            if (rArr && isValidPtr((uintptr_t)rArr)) {
                int rLen = 0;
                if (KittyMemory::memRead(&rLen, reinterpret_cast<void*>((uintptr_t)rArr + 0x18), sizeof(int)) == KittyMemory::SUCCESS &&
                    rLen > 0 && rLen <= 512) {
                    for (int i = 0; i < rLen; ++i) {
                        void* rend = nullptr;
                        KittyMemory::memRead(&rend, reinterpret_cast<void*>((uintptr_t)rArr + 0x20 + i * sizeof(void*)), sizeof(void*));
                        if (!rend || !isNativeValidUnityObject(rend)) continue;
                        if (g_api.Renderer_get_enabled && !g_api.Renderer_get_enabled(rend)) continue;
                        PreviewBounds pb{};
                        g_api.Renderer_get_bounds_Injected(rend, &pb);
                        if (!std::isfinite(pb.cx) || !std::isfinite(pb.ex)) continue;
                        if (pb.ex < 0.005f && pb.ey < 0.005f && pb.ez < 0.005f) continue;
                        if (pb.ex > 7.5f || pb.ey > 7.5f || pb.ez > 7.5f) continue;
                        if (pb.cx - pb.ex < bMin.x) bMin.x = pb.cx - pb.ex;
                        if (pb.cy - pb.ey < bMin.y) bMin.y = pb.cy - pb.ey;
                        if (pb.cz - pb.ez < bMin.z) bMin.z = pb.cz - pb.ez;
                        if (pb.cx + pb.ex > bMax.x) bMax.x = pb.cx + pb.ex;
                        if (pb.cy + pb.ey > bMax.y) bMax.y = pb.cy + pb.ey;
                        if (pb.cz + pb.ez > bMax.z) bMax.z = pb.cz + pb.ez;
                        hasBounds = true;
                    }
                }
            }
        }

        PreviewVec3 center{ kStudioAnchorX, kStudioAnchorY + 0.8f, kStudioAnchorZ };
        PreviewVec3 ext{ 1.0f, 0.75f, 2.2f };
        if (hasBounds) {
            center = { 0.5f * (bMin.x + bMax.x), 0.5f * (bMin.y + bMax.y), 0.5f * (bMin.z + bMax.z) };
            ext    = { 0.5f * (bMax.x - bMin.x), 0.5f * (bMax.y - bMin.y), 0.5f * (bMax.z - bMin.z) };
            if (ext.x < 0.35f) ext.x = 0.35f;
            if (ext.y < 0.30f) ext.y = 0.30f;
            if (ext.z < 0.35f) ext.z = 0.35f;
        }

        auto norm3 = [](PreviewVec3 v) -> PreviewVec3 {
            float l = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
            return (l < 1e-5f) ? PreviewVec3{ 0, 0, 1 } : PreviewVec3{ v.x / l, v.y / l, v.z / l };
        };
        auto cross3 = [](PreviewVec3 a, PreviewVec3 b) -> PreviewVec3 {
            return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
        };

        PreviewVec3 dir     = norm3({ 0.74f, 0.22f, 0.63f });
        PreviewVec3 fwd     = { -dir.x, -dir.y, -dir.z };
        PreviewVec3 worldUp = { 0.0f, 1.0f, 0.0f };
        PreviewVec3 right   = norm3(cross3(worldUp, fwd));
        PreviewVec3 camUp   = norm3(cross3(fwd, right));
        float halfProjW = fabsf(right.x) * ext.x + fabsf(right.y) * ext.y + fabsf(right.z) * ext.z;
        float halfProjH = fabsf(camUp.x) * ext.x + fabsf(camUp.y) * ext.y + fabsf(camUp.z) * ext.z;
        float halfProjD = fabsf(fwd.x)   * ext.x + fabsf(fwd.y)   * ext.y + fabsf(fwd.z)   * ext.z;
        const float tanHalfV = tanf((28.0f * 3.14159265f / 180.0f) * 0.5f);
        const float tanHalfH = tanHalfV * ((float)kPreviewW / (float)kPreviewH);
        float dist = fmaxf((halfProjH / 0.72f) / tanHalfV, (halfProjW / 0.84f) / tanHalfH) + halfProjD * 0.55f;
        if (dist < 3.2f) dist = 3.2f;
        if (dist > 22.0f) dist = 22.0f;

        PreviewVec3 target{ center.x, center.y - ext.y * 0.08f, center.z };
        PreviewVec3 camPos{ target.x + dir.x * dist, target.y + dir.y * dist, target.z + dir.z * dist };
        if (g_api.Transform_set_position_Injected) g_api.Transform_set_position_Injected(camTf, &camPos);
        if (g_api.Transform_Internal_LookAt_Injected) g_api.Transform_Internal_LookAt_Injected(camTf, &target, &worldUp);

        float maxExt = fmaxf(1.5f, fmaxf(ext.x, fmaxf(ext.y, ext.z)));
        float lScale = maxExt / 2.2f;
        if (void* keyTf = g_api.GameObject_get_transform(keyLightGo)) {
            PreviewVec3 kp{ center.x + 3.4f * lScale, center.y + 3.2f * lScale, center.z + 3.2f * lScale };
            g_api.Transform_set_position_Injected(keyTf, &kp);
        }
        if (void* fillTf = g_api.GameObject_get_transform(fillLightGo)) {
            PreviewVec3 fp{ center.x - 3.6f * lScale, center.y + 2.0f * lScale, center.z + 2.4f * lScale };
            g_api.Transform_set_position_Injected(fillTf, &fp);
        }
        if (void* rimTf = g_api.GameObject_get_transform(rimLightGo)) {
            PreviewVec3 rp{ center.x - 2.6f * lScale, center.y + 2.8f * lScale, center.z - 3.6f * lScale };
            g_api.Transform_set_position_Injected(rimTf, &rp);
        }
        if (g_api.Behaviour_set_enabled) {
            g_api.Behaviour_set_enabled(keyLight, true);
            g_api.Behaviour_set_enabled(fillLight, true);
            g_api.Behaviour_set_enabled(rimLight, true);
        }

        void* prevRT = g_api.RenderTexture_get_active ? g_api.RenderTexture_get_active() : nullptr;
        g_api.Camera_set_targetTexture(camComp, studioRT);
        g_api.Camera_Render(camComp);

        if (g_api.Behaviour_set_enabled) {
            g_api.Behaviour_set_enabled(keyLight, false);
            g_api.Behaviour_set_enabled(fillLight, false);
            g_api.Behaviour_set_enabled(rimLight, false);
        }
        if (g_api.RenderTexture_set_active) g_api.RenderTexture_set_active(studioRT);
        PreviewRect fullRect{ 0.0f, 0.0f, (float)kPreviewW, (float)kPreviewH };
        g_api.Texture2D_ReadPixelsImpl_Injected(readbackTex, &fullRect, 0, 0, false);
        if (g_api.Texture2D_Apply) g_api.Texture2D_Apply(readbackTex, false);
        if (g_api.RenderTexture_set_active) g_api.RenderTexture_set_active(prevRT);
        g_api.Camera_set_targetTexture(camComp, nullptr);
        g_api.Object_DestroyImmediate(cloneGo);

        void* pxArr = g_api.Texture2D_GetPixels32(readbackTex);
        if (!pxArr || !isValidPtr((uintptr_t)pxArr)) return;
        int pxLen = 0;
        if (KittyMemory::memRead(&pxLen, reinterpret_cast<void*>((uintptr_t)pxArr + 0x18), sizeof(int)) != KittyMemory::SUCCESS) return;
        const int totalPixels = kPreviewW * kPreviewH;
        if (pxLen < totalPixels) return;

        const uint8_t* src = reinterpret_cast<const uint8_t*>((uintptr_t)pxArr + 0x20);
        std::vector<uint8_t> rgba(static_cast<size_t>(totalPixels) * 4u);
        for (int y = 0; y < kPreviewH; ++y) {
            int srcY = (kPreviewH - 1) - y;
            float ny = (float)y / (float)(kPreviewH - 1);
            for (int x = 0; x < kPreviewW; ++x) {
                const uint8_t* sp = src + (static_cast<size_t>(srcY * kPreviewW + x) * 4u);
                uint8_t*       dp = rgba.data() + (static_cast<size_t>(y * kPreviewW + x) * 4u);
                if (sp[0] >= 14 && sp[0] <= 20 && sp[1] >= 16 && sp[1] <= 22 && sp[2] >= 22 && sp[2] <= 28) {
                    float nx = ((float)x / (float)(kPreviewW - 1)) * 2.0f - 1.0f;
                    float dy = (ny - 0.56f) * 1.35f;
                    float spot = expf(-(nx * nx * 0.65f + dy * dy) * 2.4f);
                    float lum = 14.0f + 28.0f * spot;
                    dp[0] = static_cast<uint8_t>(fminf(255.0f, lum * 0.90f));
                    dp[1] = static_cast<uint8_t>(fminf(255.0f, lum * 0.96f));
                    dp[2] = static_cast<uint8_t>(fminf(255.0f, lum * 1.18f + 4.0f));
                    dp[3] = 255;
                } else {
                    dp[0] = sp[0]; dp[1] = sp[1]; dp[2] = sp[2]; dp[3] = 255;
                }
            }
        }

        std::lock_guard<std::mutex> lock(g_queueMutex);
        if (g_pendingUploads.size() < 96) {
            PendingGlUpload up;
            up.key  = req.key;
            up.w    = kPreviewW;
            up.h    = kPreviewH;
            up.rgba = std::move(rgba);
            g_pendingUploads.push_back(std::move(up));
        }
    }

    inline void onMainTick() {
        if (!g_hasUnityFallback.load(std::memory_order_acquire)) {
            return;
        }
        static int s_tickDiv = 0;
        if ((++s_tickDiv % 2) != 0) return;

        PreviewRequest req;
        bool hasReq = false;
        {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            if (!g_unityFallbackQueue.empty()) {
                req = std::move(g_unityFallbackQueue.front());
                g_unityFallbackQueue.pop_front();
                g_unityFallbackKeys.erase(req.key);
                hasReq = true;
            }
            if (g_unityFallbackQueue.empty()) {
                g_hasUnityFallback.store(false, std::memory_order_release);
            }
            updatePendingCountLocked();
        }
        if (hasReq) {
            captureOneFallback(req);
        }
    }

    inline void evictLruIfNeeded() {
        while (g_glCache.size() >= kMaxGlTextures) {
            auto victim = g_glCache.end();
            uint64_t oldestFrame = UINT64_MAX;
            for (auto it = g_glCache.begin(); it != g_glCache.end(); ++it) {
                if (it->second.lastUsedFrame + 2ULL < g_glFrameCounter &&
                    it->second.lastUsedFrame < oldestFrame) {
                    oldestFrame = it->second.lastUsedFrame;
                    victim = it;
                }
            }
            if (victim == g_glCache.end()) {

                for (auto it = g_glCache.begin(); it != g_glCache.end(); ++it) {
                    if (it->second.lastUsedFrame < oldestFrame) {
                        oldestFrame = it->second.lastUsedFrame;
                        victim = it;
                    }
                }
            }
            if (victim == g_glCache.end()) break;
            if (victim->second.texId != nullptr) {
                RRO_DestroyMetalTexture(victim->second.texId);
            }
            g_glCache.erase(victim);
        }
    }

    inline void uploadRgbaToGl(const std::string& key, int w, int h, const uint8_t* rgba) {
        if (!rgba || w <= 0 || h <= 0) return;

        auto it = g_glCache.find(key);
        if (it != g_glCache.end()) {
            if (it->second.texId != nullptr) {
                RRO_DestroyMetalTexture(it->second.texId);
            }
            g_glCache.erase(it);
        }

        evictLruIfNeeded();

        void* tex = RRO_CreateMetalTextureFromRGBA(rgba, w, h);
        if (!tex) return;

        GlPreviewEntry entry;
        entry.texId = tex;
        entry.imTex = reinterpret_cast<ImTextureID>(tex);
        entry.w = w;
        entry.h = h;
        entry.lastUsedFrame = g_glFrameCounter;
        g_glCache[key] = entry;
    }

    inline void processPendingGlUploads() {
        g_glFrameCounter = static_cast<uint64_t>(ImGui::GetFrameCount());
        std::vector<PendingGlUpload> batch;
        {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            int count = 0;
            while (!g_pendingUploads.empty() && count < 4) {
                batch.push_back(std::move(g_pendingUploads.front()));
                g_pendingUploads.pop_front();
                count++;
            }
        }
        for (const auto& up : batch) {
            uploadRgbaToGl(up.key, up.w, up.h, up.rgba.data());
        }
    }

    inline ImTextureID enqueueOrGet(const PreviewRequest& reqTemplate, bool* outLoading, bool* outFailed) {
        if (outLoading) *outLoading = false;
        if (outFailed)  *outFailed  = false;

        auto it = g_glCache.find(reqTemplate.key);
        if (it != g_glCache.end() && it->second.imTex != nullptr) {
            it->second.lastUsedFrame = g_glFrameCounter;
            return it->second.imTex;
        }

        ensureWorkersStarted();

        {
            std::lock_guard<std::mutex> lock(g_queueMutex);
            auto fit = g_failedUntilMs.find(reqTemplate.key);
            if (fit != g_failedUntilMs.end()) {
                if (nowMs() < fit->second) {
                    if (outFailed) *outFailed = true;
                    return nullptr;
                }
                g_failedUntilMs.erase(fit);
            }

            if (g_queuedKeys.find(reqTemplate.key) == g_queuedKeys.end() &&
                g_inFlightKeys.find(reqTemplate.key) == g_inFlightKeys.end() &&
                g_unityFallbackKeys.find(reqTemplate.key) == g_unityFallbackKeys.end()) {
                if (g_fetchQueue.size() >= 64) {
                    g_queuedKeys.erase(g_fetchQueue.back().key);
                    g_fetchQueue.pop_back();
                }
                g_fetchQueue.push_front(reqTemplate);
                g_queuedKeys.insert(reqTemplate.key);
                updatePendingCountLocked();
                g_fetchCv.notify_one();
            }
        }

        if (outLoading) *outLoading = true;
        return nullptr;
    }

    inline ImTextureID getOrRequestTexture(const std::string& prefabName, int skinIdx, bool applyModStance,
                                           bool* outLoading = nullptr, bool* outFailed = nullptr) {
        if (prefabName.empty()) {
            if (outLoading) *outLoading = false;
            if (outFailed)  *outFailed  = true;
            return nullptr;
        }
        PreviewRequest req;
        req.key            = makeKey(prefabName, skinIdx);
        req.prefabName     = prefabName;
        req.skinIdx        = skinIdx;
        req.applyModStance = applyModStance;
        req.isModCar       = false;
        return enqueueOrGet(req, outLoading, outFailed);
    }

    inline void invalidateList(const std::vector<std::pair<std::string, int>>& items) {
        std::unordered_set<std::string> keys;
        for (const auto& it : items) {
            if (it.first.empty()) continue;
            std::string key = makeKey(it.first, it.second);
            keys.insert(key);

            auto git = g_glCache.find(key);
            if (git != g_glCache.end()) {
                if (git->second.texId != nullptr) RRO_DestroyMetalTexture(git->second.texId);
                g_glCache.erase(git);
            }
            deleteDiskCache(key);
        }

        std::lock_guard<std::mutex> lock(g_queueMutex);
        for (const auto& k : keys) {
            g_failedUntilMs.erase(k);
        }
    }

    inline ImTextureID getOrRequestModTexture(CustomCarModelId modKind, int paintMode,
                                              bool* outLoading = nullptr, bool* outFailed = nullptr,
                                              bool* outDownloading = nullptr, float* outProgress = nullptr) {
        if (outDownloading) *outDownloading = false;
        if (outProgress)    *outProgress    = 0.0f;

        if (modKind < CUSTOM_CAR_MERC || modKind > CUSTOM_CAR_M2) {
            if (outLoading) *outLoading = false;
            if (outFailed)  *outFailed  = true;
            return nullptr;
        }

        PreviewRequest req;
        req.key          = makeModKey(modKind, paintMode);
        req.isModCar     = true;
        req.modKind      = modKind;
        req.modPaintMode = paintMode;
        return enqueueOrGet(req, outLoading, outFailed);
    }

    inline void invalidateMod(CustomCarModelId modKind, int paintMode) {
        if (modKind < CUSTOM_CAR_MERC || modKind > CUSTOM_CAR_M2) return;
        std::string key = makeModKey(modKind, paintMode);
        auto git = g_glCache.find(key);
        if (git != g_glCache.end()) {
            if (git->second.texId != nullptr) RRO_DestroyMetalTexture(git->second.texId);
            g_glCache.erase(git);
        }
        deleteDiskCache(key);

        std::lock_guard<std::mutex> lock(g_queueMutex);
        g_failedUntilMs.erase(key);
    }

    inline int getPendingCount() {
        return g_pendingCount.load(std::memory_order_relaxed);
    }

}
