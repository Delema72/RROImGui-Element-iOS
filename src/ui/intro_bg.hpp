#pragma once

#include <cstdint>
#include <cstring>
#include <string>

#include "intro_bg_data.hpp"
#include "../KittyMemory/KittyMemory.h"

namespace intro_bg {

struct Api {
    bool (*isValidObj)(void* obj) = nullptr;
    void* (*findClass)(const char* ns, const char* name) = nullptr;
    void* (*findType)(const char* ns, const char* name) = nullptr;

    void* (*il2cppObjectNew)(void* klass) = nullptr;
    void* (*il2cppArrayNew)(void* elemKlass, size_t len) = nullptr;

    uint32_t (*gcNew)(void* obj, bool pinned) = nullptr;
    void* (*gcGet)(uint32_t handle) = nullptr;

    void* (*objFindObjectsOfType)(void* typeObj, bool includeInactive) = nullptr;
    void (*objSetHideFlags)(void* obj, int flags) = nullptr;
    std::string (*objGetNameStr)(void* obj) = nullptr;

    void (*tex2dCtor4)(void* tex, int w, int h, int fmt, bool mipChain) = nullptr;
    void (*texSetFilterMode)(void* tex, int mode) = nullptr;
    void (*texSetWrapMode)(void* tex, int mode) = nullptr;
    bool (*loadImage)(void* tex, void* byteArr, void* methodInfo) = nullptr;

    void* (*uiTexGetMainTexture)(void* uiTex, void* methodInfo) = nullptr;
    void (*uiTexSetMainTexture)(void* uiTex, void* tex, void* methodInfo) = nullptr;
};

inline Api g_api{};

namespace detail {

inline uint32_t g_customTexGc = 0;
inline void* g_appliedIntroInstance = nullptr;
inline void* g_appliedUiTexture = nullptr;

inline void* getOrCreateCustomTexture() {
    if (g_customTexGc && g_api.gcGet) {
        void* cached = g_api.gcGet(g_customTexGc);
        if (cached && g_api.isValidObj && g_api.isValidObj(cached)) {
            return cached;
        }
        g_customTexGc = 0;
    }

    if (!g_api.findClass || !g_api.il2cppObjectNew || !g_api.il2cppArrayNew ||
        !g_api.tex2dCtor4 || !g_api.loadImage) {
        return nullptr;
    }

    void* texKlass = g_api.findClass("UnityEngine", "Texture2D");
    void* byteKlass = g_api.findClass("System", "Byte");
    if (!texKlass || !byteKlass) return nullptr;

    void* tex = g_api.il2cppObjectNew(texKlass);
    if (!tex) return nullptr;

    g_api.tex2dCtor4(tex, 4, 4, 4, false);

    void* byteArr = g_api.il2cppArrayNew(byteKlass, kIntroBgJpgLen);
    if (!byteArr) return nullptr;
    std::memcpy(reinterpret_cast<uint8_t*>(byteArr) + 0x20, kIntroBgJpg, kIntroBgJpgLen);

    if (!g_api.loadImage(tex, byteArr, nullptr)) return nullptr;

    if (g_api.texSetFilterMode) g_api.texSetFilterMode(tex, 1);
    if (g_api.texSetWrapMode)   g_api.texSetWrapMode(tex, 1);
    if (g_api.objSetHideFlags)  g_api.objSetHideFlags(tex, 52);

    if (g_api.gcNew) {
        g_customTexGc = g_api.gcNew(tex, false);
    }
    return tex;
}

}

inline void apply(void* introInstance) {
    if (!g_api.isValidObj || !g_api.findType || !g_api.objFindObjectsOfType ||
        !g_api.objGetNameStr || !g_api.uiTexGetMainTexture || !g_api.uiTexSetMainTexture) {
        return;
    }

    if (introInstance && introInstance == detail::g_appliedIntroInstance &&
        detail::g_appliedUiTexture && g_api.isValidObj(detail::g_appliedUiTexture)) {
        void* customTex = (detail::g_customTexGc && g_api.gcGet) ? g_api.gcGet(detail::g_customTexGc) : nullptr;
        if (customTex && g_api.uiTexGetMainTexture(detail::g_appliedUiTexture, nullptr) == customTex) {
            return;
        }
    }

    void* customTex = detail::getOrCreateCustomTexture();
    if (!customTex || !g_api.isValidObj(customTex)) return;

    void* uiTexType = g_api.findType("", "UITexture");
    if (!uiTexType) return;

    void* arr = g_api.objFindObjectsOfType(uiTexType, true);
    if (!arr) return;

    int32_t len = 0;
    if (KittyMemory::memRead(&len, reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(arr) + 0x18), sizeof(len)) != KittyMemory::SUCCESS) {
        return;
    }
    if (len <= 0 || len > 64) return;

    bool replacedAny = false;
    for (int32_t i = 0; i < len; ++i) {
        void* uiTex = nullptr;
        if (KittyMemory::memRead(&uiTex, reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(arr) + 0x20 + i * sizeof(void*)), sizeof(uiTex)) != KittyMemory::SUCCESS) {
            continue;
        }
        if (!uiTex || !g_api.isValidObj(uiTex)) continue;

        void* curTex = g_api.uiTexGetMainTexture(uiTex, nullptr);
        if (curTex == customTex) {
            detail::g_appliedUiTexture = uiTex;
            replacedAny = true;
            continue;
        }
        if (!curTex || !g_api.isValidObj(curTex)) continue;

        if (g_api.objGetNameStr(curTex) == "Desert_RUS") {
            g_api.uiTexSetMainTexture(uiTex, customTex, nullptr);
            detail::g_appliedUiTexture = uiTex;
            replacedAny = true;
        }
    }

    if (replacedAny && introInstance) {
        detail::g_appliedIntroInstance = introInstance;
    }
}

}
