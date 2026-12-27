#import "il2cpp_resolver.hpp"
#include "startup_diagnostics.hpp"
#import "ios_compat.hpp"
#import <Foundation/Foundation.h>
#include <dlfcn.h>
#include <string.h>
#include <string>
#include <unordered_map>
#include <mutex>
#include <atomic>

namespace il2cpp_res {

static void* (*p_domain_get)(void) = nullptr;
static void* (*p_thread_attach)(void*) = nullptr;
static void (*p_thread_detach)(void*) = nullptr;
static void** (*p_get_assemblies)(void*, size_t*) = nullptr;
static void* (*p_asm_get_image)(void*) = nullptr;
static const char* (*p_image_get_name)(void*) = nullptr;
static void* (*p_class_from_name)(void*, const char*, const char*) = nullptr;
static void* (*p_class_get_method_from_name)(void*, const char*, int) = nullptr;
static void* (*p_class_get_methods)(void*, void**) = nullptr;
static const char* (*p_method_get_name)(void*) = nullptr;
static uint32_t (*p_method_get_param_count)(void*) = nullptr;
static void* (*p_method_get_param)(void*, uint32_t) = nullptr;
static char* (*p_type_get_name)(void*) = nullptr;
static void  (*p_free)(void*) = nullptr;
static void* (*p_class_get_field_from_name)(void*, const char*) = nullptr;
static size_t (*p_field_get_offset)(void*) = nullptr;
static void  (*p_field_static_get_value)(void*, void*) = nullptr;
static void* (*p_string_new)(const char*) = nullptr;
static size_t (*p_image_get_class_count)(void*) = nullptr;
static void* (*p_image_get_class)(void*, size_t) = nullptr;
static const char* (*p_class_get_name)(void*) = nullptr;
static const char* (*p_class_get_namespace)(void*) = nullptr;

static std::atomic<bool> g_ready{false};
static std::atomic<bool> g_runtimeAllowed{false};
static void* (*p_get_corlib)(void) = nullptr;
static void* g_domain = nullptr;
static std::mutex g_mu;
static std::unordered_map<std::string, void*> g_classCache;
static std::unordered_map<std::string, void*> g_methodCache;

static void* findIl2CppHandle() {
    void* h = RTLD_DEFAULT;
    if (dlsym(h, "il2cpp_domain_get")) return h;
    // Never load Unity as a side effect of resolving a method.
    static void* uh = nullptr;
    if (!uh) uh = dlopen("@executable_path/Frameworks/UnityFramework.framework/UnityFramework", RTLD_NOLOAD | RTLD_NOW);
    if (uh && dlsym(uh, "il2cpp_domain_get")) return uh;
    return nullptr;
}

void allowRuntimeInitialization() {
    g_runtimeAllowed.store(true, std::memory_order_release);
}

bool init() {
    // Static constructors must not enter IL2CPP, even if its image is already mapped.
    if (!g_runtimeAllowed.load(std::memory_order_acquire)) return false;
    std::lock_guard<std::mutex> lk(g_mu);
    if (g_ready) return true;
    void* h = findIl2CppHandle();
    if (!h) return false;

    p_get_corlib = reinterpret_cast<decltype(p_get_corlib)>(dlsym(h, "il2cpp_get_corlib"));
    p_domain_get               = reinterpret_cast<decltype(p_domain_get)>(dlsym(h, "il2cpp_domain_get"));
    p_thread_detach = reinterpret_cast<decltype(p_thread_detach)>(dlsym(h, "il2cpp_thread_detach"));
    p_thread_attach            = reinterpret_cast<decltype(p_thread_attach)>(dlsym(h, "il2cpp_thread_attach"));
    p_get_assemblies           = reinterpret_cast<decltype(p_get_assemblies)>(dlsym(h, "il2cpp_domain_get_assemblies"));
    p_asm_get_image            = reinterpret_cast<decltype(p_asm_get_image)>(dlsym(h, "il2cpp_assembly_get_image"));
    p_image_get_name           = reinterpret_cast<decltype(p_image_get_name)>(dlsym(h, "il2cpp_image_get_name"));
    p_class_from_name          = reinterpret_cast<decltype(p_class_from_name)>(dlsym(h, "il2cpp_class_from_name"));
    p_class_get_method_from_name = reinterpret_cast<decltype(p_class_get_method_from_name)>(dlsym(h, "il2cpp_class_get_method_from_name"));
    p_class_get_methods        = reinterpret_cast<decltype(p_class_get_methods)>(dlsym(h, "il2cpp_class_get_methods"));
    p_method_get_name          = reinterpret_cast<decltype(p_method_get_name)>(dlsym(h, "il2cpp_method_get_name"));
    p_method_get_param_count   = reinterpret_cast<decltype(p_method_get_param_count)>(dlsym(h, "il2cpp_method_get_param_count"));
    p_method_get_param         = reinterpret_cast<decltype(p_method_get_param)>(dlsym(h, "il2cpp_method_get_param"));
    p_type_get_name            = reinterpret_cast<decltype(p_type_get_name)>(dlsym(h, "il2cpp_type_get_name"));
    p_free                     = reinterpret_cast<decltype(p_free)>(dlsym(h, "il2cpp_free"));
    p_class_get_field_from_name = reinterpret_cast<decltype(p_class_get_field_from_name)>(dlsym(h, "il2cpp_class_get_field_from_name"));
    p_field_get_offset         = reinterpret_cast<decltype(p_field_get_offset)>(dlsym(h, "il2cpp_field_get_offset"));
    p_field_static_get_value   = reinterpret_cast<decltype(p_field_static_get_value)>(dlsym(h, "il2cpp_field_static_get_value"));
    p_string_new               = reinterpret_cast<decltype(p_string_new)>(dlsym(h, "il2cpp_string_new"));
    p_image_get_class_count    = reinterpret_cast<decltype(p_image_get_class_count)>(dlsym(h, "il2cpp_image_get_class_count"));
    p_image_get_class          = reinterpret_cast<decltype(p_image_get_class)>(dlsym(h, "il2cpp_image_get_class"));
    p_class_get_name           = reinterpret_cast<decltype(p_class_get_name)>(dlsym(h, "il2cpp_class_get_name"));
    p_class_get_namespace      = reinterpret_cast<decltype(p_class_get_namespace)>(dlsym(h, "il2cpp_class_get_namespace"));

    if (!p_get_corlib || !p_domain_get || !p_thread_attach || !p_thread_detach || !p_get_assemblies || !p_asm_get_image || !p_class_from_name) return false;
    RRO_DiagnosticsStage("resolver: probing corlib");
    if (!p_get_corlib()) return false;
    RRO_DiagnosticsStage("resolver: probing domain");
    void* domain = p_domain_get();
    if (!domain) return false;
    size_t count = 0;
    RRO_DiagnosticsStage("resolver: probing assemblies");
    void** asms = p_get_assemblies(domain, &count);
    if (!asms || count == 0) return false;
    RRO_DiagnosticsStage("resolver: attaching thread");
    if (!p_thread_attach(domain)) return false;

    g_domain = domain;
    RRO_DiagnosticsStage("resolver: ready");
    g_ready.store(true, std::memory_order_release);
    return true;
}

bool isReady() {
    return g_ready || init();
}

void* threadAttach() {
    if (!isReady() || !p_thread_attach || !g_domain) return nullptr;
    return p_thread_attach(g_domain);
}

void threadDetach(void* thread) {
    if (thread && p_thread_detach) {
        RRO_DiagnosticsStage("worker detaching from IL2CPP");
        p_thread_detach(thread);
        RRO_DiagnosticsStage("worker detached from IL2CPP");
    }
}

bool stringNewAvailable() {
    return isReady() && p_string_new != nullptr;
}

void* stringNew(const char* utf8) {
    if (!isReady() || !p_string_new || !utf8) return nullptr;
    return p_string_new(utf8);
}

static void* findClassUnlocked(const char* assemblyName, const char* ns, const char* name) {
    if (!name || !*name) return nullptr;
    std::string key = std::string(assemblyName ? assemblyName : "") + "|" + (ns ? ns : "") + "|" + name;
    auto it = g_classCache.find(key);
    if (it != g_classCache.end()) return it->second;

    size_t count = 0;
    void** asms = p_get_assemblies(g_domain, &count);
    if (!asms) return nullptr;

    const char* targetNs = ns ? ns : "";
    for (size_t i = 0; i < count; ++i) {
        void* img = p_asm_get_image(asms[i]);
        if (!img) continue;
        if (assemblyName && *assemblyName) {
            const char* imgName = p_image_get_name ? p_image_get_name(img) : nullptr;
            if (!imgName || strcmp(imgName, assemblyName) != 0) continue;
        }
        void* k = p_class_from_name(img, targetNs, name);
        if (k) {
            g_classCache[key] = k;
            return k;
        }
        // If ns was nullptr/empty and class has a namespace, fallback scan by name
        if ((!ns || !*ns) && p_image_get_class_count && p_image_get_class && p_class_get_name) {
            size_t cc = p_image_get_class_count(img);
            for (size_t c = 0; c < cc; ++c) {
                void* ck = p_image_get_class(img, c);
                if (!ck) continue;
                const char* cn = p_class_get_name(ck);
                if (cn && strcmp(cn, name) == 0) {
                    g_classCache[key] = ck;
                    return ck;
                }
            }
        }
    }
    return nullptr;
}

void* getClass(const char* ns, const char* name) {
    if (!isReady()) return nullptr;
    std::lock_guard<std::mutex> lk(g_mu);
    return findClassUnlocked(nullptr, ns, name);
}

void* getClassInAssembly(const char* assemblyName, const char* ns, const char* name) {
    if (!isReady()) return nullptr;
    std::lock_guard<std::mutex> lk(g_mu);
    return findClassUnlocked(assemblyName, ns, name);
}

static inline void* methodPtrFromInfo(void* methodInfo) {
    if (!methodInfo) return nullptr;
    void* ptr = nullptr;
    if (KittyMemory::memRead(&ptr, methodInfo, sizeof(void*)) != KittyMemory::SUCCESS) return nullptr;
    return ptr;
}

void* resolveMethod(const char* ns, const char* cls, const char* method, int paramCount) {
    return resolveMethodInAssembly(nullptr, ns, cls, method, paramCount);
}

void* resolveMethodInAssembly(const char* assemblyName, const char* ns, const char* cls, const char* method, int paramCount) {
    if (!isReady() || !cls || !method) return nullptr;
    std::lock_guard<std::mutex> lk(g_mu);
    std::string key = std::string(assemblyName ? assemblyName : "") + "|" + (ns ? ns : "") + "|" + cls + "::" + method + "#" + std::to_string(paramCount);
    auto it = g_methodCache.find(key);
    if (it != g_methodCache.end()) return it->second;

    void* k = findClassUnlocked(assemblyName, ns, cls);
    if (!k) return nullptr;

    void* m = nullptr;
    if (paramCount >= 0 && p_class_get_method_from_name) {
        m = p_class_get_method_from_name(k, method, paramCount);
    } else if (p_class_get_methods && p_method_get_name) {
        void* iter = nullptr;
        while ((m = p_class_get_methods(k, &iter))) {
            const char* mn = p_method_get_name(m);
            if (mn && strcmp(mn, method) == 0) {
                if (paramCount < 0 || !p_method_get_param_count || (int)p_method_get_param_count(m) == paramCount)
                    break;
            }
        }
    }
    void* ptr = methodPtrFromInfo(m);
    if (ptr) g_methodCache[key] = ptr;
    return ptr;
}

void* resolveMethodSig(const char* ns, const char* cls, const char* method, int paramCount, const char* paramTypesSubstr) {
    if (!isReady() || !cls || !method) return nullptr;
    std::lock_guard<std::mutex> lk(g_mu);
    void* k = findClassUnlocked(nullptr, ns, cls);
    if (!k || !p_class_get_methods || !p_method_get_name) return nullptr;

    void* iter = nullptr;
    void* m = nullptr;
    while ((m = p_class_get_methods(k, &iter))) {
        const char* mn = p_method_get_name(m);
        if (!mn || strcmp(mn, method) != 0) continue;
        uint32_t pc = p_method_get_param_count ? p_method_get_param_count(m) : 0;
        if (paramCount >= 0 && (int)pc != paramCount) continue;
        if (!paramTypesSubstr || !*paramTypesSubstr) {
            return methodPtrFromInfo(m);
        }
        std::string sig;
        for (uint32_t i = 0; i < pc; ++i) {
            if (i > 0) sig += ",";
            void* pt = p_method_get_param ? p_method_get_param(m, i) : nullptr;
            char* tn = (pt && p_type_get_name) ? p_type_get_name(pt) : nullptr;
            if (tn) {
                sig += tn;
                if (p_free) p_free(tn);
            }
        }
        if (sig.find(paramTypesSubstr) != std::string::npos) {
            return methodPtrFromInfo(m);
        }
    }
    return nullptr;
}

int32_t resolveFieldOffset(const char* ns, const char* cls, const char* fieldName) {
    if (!isReady() || !cls || !fieldName || !p_class_get_field_from_name || !p_field_get_offset) return -1;
    void* k = getClass(ns, cls);
    if (!k) return -1;
    void* f = p_class_get_field_from_name(k, fieldName);
    if (!f) return -1;
    return static_cast<int32_t>(p_field_get_offset(f));
}

void* getStaticFieldPtr(const char* ns, const char* cls, const char* fieldName) {
    if (!isReady() || !cls || !fieldName || !p_class_get_field_from_name || !p_field_static_get_value) return nullptr;
    void* k = getClass(ns, cls);
    if (!k) return nullptr;
    void* f = p_class_get_field_from_name(k, fieldName);
    if (!f) return nullptr;
    void* val = nullptr;
    p_field_static_get_value(f, &val);
    return val;
}

bool hookMethod(const char* ns, const char* cls, const char* method, int paramCount, void* hookFn, void** origFn) {
    void* ptr = resolveMethod(ns, cls, method, paramCount);
    if (!ptr || !hookFn) return false;
    return DobbyHook(ptr, hookFn, origFn) == 0;
}

bool hookMethodSig(const char* ns, const char* cls, const char* method, int paramCount, const char* paramTypesSubstr, void* hookFn, void** origFn) {
    void* ptr = resolveMethodSig(ns, cls, method, paramCount, paramTypesSubstr);
    if (!ptr || !hookFn) return false;
    return DobbyHook(ptr, hookFn, origFn) == 0;
}

} // namespace il2cpp_res
