#ifndef MAP_OBJECT_DELETER_HPP
#define MAP_OBJECT_DELETER_HPP

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace map_obj_deleter {

struct UnityVec2 {
    float x, y;
};

struct UnityRay {
    Vector3 origin;
    Vector3 direction;
};

struct UnityBounds {
    Vector3 center;
    Vector3 extents;
};

struct UnityRaycastHit {
    Vector3  point;
    Vector3  normal;
    uint32_t faceID;
    float    distance;
    UnityVec2 uv;
    int32_t  colliderId;
    uint8_t  _pad[16];
};

struct DeleterApi {
    bool resolved = false;

    void  (*Camera_ScreenPointToRay_Injected)(void* cam, UnityVec2* pos, int eye, UnityRay* ret, void* mi) = nullptr;
    bool  (*Physics_Raycast)(Vector3 origin, Vector3 direction, UnityRaycastHit* hitInfo, float maxDistance, int layerMask, int queryTriggerInteraction, void* mi) = nullptr;
    void* (*RaycastHit_get_collider)(UnityRaycastHit* hit, void* mi) = nullptr;

    void  (*Collider_get_bounds_Injected)(void* col, UnityBounds* ret, void* mi) = nullptr;
    bool  (*Collider_get_enabled)(void* col, void* mi) = nullptr;
    void  (*Collider_set_enabled)(void* col, bool val, void* mi) = nullptr;
    void  (*Renderer_get_bounds_Injected)(void* rend, UnityBounds* ret, void* mi) = nullptr;

    void* (*Component_get_gameObject)(void* comp, void* mi) = nullptr;
    void* (*Component_get_transform)(void* comp, void* mi) = nullptr;
    void* (*GameObject_get_transform)(void* go, void* mi) = nullptr;
    void  (*GameObject_SetActive)(void* go, bool val, void* mi) = nullptr;
    bool  (*GameObject_get_activeSelf)(void* go, void* mi) = nullptr;
    void* (*Object_get_name)(void* obj, void* mi) = nullptr;

    void* (*Transform_get_parent)(void* tf, void* mi) = nullptr;
    int   (*Transform_get_childCount)(void* tf, void* mi) = nullptr;
    void* (*Transform_GetChild)(void* tf, int idx, void* mi) = nullptr;
    bool  (*Transform_IsChildOf)(void* tf, void* parent, void* mi) = nullptr;
    bool  (*Renderer_get_enabled)(void* rend, void* mi) = nullptr;
    void* (*Object_FindObjectsOfType)(void* typeObj, bool includeInactive, void* mi) = nullptr;
};

inline DeleterApi g_api;

inline bool resolveApi() {
    initAuraGcHelpers();
    if (g_api.resolved) return true;
    if (!il2cppLib || !fn_il2cpp_gchandle_new || !fn_il2cpp_gchandle_get_target) return false;

    g_api.Camera_ScreenPointToRay_Injected = (void(*)(void*, UnityVec2*, int, UnityRay*, void*))il2cpp_res::resolveMethod("UnityEngine", "Camera", "ScreenPointToRay_Injected", 2);
    g_api.Physics_Raycast                  = (bool(*)(Vector3, Vector3, UnityRaycastHit*, float, int, int, void*))il2cpp_res::resolveMethodSig("UnityEngine", "Physics", "Raycast", 5, "Vector3,UnityEngine.Vector3,UnityEngine.RaycastHit&,System.Single,System.Int32");
    g_api.RaycastHit_get_collider          = (void*(*)(UnityRaycastHit*, void*))il2cpp_res::resolveMethod("UnityEngine", "RaycastHit", "get_collider", 0);

    g_api.Collider_get_bounds_Injected     = (void(*)(void*, UnityBounds*, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "get_bounds_Injected", 1);
    g_api.Collider_get_enabled             = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "get_enabled", 0);
    g_api.Collider_set_enabled             = (void(*)(void*, bool, void*))il2cpp_res::resolveMethod("UnityEngine", "Collider", "set_enabled", 1);
    g_api.Renderer_get_bounds_Injected     = (void(*)(void*, UnityBounds*, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "get_bounds_Injected", 1);

    g_api.Component_get_gameObject         = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Component", "get_gameObject", 0);
    g_api.Component_get_transform          = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Component", "get_transform", 0);
    g_api.GameObject_get_transform         = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "get_transform", 0);
    g_api.GameObject_SetActive             = (void(*)(void*, bool, void*))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "SetActive", 1);
    g_api.GameObject_get_activeSelf        = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "GameObject", "get_activeSelf", 0);
    g_api.Object_get_name                  = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Object", "get_name", 0);

    g_api.Transform_get_parent             = (void*(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "get_parent", 0);
    g_api.Transform_get_childCount         = (int(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "get_childCount", 0);
    g_api.Transform_GetChild               = (void*(*)(void*, int, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "GetChild", 1);
    g_api.Transform_IsChildOf              = (bool(*)(void*, void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Transform", "IsChildOf", 1);
    g_api.Renderer_get_enabled             = (bool(*)(void*, void*))il2cpp_res::resolveMethod("UnityEngine", "Renderer", "get_enabled", 0);

    if (fn_il2cpp_resolve_icall) {
        g_api.Object_FindObjectsOfType = (void*(*)(void*, bool, void*))fn_il2cpp_resolve_icall(
            OBFUSCATE("UnityEngine.Object::FindObjectsOfType(System.Type,System.Boolean)"));
        if (!g_api.Object_FindObjectsOfType) {
            g_api.Object_FindObjectsOfType = (void*(*)(void*, bool, void*))fn_il2cpp_resolve_icall(
                OBFUSCATE("UnityEngine.Object::FindObjectsOfType"));
        }
    }

    g_api.resolved = (g_api.Camera_ScreenPointToRay_Injected && g_api.Physics_Raycast &&
                      g_api.RaycastHit_get_collider && g_api.Component_get_gameObject &&
                      g_api.GameObject_get_transform && g_api.GameObject_SetActive);
    return g_api.resolved;
}

inline uint64_t nowMs() {
    return (uint64_t)std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
}

struct DeletedEntry {
    uint32_t              goGc = 0;
    std::string           name;
    bool                  noColOnly = false;
    std::vector<uint32_t> colGcs;
};

struct HudBtnRect {
    float x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    bool  valid = false;
};

struct ProjectedBox {
    bool        valid = false;
    std::string name;
    float       cornersX[8] = {};
    float       cornersY[8] = {};
    bool        cornersVis[8] = {};
    float       labelX = 0, labelY = 0;
    bool        labelVis = false;
    bool        hasParent = false;
    bool        selected = false;
    int         childCount = 0;
    float       distMeters = 0.0f;
};

struct DeleterState {

    uint32_t    selectedGoGc = 0;
    uint32_t    selectedColGc = 0;
    std::string selectedName;

    uint32_t    pendingGoGc = 0;
    int         tapCount = 0;
    uint64_t    lastTapMs = 0;
    float       lastTapX = 0, lastTapY = 0;
    std::string pendingName;

    int         activeFid = -1;
    float       downX = 0, downY = 0;
    uint64_t    downMs = 0;

    std::vector<DeletedEntry> history;

    std::mutex   mtx;
    ProjectedBox box;
    int          unitySw = 1920, unitySh = 1080;
    float        uiDispW = 1920.0f, uiDispH = 1080.0f;

    HudBtnRect   btns[6];
    int          deletedCount = 0;

    int          visTapCount = 0;
    float        visTapX = 0, visTapY = 0;
    std::string  visTapName;
    uint64_t     visTapUntilMs = 0;

    std::string  toastText;
    uint64_t     toastUntilMs = 0;
    bool         toastError = false;
};

inline DeleterState g_del;

inline void showToast(const std::string& msg, uint64_t durMs = 2000ULL, bool isErr = false) {
    std::lock_guard<std::mutex> lk(g_del.mtx);
    g_del.toastText = msg;
    g_del.toastUntilMs = nowMs() + durMs;
    g_del.toastError = isErr;
}

inline std::string getObjectName(void* obj) {
    if (!isNativeValidUnityObject(obj) || !g_api.Object_get_name) return "Object";
    void* ms = g_api.Object_get_name(obj, nullptr);
    if (!ms || !isValidPtr((uintptr_t)ms)) return "Object";
    std::string s = readMonoString((uintptr_t)ms);
    return s.empty() ? "Object" : s;
}

inline bool isProtectedObject(void* go, void* localRccInstance, void* mainCam) {
    if (!isNativeValidUnityObject(go)) return true;
    void* goTf = g_api.GameObject_get_transform ? g_api.GameObject_get_transform(go, nullptr) : nullptr;
    if (!isNativeValidUnityObject(goTf)) return true;

    if (isNativeValidUnityObject(mainCam) && g_api.Component_get_transform && g_api.Transform_IsChildOf) {
        void* camTf = g_api.Component_get_transform(mainCam, nullptr);
        if (isNativeValidUnityObject(camTf)) {
            if (camTf == goTf || g_api.Transform_IsChildOf(camTf, goTf, nullptr) || g_api.Transform_IsChildOf(goTf, camTf, nullptr)) {
                return true;
            }
        }
    }

    if (isNativeValidUnityObject(localRccInstance) && get_transform && g_api.Transform_IsChildOf) {
        void* carTf = get_transform(localRccInstance);
        if (isNativeValidUnityObject(carTf)) {
            if (carTf == goTf || g_api.Transform_IsChildOf(goTf, carTf, nullptr) || g_api.Transform_IsChildOf(carTf, goTf, nullptr)) {
                return true;
            }
        }
    }

    std::string nm = getObjectName(go);
    std::string low = nm;
    for (char& c : low) c = (char)tolower((unsigned char)c);
    if (low.find("uicamera") != std::string::npos ||
        low.find("uiroot")   != std::string::npos ||
        low.find("canvas")   != std::string::npos ||
        low.find("eventsystem") != std::string::npos ||
        low.find("carspawner")  != std::string::npos) {
        return true;
    }

    if (opt_obj_deleter_protect_cars && Component__GetComponent) {
        static void* s_rccType  = nullptr;
        static void* s_lerpType = nullptr;
        if (!s_rccType)  s_rccType  = findTypeObject("", "RCC_CarControllerV3");
        if (!s_lerpType) s_lerpType = findTypeObject("", "LerpCar");

        void* curTf = goTf;
        for (int depth = 0; depth < 6 && isNativeValidUnityObject(curTf); ++depth) {
            if (s_rccType  && isNativeValidUnityObject(Component__GetComponent(curTf, s_rccType)))  return true;
            if (s_lerpType && isNativeValidUnityObject(Component__GetComponent(curTf, s_lerpType))) return true;
            curTf = g_api.Transform_get_parent ? g_api.Transform_get_parent(curTf, nullptr) : nullptr;
        }
    }
    return false;
}

inline bool intersectRayAABB(const UnityRay& ray, const UnityBounds& b, float maxDist, float& outT) {
    float ex = fabsf(b.extents.x), ey = fabsf(b.extents.y), ez = fabsf(b.extents.z);
    if (!std::isfinite(b.center.x) || !std::isfinite(ex)) return false;
    if (ex < 0.01f && ey < 0.01f && ez < 0.01f) return false;

    if (ex > 350.0f && ey > 350.0f && ez > 350.0f) return false;

    float minX = b.center.x - ex, maxX = b.center.x + ex;
    float minY = b.center.y - ey, maxY = b.center.y + ey;
    float minZ = b.center.z - ez, maxZ = b.center.z + ez;

    if (ray.origin.x >= minX && ray.origin.x <= maxX && ray.origin.y >= minY && ray.origin.y <= maxY &&
        ray.origin.z >= minZ && ray.origin.z <= maxZ) return false;

    float tmin = 0.05f;
    float tmax = maxDist;
    auto slab = [&](float orig, float dir, float bmin, float bmax) -> bool {
        if (fabsf(dir) < 1e-6f) {
            return (orig >= bmin && orig <= bmax);
        }
        float invD = 1.0f / dir;
        float t0 = (bmin - orig) * invD;
        float t1 = (bmax - orig) * invD;
        if (t0 > t1) std::swap(t0, t1);
        tmin = std::max(tmin, t0);
        tmax = std::min(tmax, t1);
        return tmax >= tmin;
    };
    if (!slab(ray.origin.x, ray.direction.x, minX, maxX)) return false;
    if (!slab(ray.origin.y, ray.direction.y, minY, maxY)) return false;
    if (!slab(ray.origin.z, ray.direction.z, minZ, maxZ)) return false;
    outT = tmin;
    return (outT >= 0.05f && outT <= maxDist);
}

inline void* pickAnyObjectUnderRay(const UnityRay& ray, float maxDist, void* localRccInstance, void* mainCam, void** outCol) {
    *outCol = nullptr;
    void* bestGo = nullptr;
    void* bestCol = nullptr;
    float bestDist = maxDist + 1.0f;

    UnityRaycastHit hit{};
    if (g_api.Physics_Raycast(ray.origin, ray.direction, &hit, maxDist, -1  , 2  , nullptr)) {
        void* col = g_api.RaycastHit_get_collider(&hit, nullptr);
        if (isNativeValidUnityObject(col)) {
            void* go = g_api.Component_get_gameObject(col, nullptr);
            if (isNativeValidUnityObject(go) && !isProtectedObject(go, localRccInstance, mainCam)) {
                bestGo = go;
                bestCol = col;
                bestDist = (hit.distance > 0.05f) ? hit.distance : maxDist;
            }
        }
    }

    static void* s_rendType = nullptr;
    if (!s_rendType) s_rendType = findTypeObject("UnityEngine", "Renderer");
    if (s_rendType && g_api.Object_FindObjectsOfType && g_api.Renderer_get_bounds_Injected) {
        void* arr = g_api.Object_FindObjectsOfType(s_rendType, false, nullptr);
        int len = 0;
        if (arr && isValidPtr((uintptr_t)arr) &&
            KittyMemory::memRead(&len, reinterpret_cast<const void*>((uintptr_t)arr + 0x18), sizeof(int)) == KittyMemory::SUCCESS &&
            len > 0 && len < 12000) {

            float rendLimit = bestGo ? std::max(0.1f, bestDist - 0.35f) : maxDist;
            for (int i = 0; i < len; ++i) {
                void* r = nullptr;
                if (KittyMemory::memRead(&r, reinterpret_cast<const void*>((uintptr_t)arr + 0x20 + i * sizeof(void*)), sizeof(void*)) != KittyMemory::SUCCESS) continue;
                if (!isNativeValidUnityObject(r)) continue;
                if (g_api.Renderer_get_enabled && !g_api.Renderer_get_enabled(r, nullptr)) continue;

                UnityBounds b{};
                g_api.Renderer_get_bounds_Injected(r, &b, nullptr);
                float tHit = 0.0f;
                if (!intersectRayAABB(ray, b, rendLimit, tHit)) continue;

                void* go = g_api.Component_get_gameObject(r, nullptr);
                if (!isNativeValidUnityObject(go) || isProtectedObject(go, localRccInstance, mainCam)) continue;

                rendLimit = tHit;
                bestDist = tHit;
                bestGo = go;
                bestCol = nullptr;
            }
        }
    }

    *outCol = bestCol;
    return bestGo;
}

inline void clearSelection() {
    freeGcHandle(&g_del.selectedGoGc);
    freeGcHandle(&g_del.selectedColGc);
    g_del.selectedName.clear();
    std::lock_guard<std::mutex> lk(g_del.mtx);
    g_del.box.valid = false;
}

inline void collectCollidersRecursive(void* tf, void* colType, std::vector<void*>& out, int depth = 0) {
    if (!isNativeValidUnityObject(tf) || !colType || depth > 8 || out.size() >= 128) return;
    if (Component__GetComponent) {
        void* c = Component__GetComponent(tf, colType);
        if (isNativeValidUnityObject(c)) out.push_back(c);
    }
    if (!g_api.Transform_get_childCount || !g_api.Transform_GetChild) return;
    int cc = g_api.Transform_get_childCount(tf, nullptr);
    if (cc > 64) cc = 64;
    for (int i = 0; i < cc && out.size() < 128; ++i) {
        void* ch = g_api.Transform_GetChild(tf, i, nullptr);
        if (isNativeValidUnityObject(ch)) collectCollidersRecursive(ch, colType, out, depth + 1);
    }
}

inline bool computeHierarchyBounds(void* go, void* fallbackCol, Vector3& outMin, Vector3& outMax) {
    bool hasAny = false;
    outMin = {  1e9f,  1e9f,  1e9f };
    outMax = { -1e9f, -1e9f, -1e9f };

    auto expand = [&](const UnityBounds& b) {
        if (!std::isfinite(b.center.x) || !std::isfinite(b.extents.x)) return;
        float ex = fabsf(b.extents.x), ey = fabsf(b.extents.y), ez = fabsf(b.extents.z);
        if (ex > 3000.0f || ey > 3000.0f || ez > 3000.0f) return;
        if (ex < 0.01f && ey < 0.01f && ez < 0.01f) return;
        outMin.x = std::min(outMin.x, b.center.x - ex);
        outMin.y = std::min(outMin.y, b.center.y - ey);
        outMin.z = std::min(outMin.z, b.center.z - ez);
        outMax.x = std::max(outMax.x, b.center.x + ex);
        outMax.y = std::max(outMax.y, b.center.y + ey);
        outMax.z = std::max(outMax.z, b.center.z + ez);
        hasAny = true;
    };

    void* tf = g_api.GameObject_get_transform ? g_api.GameObject_get_transform(go, nullptr) : nullptr;
    static void* s_rendType = nullptr;
    static void* s_colType  = nullptr;
    if (!s_rendType) s_rendType = findTypeObject("UnityEngine", "Renderer");
    if (!s_colType)  s_colType  = findTypeObject("UnityEngine", "Collider");

    std::vector<void*> stack;
    if (isNativeValidUnityObject(tf)) stack.push_back(tf);
    int visited = 0;
    while (!stack.empty() && visited < 48) {
        void* cur = stack.back();
        stack.pop_back();
        visited++;

        if (Component__GetComponent) {
            if (s_rendType && g_api.Renderer_get_bounds_Injected) {
                void* r = Component__GetComponent(cur, s_rendType);
                if (isNativeValidUnityObject(r)) {
                    UnityBounds b{};
                    g_api.Renderer_get_bounds_Injected(r, &b, nullptr);
                    expand(b);
                }
            }
            if (s_colType && g_api.Collider_get_bounds_Injected) {
                void* c = Component__GetComponent(cur, s_colType);
                if (isNativeValidUnityObject(c)) {
                    UnityBounds b{};
                    g_api.Collider_get_bounds_Injected(c, &b, nullptr);
                    expand(b);
                }
            }
        }
        if (g_api.Transform_get_childCount && g_api.Transform_GetChild) {
            int cc = g_api.Transform_get_childCount(cur, nullptr);
            if (cc > 24) cc = 24;
            for (int i = 0; i < cc; ++i) {
                void* ch = g_api.Transform_GetChild(cur, i, nullptr);
                if (isNativeValidUnityObject(ch)) stack.push_back(ch);
            }
        }
    }

    if (!hasAny && isNativeValidUnityObject(fallbackCol) && g_api.Collider_get_bounds_Injected) {
        UnityBounds b{};
        g_api.Collider_get_bounds_Injected(fallbackCol, &b, nullptr);
        expand(b);
    }
    return hasAny;
}

inline void performDeleteSelected(bool noColOnly) {
    void* go = readGcHandle(g_del.selectedGoGc);
    if (!isNativeValidUnityObject(go)) {
        clearSelection();
        return;
    }
    std::string nm = g_del.selectedName;

    DeletedEntry entry{};
    entry.goGc = makeGcHandle(go);
    entry.name = nm;
    entry.noColOnly = noColOnly;

    if (noColOnly) {
        void* tf = g_api.GameObject_get_transform ? g_api.GameObject_get_transform(go, nullptr) : nullptr;
        void* colType = findTypeObject("UnityEngine", "Collider");
        std::vector<void*> cols;
        collectCollidersRecursive(tf, colType, cols);
        void* selCol = readGcHandle(g_del.selectedColGc);
        if (isNativeValidUnityObject(selCol) && std::find(cols.begin(), cols.end(), selCol) == cols.end()) {
            cols.push_back(selCol);
        }
        int disabledCnt = 0;
        for (void* c : cols) {
            if (!isNativeValidUnityObject(c) || !g_api.Collider_set_enabled) continue;
            bool en = g_api.Collider_get_enabled ? g_api.Collider_get_enabled(c, nullptr) : true;
            if (en) {
                g_api.Collider_set_enabled(c, false, nullptr);
                uint32_t cgc = makeGcHandle(c);
                if (cgc) entry.colGcs.push_back(cgc);
                disabledCnt++;
            }
        }
        if (disabledCnt > 0) {
            g_del.history.push_back(std::move(entry));
            showToast("Коллизия убрана: " + nm + " (можно ехать сквозь!)");
        } else {
            freeGcHandle(&entry.goGc);
            showToast("У объекта уже нет активной коллизии", 1600ULL, true);
        }
    } else {
        if (g_api.GameObject_SetActive) {
            g_api.GameObject_SetActive(go, false, nullptr);
            g_del.history.push_back(std::move(entry));
            showToast("Удалён объект: " + nm);
        } else {
            freeGcHandle(&entry.goGc);
        }
    }

    clearSelection();
    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        g_del.deletedCount = (int)g_del.history.size();
    }
    g_obj_deleter_deleted_count.store((int)g_del.history.size(), std::memory_order_relaxed);
}

inline void performSelectParent(void* localRccInstance, void* mainCam) {
    void* go = readGcHandle(g_del.selectedGoGc);
    if (!isNativeValidUnityObject(go) || !g_api.GameObject_get_transform || !g_api.Transform_get_parent || !g_api.Component_get_gameObject) return;
    void* tf = g_api.GameObject_get_transform(go, nullptr);
    if (!isNativeValidUnityObject(tf)) return;
    void* pTf = g_api.Transform_get_parent(tf, nullptr);
    if (!isNativeValidUnityObject(pTf)) {
        showToast("Это уже верхний объект (родителя нет)", 1600ULL, true);
        return;
    }
    void* pGo = g_api.Component_get_gameObject(pTf, nullptr);
    if (!isNativeValidUnityObject(pGo) || isProtectedObject(pGo, localRccInstance, mainCam)) {
        showToast("Нельзя выбрать родителя — защищённый объект", 1800ULL, true);
        return;
    }
    freeGcHandle(&g_del.selectedGoGc);
    g_del.selectedGoGc = makeGcHandle(pGo);
    g_del.selectedName = getObjectName(pGo);
    showToast("Выбран родитель: " + g_del.selectedName, 1500ULL, false);
}

inline void performUndoLast() {
    if (g_del.history.empty()) {
        showToast("История удалений пуста", 1400ULL, true);
        return;
    }
    DeletedEntry e = std::move(g_del.history.back());
    g_del.history.pop_back();

    if (e.noColOnly) {
        for (uint32_t& cgc : e.colGcs) {
            void* c = readGcHandle(cgc);
            if (isNativeValidUnityObject(c) && g_api.Collider_set_enabled) {
                g_api.Collider_set_enabled(c, true, nullptr);
            }
            freeGcHandle(&cgc);
        }
    } else {
        void* go = readGcHandle(e.goGc);
        if (isNativeValidUnityObject(go) && g_api.GameObject_SetActive) {
            g_api.GameObject_SetActive(go, true, nullptr);
        }
    }
    freeGcHandle(&e.goGc);

    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        g_del.deletedCount = (int)g_del.history.size();
    }
    g_obj_deleter_deleted_count.store((int)g_del.history.size(), std::memory_order_relaxed);
    showToast("Возвращён объект: " + e.name, 1800ULL, false);
}

inline void performRestoreAll() {
    if (g_del.history.empty()) {
        showToast("Нет удалённых объектов", 1400ULL, true);
        return;
    }
    int cnt = (int)g_del.history.size();
    while (!g_del.history.empty()) {
        DeletedEntry e = std::move(g_del.history.back());
        g_del.history.pop_back();
        if (e.noColOnly) {
            for (uint32_t& cgc : e.colGcs) {
                void* c = readGcHandle(cgc);
                if (isNativeValidUnityObject(c) && g_api.Collider_set_enabled) {
                    g_api.Collider_set_enabled(c, true, nullptr);
                }
                freeGcHandle(&cgc);
            }
        } else {
            void* go = readGcHandle(e.goGc);
            if (isNativeValidUnityObject(go) && g_api.GameObject_SetActive) {
                g_api.GameObject_SetActive(go, true, nullptr);
            }
        }
        freeGcHandle(&e.goGc);
    }
    clearSelection();
    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        g_del.deletedCount = 0;
    }
    g_obj_deleter_deleted_count.store(0, std::memory_order_relaxed);
    showToast("Восстановлено объектов: " + std::to_string(cnt), 2000ULL, false);
}

inline void onRoomExit() {
    for (auto& e : g_del.history) {
        freeGcHandle(&e.goGc);
        for (uint32_t& cgc : e.colGcs) freeGcHandle(&cgc);
    }
    g_del.history.clear();
    freeGcHandle(&g_del.pendingGoGc);
    g_del.tapCount = 0;
    g_del.activeFid = -1;
    clearSelection();
    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        g_del.deletedCount = 0;
        g_del.visTapCount = 0;
        g_del.visTapUntilMs = 0;
    }
    g_obj_deleter_deleted_count.store(0, std::memory_order_relaxed);
}

inline void tick(void* localRccInstance, void* mainCam) {

    if (g_obj_deleter_undo_req.exchange(false, std::memory_order_acq_rel)) {
        if (resolveApi()) performUndoLast();
    }
    if (g_obj_deleter_restore_all_req.exchange(false, std::memory_order_acq_rel)) {
        if (resolveApi()) performRestoreAll();
    }

    if (!opt_obj_deleter) {
        if (g_del.selectedGoGc != 0) clearSelection();
        g_del.tapCount = 0;
        g_del.activeFid = -1;
        return;
    }
    if (!resolveApi() || !isNativeValidUnityObject(mainCam)) return;

    uint64_t now = nowMs();

    if (g_del.tapCount > 0 && (now - g_del.lastTapMs) > 2000ULL) {
        g_del.tapCount = 0;
        freeGcHandle(&g_del.pendingGoGc);
    }

    int sw = manual_gearbox::fn_Screen_get_width  ? manual_gearbox::fn_Screen_get_width(nullptr)  : (screenWidth  > 0 ? screenWidth  : 1920);
    int sh = manual_gearbox::fn_Screen_get_height ? manual_gearbox::fn_Screen_get_height(nullptr) : (screenHeight > 0 ? screenHeight : 1080);
    if (sw < 1) sw = 1920;
    if (sh < 1) sh = 1080;

    HudBtnRect btnCopy[6];
    float dispW = (float)sw, dispH = (float)sh;
    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        g_del.unitySw = sw;
        g_del.unitySh = sh;
        for (int i = 0; i < 6; ++i) btnCopy[i] = g_del.btns[i];
        if (g_del.uiDispW > 1.0f) dispW = g_del.uiDispW;
        if (g_del.uiDispH > 1.0f) dispH = g_del.uiDispH;
    }

    auto getTouchCount = manual_gearbox::fn_Input_get_touchCount;
    auto getTouchInj   = manual_gearbox::fn_Input_GetTouch_Injected;
    bool menuOpen = menu::visible || manual_gearbox::g_menu_blocked.load(std::memory_order_relaxed);

    if (getTouchCount && getTouchInj && !menuOpen) {
        int tc = getTouchCount(nullptr);
        if (tc > 10) tc = 10;

        for (int ti = 0; ti < tc; ++ti) {
            manual_gearbox::UnityTouch t{};
            getTouchInj(ti, &t, nullptr);

            if (t.phase == 0   && g_del.activeFid < 0) {
                g_del.activeFid = t.fingerId;
                g_del.downX = t.posX;
                g_del.downY = t.posY;
                g_del.downMs = now;
            } else if (t.fingerId == g_del.activeFid && (t.phase == 3   || t.phase == 4  )) {
                g_del.activeFid = -1;
                if (t.phase == 3) {
                    float mdx = t.posX - g_del.downX;
                    float mdy = t.posY - g_del.downY;
                    float mdist = sqrtf(mdx * mdx + mdy * mdy);
                    uint64_t dur = now - g_del.downMs;

                    if (mdist < 90.0f && dur < 700ULL) {

                        float ix = t.posX * (dispW / (float)sw);
                        float iy = ((float)sh - t.posY) * (dispH / (float)sh);
                        int hitBtn = -1;
                        for (int b = 0; b < 6; ++b) {
                            if (btnCopy[b].valid &&
                                ix >= btnCopy[b].x0 - 8.0f && ix <= btnCopy[b].x1 + 8.0f &&
                                iy >= btnCopy[b].y0 - 8.0f && iy <= btnCopy[b].y1 + 8.0f) {
                                hitBtn = b;
                                break;
                            }
                        }

                        if (hitBtn >= 0) {
                            if (hitBtn == 0)      performDeleteSelected(false);
                            else if (hitBtn == 1) performDeleteSelected(true);
                            else if (hitBtn == 2) performSelectParent(localRccInstance, mainCam);
                            else if (hitBtn == 3) performUndoLast();
                            else if (hitBtn == 4) performRestoreAll();
                            else if (hitBtn == 5) clearSelection();
                        } else {

                            UnityVec2 sPos = { t.posX, t.posY };
                            UnityRay ray{};
                            g_api.Camera_ScreenPointToRay_Injected(mainCam, &sPos, 2  , &ray, nullptr);

                            float maxDist = std::clamp(opt_obj_deleter_range, 30.0f, 600.0f);
                            void* hitCol = nullptr;
                            void* go = pickAnyObjectUnderRay(ray, maxDist, localRccInstance, mainCam, &hitCol);
                            if (!isNativeValidUnityObject(go) && g_del.tapCount > 0) {

                                float ddx = t.posX - g_del.lastTapX, ddy = t.posY - g_del.lastTapY;
                                void* pend = readGcHandle(g_del.pendingGoGc);
                                if (isNativeValidUnityObject(pend) && (ddx * ddx + ddy * ddy) < 160.0f * 160.0f) go = pend;
                            }
                            if (isNativeValidUnityObject(go)) {
                                void* prevPending = readGcHandle(g_del.pendingGoGc);
                                float tdx = t.posX - g_del.lastTapX;
                                float tdy = t.posY - g_del.lastTapY;
                                bool sameTarget = (prevPending == go) ||
                                                  (g_del.tapCount > 0 && (tdx * tdx + tdy * tdy) < 170.0f * 170.0f);

                                if (sameTarget && (now - g_del.lastTapMs) <= 2000ULL) {
                                    g_del.tapCount++;
                                } else {
                                    g_del.tapCount = 1;
                                }
                                freeGcHandle(&g_del.pendingGoGc);
                                g_del.pendingGoGc = makeGcHandle(go);
                                g_del.lastTapMs = now;
                                g_del.lastTapX = t.posX;
                                g_del.lastTapY = t.posY;
                                g_del.pendingName = getObjectName(go);

                                if (g_del.tapCount >= 2) {

                                    g_del.tapCount = 0;
                                    freeGcHandle(&g_del.pendingGoGc);
                                    freeGcHandle(&g_del.selectedGoGc);
                                    freeGcHandle(&g_del.selectedColGc);
                                    g_del.selectedGoGc  = makeGcHandle(go);
                                    g_del.selectedColGc = hitCol ? makeGcHandle(hitCol) : 0;
                                    g_del.selectedName  = getObjectName(go);
                                    {
                                        std::lock_guard<std::mutex> lk(g_del.mtx);
                                        g_del.visTapCount = 0;
                                        g_del.visTapUntilMs = 0;
                                    }
                                } else {

                                    std::lock_guard<std::mutex> lk(g_del.mtx);
                                    g_del.visTapCount   = g_del.tapCount;
                                    g_del.visTapX       = ix;
                                    g_del.visTapY       = iy;
                                    g_del.visTapName    = g_del.pendingName;
                                    g_del.visTapUntilMs = now + 1350ULL;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (tc == 0) g_del.activeFid = -1;
    }

    void* selGo = readGcHandle(g_del.selectedGoGc);
    if (!isNativeValidUnityObject(selGo)) {
        if (g_del.selectedGoGc != 0) clearSelection();
        return;
    }

    ProjectedBox pb{};
    pb.selected = true;
    pb.name = g_del.selectedName;
    void* selTf = g_api.GameObject_get_transform ? g_api.GameObject_get_transform(selGo, nullptr) : nullptr;
    if (isNativeValidUnityObject(selTf)) {
        if (g_api.Transform_get_parent) {
            void* pTf = g_api.Transform_get_parent(selTf, nullptr);
            if (isNativeValidUnityObject(pTf) && g_api.Component_get_gameObject) {
                void* pGo = g_api.Component_get_gameObject(pTf, nullptr);
                pb.hasParent = isNativeValidUnityObject(pGo) && !isProtectedObject(pGo, localRccInstance, mainCam);
            }
        }
        if (g_api.Transform_get_childCount) {
            pb.childCount = g_api.Transform_get_childCount(selTf, nullptr);
        }
    }

    Vector3 bMin{}, bMax{};
    if (computeHierarchyBounds(selGo, readGcHandle(g_del.selectedColGc), bMin, bMax)) {
        const Vector3 c3[8] = {
            { bMin.x, bMin.y, bMin.z }, { bMax.x, bMin.y, bMin.z },
            { bMax.x, bMin.y, bMax.z }, { bMin.x, bMin.y, bMax.z },
            { bMin.x, bMax.y, bMin.z }, { bMax.x, bMax.y, bMin.z },
            { bMax.x, bMax.y, bMax.z }, { bMin.x, bMax.y, bMax.z }
        };
        int visCnt = 0;
        for (int i = 0; i < 8; ++i) {
            Vector3 sp = worldToScreen(c3[i]);
            pb.cornersX[i]   = sp.x;
            pb.cornersY[i]   = sp.y;
            pb.cornersVis[i] = (sp.z > 0.15f);
            if (pb.cornersVis[i]) visCnt++;
        }
        Vector3 topCenter = { (bMin.x + bMax.x) * 0.5f, bMax.y + 0.35f, (bMin.z + bMax.z) * 0.5f };
        Vector3 spTop = worldToScreen(topCenter);
        pb.labelX = spTop.x;
        pb.labelY = spTop.y;
        pb.labelVis = (spTop.z > 0.15f);
        Vector3 mid = { (bMin.x + bMax.x) * 0.5f, (bMin.y + bMax.y) * 0.5f, (bMin.z + bMax.z) * 0.5f };
        float dx = mid.x - carpos.x, dy = mid.y - carpos.y, dz = mid.z - carpos.z;
        pb.distMeters = sqrtf(dx * dx + dy * dy + dz * dz);
        pb.valid = (visCnt > 0);
    }

    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        g_del.box = pb;
    }
}

inline void drawOverlay() {
    if (!opt_obj_deleter) return;

    ImGuiIO& io = ImGui::GetIO();
    float dispW = io.DisplaySize.x > 1.0f ? io.DisplaySize.x : (float)(screenWidth  > 0 ? screenWidth  : 1920);
    float dispH = io.DisplaySize.y > 1.0f ? io.DisplaySize.y : (float)(screenHeight > 0 ? screenHeight : 1080);
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    if (!dl) return;

    ProjectedBox pb;
    int usw = 1920, ush = 1080, delCnt = 0;
    int tapC = 0; float tapX = 0, tapY = 0; std::string tapName; uint64_t tapUntil = 0;
    std::string toastStr; uint64_t toastUntil = 0; bool toastErr = false;
    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        g_del.uiDispW = dispW;
        g_del.uiDispH = dispH;
        usw = std::max(1, g_del.unitySw);
        ush = std::max(1, g_del.unitySh);
        pb = g_del.box;
        delCnt = g_del.deletedCount;
        tapC = g_del.visTapCount;
        tapX = g_del.visTapX;
        tapY = g_del.visTapY;
        tapName = g_del.visTapName;
        tapUntil = g_del.visTapUntilMs;
        toastStr = g_del.toastText;
        toastUntil = g_del.toastUntilMs;
        toastErr = g_del.toastError;
    }

    uint64_t now = nowMs();
    float s = std::clamp(dispH / 1080.0f, 0.68f, 1.35f);
    float sx = dispW / (float)usw;
    float sy = dispH / (float)ush;

    if (pb.valid && !menu::visible) {
        float pulse = 0.72f + 0.28f * sinf((float)(now % 2000ULL) * 0.006283f);
        ImU32 lineCol  = IM_COL32(255, 72, 92, (int)(245 * pulse));
        ImU32 glowCol  = IM_COL32(255, 50, 75, (int)(90  * pulse));
        ImU32 vertCol  = IM_COL32(255, 220, 225, 240);

        ImVec2 p[8];
        for (int i = 0; i < 8; ++i) {
            p[i] = ImVec2(pb.cornersX[i] * sx, ((float)ush - pb.cornersY[i]) * sy);
        }
        static const int edges[12][2] = {
            {0,1},{1,2},{2,3},{3,0},
            {4,5},{5,6},{6,7},{7,4},
            {0,4},{1,5},{2,6},{3,7}
        };
        for (int e = 0; e < 12; ++e) {
            int a = edges[e][0], b = edges[e][1];
            if (pb.cornersVis[a] && pb.cornersVis[b]) {
                dl->AddLine(p[a], p[b], glowCol, 5.5f * s);
                dl->AddLine(p[a], p[b], lineCol, 2.2f * s);
            }
        }
        for (int i = 0; i < 8; ++i) {
            if (pb.cornersVis[i]) {
                dl->AddCircleFilled(p[i], 3.8f * s, vertCol);
            }
        }

        if (pb.labelVis) {
            float lx = std::clamp(pb.labelX * sx, 90.0f * s, dispW - 90.0f * s);
            float ly = std::clamp(((float)ush - pb.labelY) * sy - 16.0f * s, 95.0f * s, dispH - 60.0f * s);
            char lbl[128];
            if (pb.childCount > 0)
                snprintf(lbl, sizeof(lbl), "%s  (%d эл. • %.0fм)", pb.name.c_str(), pb.childCount, pb.distMeters);
            else
                snprintf(lbl, sizeof(lbl), "%s  (%.0fм)", pb.name.c_str(), pb.distMeters);
            float fs = 16.5f * s;
            ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, lbl);
            float px = 11.0f * s, py = 5.0f * s;
            dl->AddRectFilled(ImVec2(lx - ts.x * 0.5f - px, ly - ts.y * 0.5f - py),
                              ImVec2(lx + ts.x * 0.5f + px, ly + ts.y * 0.5f + py),
                              IM_COL32(28, 12, 18, 215), 10.0f * s);
            dl->AddRect(ImVec2(lx - ts.x * 0.5f - px, ly - ts.y * 0.5f - py),
                        ImVec2(lx + ts.x * 0.5f + px, ly + ts.y * 0.5f + py),
                        IM_COL32(255, 95, 115, 235), 10.0f * s, 0, 1.5f);
            dl->AddText(ImGui::GetFont(), fs, ImVec2(lx - ts.x * 0.5f, ly - ts.y * 0.5f),
                        IM_COL32(255, 255, 255, 250), lbl);
        }
    }

    if (tapC > 0 && tapC < 2 && now < tapUntil && !menu::visible) {
        float rem = std::clamp((float)(tapUntil - now) / 1350.0f, 0.0f, 1.0f);
        float r = (24.0f + (1.0f - rem) * 8.0f) * s;
        dl->AddCircle(ImVec2(tapX, tapY), r, IM_COL32(255, 255, 255, (int)(90 * rem)), 28, 2.5f * s);
        float frac = (float)tapC / 2.0f;
        dl->PathArcTo(ImVec2(tapX, tapY), r, -1.5708f, -1.5708f + frac * 6.28318f, 24);
        dl->PathStroke(IM_COL32(255, 85, 105, (int)(245 * rem)), 0, 3.6f * s);

        char tbuf[96];
        snprintf(tbuf, sizeof(tbuf), "%s  (%d/2)", tapName.c_str(), tapC);
        float fs = 15.5f * s;
        ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, tbuf);
        float tx = std::clamp(tapX - ts.x * 0.5f, 14.0f * s, dispW - ts.x - 14.0f * s);
        float ty = std::max(14.0f * s, tapY - r - ts.y - 12.0f * s);
        dl->AddRectFilled(ImVec2(tx - 9.0f * s, ty - 4.0f * s), ImVec2(tx + ts.x + 9.0f * s, ty + ts.y + 4.0f * s),
                          IM_COL32(14, 18, 26, (int)(205 * rem)), 9.0f * s);
        dl->AddText(ImGui::GetFont(), fs, ImVec2(tx, ty), IM_COL32(255, 255, 255, (int)(245 * rem)), tbuf);
    }

    HudBtnRect newBtns[6];
    if (!menu::visible) {
        if (pb.selected) {

            const char* labels[6] = {
                "Удалить",
                "Без коллизии",
                pb.hasParent ? "Родитель +" : nullptr,
                delCnt > 0 ? "Вернуть" : nullptr,
                nullptr,
                "Отмена"
            };
            int activeIds[6];
            int cnt = 0;
            for (int i = 0; i < 6; ++i) {
                if (labels[i]) activeIds[cnt++] = i;
            }
            float fs = 17.0f * s;
            float btnH = 40.0f * s;
            float gap = 8.0f * s;
            float padX = 14.0f * s;
            float widths[6] = {};
            float totalW = 0.0f;
            for (int k = 0; k < cnt; ++k) {
                int id = activeIds[k];
                ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, labels[id]);
                widths[id] = ts.x + padX * 2.0f;
                totalW += widths[id];
                if (k + 1 < cnt) totalW += gap;
            }
            float dockPadX = 12.0f * s, dockPadY = 8.0f * s;
            float dockW = totalW + dockPadX * 2.0f;
            float dockH = btnH + dockPadY * 2.0f;
            float dx0 = (dispW - dockW) * 0.5f;
            float dy0 = 16.0f * s;

            dl->AddRectFilled(ImVec2(dx0, dy0), ImVec2(dx0 + dockW, dy0 + dockH), IM_COL32(14, 16, 22, 215), 22.0f * s);
            dl->AddRect(ImVec2(dx0, dy0), ImVec2(dx0 + dockW, dy0 + dockH), IM_COL32(255, 95, 115, 160), 22.0f * s, 0, 1.4f);

            float cx = dx0 + dockPadX;
            float cy = dy0 + dockPadY;
            for (int k = 0; k < cnt; ++k) {
                int id = activeIds[k];
                ImU32 bg = (id == 0) ? IM_COL32(220, 46, 66, 235)
                         : (id == 1) ? IM_COL32(115, 68, 225, 220)
                         : (id == 2) ? IM_COL32(36, 128, 235, 215)
                                     : IM_COL32(255, 255, 255, 36);
                ImU32 brd = (id == 0) ? IM_COL32(255, 150, 160, 210) : IM_COL32(255, 255, 255, 78);
                dl->AddRectFilled(ImVec2(cx, cy), ImVec2(cx + widths[id], cy + btnH), bg, 15.0f * s);
                dl->AddRect(ImVec2(cx, cy), ImVec2(cx + widths[id], cy + btnH), brd, 15.0f * s, 0, 1.0f);
                ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, labels[id]);
                dl->AddText(ImGui::GetFont(), fs,
                            ImVec2(cx + (widths[id] - ts.x) * 0.5f, cy + (btnH - ts.y) * 0.5f),
                            IM_COL32(255, 255, 255, 250), labels[id]);
                newBtns[id] = { cx, cy, cx + widths[id], cy + btnH, true };
                cx += widths[id] + gap;
            }
        } else {

            char info[96];
            if (delCnt > 0)
                snprintf(info, sizeof(info), "Удаление объектов (2 тапа) • Удалено: %d", delCnt);
            else
                snprintf(info, sizeof(info), "Удаление объектов • Нажми 2 раза по любому объекту");

            float fs = 15.0f * s;
            float pillH = 34.0f * s;
            ImVec2 its = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, info);
            float uW = 0.0f, rW = 0.0f;
            if (delCnt > 0) {
                uW = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, "Вернуть").x + 20.0f * s;
                rW = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, "Всё").x + 18.0f * s;
            }
            float padX = 12.0f * s, gap = 7.0f * s;
            float dockW = its.x + padX * 2.0f + (delCnt > 0 ? (gap + uW + gap + rW) : 0.0f);
            float dx0 = (dispW - dockW) * 0.5f;
            float dy0 = 14.0f * s;

            dl->AddRectFilled(ImVec2(dx0, dy0), ImVec2(dx0 + dockW, dy0 + pillH), IM_COL32(14, 17, 24, 175), 17.0f * s);
            dl->AddRect(ImVec2(dx0, dy0), ImVec2(dx0 + dockW, dy0 + pillH), IM_COL32(255, 255, 255, 65), 17.0f * s, 0, 1.0f);
            dl->AddText(ImGui::GetFont(), fs, ImVec2(dx0 + padX, dy0 + (pillH - its.y) * 0.5f), IM_COL32(235, 242, 255, 235), info);

            if (delCnt > 0) {
                float bx = dx0 + padX + its.x + gap;
                float by = dy0 + 3.0f * s;
                float bh = pillH - 6.0f * s;

                dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + uW, by + bh), IM_COL32(36, 128, 235, 200), 13.0f * s);
                ImVec2 uts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, "Вернуть");
                dl->AddText(ImGui::GetFont(), fs, ImVec2(bx + (uW - uts.x) * 0.5f, by + (bh - uts.y) * 0.5f), IM_COL32(255, 255, 255, 245), "Вернуть");
                newBtns[3] = { bx, by, bx + uW, by + bh, true };
                bx += uW + gap;

                dl->AddRectFilled(ImVec2(bx, by), ImVec2(bx + rW, by + bh), IM_COL32(255, 255, 255, 36), 13.0f * s);
                ImVec2 rts = ImGui::GetFont()->CalcTextSizeA(fs, FLT_MAX, 0.0f, "Всё");
                dl->AddText(ImGui::GetFont(), fs, ImVec2(bx + (rW - rts.x) * 0.5f, by + (bh - rts.y) * 0.5f), IM_COL32(255, 255, 255, 245), "Всё");
                newBtns[4] = { bx, by, bx + rW, by + bh, true };
            }
        }
    }
    {
        std::lock_guard<std::mutex> lk(g_del.mtx);
        for (int i = 0; i < 6; ++i) g_del.btns[i] = newBtns[i];
    }

    if (!toastStr.empty() && now < toastUntil) {
        float rem = std::clamp((float)(toastUntil - now) * 0.0025f, 0.0f, 1.0f);
        float tfs = 18.0f * s;
        ImVec2 tts = ImGui::GetFont()->CalcTextSizeA(tfs, FLT_MAX, 0.0f, toastStr.c_str());
        float tx0 = (dispW - tts.x) * 0.5f - 16.0f * s;
        float ty0 = dispH * 0.82f;
        ImU32 brd = toastErr ? IM_COL32(255, 110, 110, (int)(220 * rem)) : IM_COL32(110, 210, 255, (int)(220 * rem));
        dl->AddRectFilled(ImVec2(tx0, ty0), ImVec2(tx0 + tts.x + 32.0f * s, ty0 + tts.y + 14.0f * s),
                          IM_COL32(14, 18, 28, (int)(225 * rem)), 14.0f * s);
        dl->AddRect(ImVec2(tx0, ty0), ImVec2(tx0 + tts.x + 32.0f * s, ty0 + tts.y + 14.0f * s),
                    brd, 14.0f * s, 0, 1.4f);
        dl->AddText(ImGui::GetFont(), tfs, ImVec2(tx0 + 16.0f * s, ty0 + 7.0f * s),
                    IM_COL32(255, 255, 255, (int)(255 * rem)), toastStr.c_str());
    }
}

}

inline void resetMapObjectDeleterOnRoomExit() {
    map_obj_deleter::onRoomExit();
}

#endif
