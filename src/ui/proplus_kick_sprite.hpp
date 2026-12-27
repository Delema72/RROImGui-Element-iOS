#pragma once
#include "../ios_compat.hpp"
#include <chrono>
#include <cmath>
#include "config.hpp"
#include "watermark.hpp"

namespace proplus_kick_ui {

extern const unsigned char kProPlusKickSpritePng[617099];

inline ImTextureID s_kickSpriteTex = nullptr;
inline int         s_kickSpriteW   = 960;
inline int         s_kickSpriteH   = 540;

inline void ensureSpriteTexture() {
    if (s_kickSpriteTex != nullptr) return;
    int w = 0, h = 0, ch = 0;
    unsigned char* px = stbi_load_from_memory(
        kProPlusKickSpritePng,
        static_cast<int>(sizeof(kProPlusKickSpritePng)),
        &w, &h, &ch, 4
    );
    if (!px || w <= 0 || h <= 0) return;
    void* mtlTex = RRO_CreateMetalTextureFromRGBA(px, w, h);
    if (mtlTex) {
        s_kickSpriteTex = reinterpret_cast<ImTextureID>(mtlTex);
        s_kickSpriteW   = w;
        s_kickSpriteH   = h;
    }
    stbi_image_free(px);
}

inline void render() {
    long long untilMs = g_proplus_kicked_until_ms.load(std::memory_order_acquire);
    if (untilMs <= 0) return;

    long long nowMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
    long long remMs = untilMs - nowMs;
    if (remMs <= 0) {
        g_proplus_kicked_until_ms.store(0, std::memory_order_relaxed);
        return;
    }

    ensureSpriteTexture();
    ImGuiIO& io = ImGui::GetIO();
    float screenW = io.DisplaySize.x;
    float screenH = io.DisplaySize.y;
    if (screenW <= 1.0f || screenH <= 1.0f) return;

    ImDrawList* dl = ImGui::GetForegroundDrawList();
    if (!dl) dl = ImGui::GetBackgroundDrawList();
    if (!dl) return;

    constexpr float kTotalMs = 5000.0f;
    float elapsedMs = kTotalMs - static_cast<float>(remMs);
    if (elapsedMs < 0.0f) elapsedMs = 0.0f;

    float fadeIn  = (elapsedMs < 220.0f) ? (elapsedMs / 220.0f) : 1.0f;
    float fadeOut = (remMs < 400LL) ? (static_cast<float>(remMs) / 400.0f) : 1.0f;
    float alpha   = (fadeIn < fadeOut) ? fadeIn : fadeOut;
    if (alpha < 0.0f) alpha = 0.0f;
    if (alpha > 1.0f) alpha = 1.0f;

    float popScale = 1.0f;
    if (elapsedMs < 240.0f) {
        float t = elapsedMs / 240.0f;
        float inv = 1.0f - t;
        popScale = 0.84f + 0.16f * (1.0f - inv * inv * inv);
    }

    float sc = screenW / 1920.0f;
    float targetW = 760.0f * sc;
    if (targetW > screenW * 0.68f) targetW = screenW * 0.68f;
    if (targetW < 340.0f) targetW = 340.0f;
    float aspect = (s_kickSpriteW > 0 && s_kickSpriteH > 0)
        ? (static_cast<float>(s_kickSpriteH) / static_cast<float>(s_kickSpriteW))
        : (540.0f / 960.0f);
    float drawW = targetW * popScale;
    float drawH = drawW * aspect;

    float cx = screenW * 0.5f;
    float cy = screenH * 0.44f;
    float x0 = cx - drawW * 0.5f;
    float y0 = cy - drawH * 0.5f;
    float x1 = cx + drawW * 0.5f;
    float y1 = cy + drawH * 0.5f;

    // Subtle dark screen vignette scrim while banner is visible
    dl->AddRectFilled(
        ImVec2(0.0f, 0.0f),
        ImVec2(screenW, screenH),
        IM_COL32(4, 4, 10, static_cast<int>(105.0f * alpha))
    );

    if (s_kickSpriteTex != nullptr) {
        ImU32 imgTint = IM_COL32(255, 255, 255, static_cast<int>(255.0f * alpha));
        dl->AddImage(
            s_kickSpriteTex,
            ImVec2(x0, y0), ImVec2(x1, y1),
            ImVec2(0.0f, 0.0f), ImVec2(1.0f, 1.0f),
            imgTint
        );
    }

    // Animated 5s gold-purple timer bar under sprite + optional kicker nickname
    float frac = static_cast<float>(remMs) / kTotalMs;
    if (frac < 0.0f) frac = 0.0f;
    if (frac > 1.0f) frac = 1.0f;

    float barW = drawW * 0.72f;
    float barH = 6.0f * sc;
    if (barH < 4.0f) barH = 4.0f;
    float bx0 = cx - barW * 0.5f;
    float by0 = y1 + 12.0f * sc;
    float bx1 = bx0 + barW;
    float by1 = by0 + barH;

    dl->AddRectFilled(
        ImVec2(bx0, by0), ImVec2(bx1, by1),
        IM_COL32(18, 16, 28, static_cast<int>(210.0f * alpha)),
        barH * 0.5f
    );
    if (frac > 0.005f) {
        dl->AddRectFilledMultiColor(
            ImVec2(bx0, by0), ImVec2(bx0 + barW * frac, by1),
            IM_COL32(255, 200, 60, static_cast<int>(245.0f * alpha)),
            IM_COL32(190, 95, 255, static_cast<int>(245.0f * alpha)),
            IM_COL32(190, 95, 255, static_cast<int>(245.0f * alpha)),
            IM_COL32(255, 200, 60, static_cast<int>(245.0f * alpha))
        );
    }

    ImFont* font = watermark::espFont ? watermark::espFont : ImGui::GetFont();
    if (font) {
        std::string byNick;
        {
            std::lock_guard<std::mutex> lk(g_proplus_kicked_mtx);
            byNick = g_proplus_kicked_by_nick;
        }
        char capBuf[160];
        int secLeft = static_cast<int>((remMs + 999LL) / 1000LL);
        if (secLeft < 1) secLeft = 1;
        if (!byNick.empty()) {
            snprintf(capBuf, sizeof(capBuf), "Кикнул: %s  (%dс)", byNick.c_str(), secLeft);
        } else {
            snprintf(capBuf, sizeof(capBuf), OBF_STR("PRO+ Override  (%dс)"), secLeft);
        }
        float fs = 21.0f * sc;
        if (fs < 15.0f) fs = 15.0f;
        ImVec2 tsz = font->CalcTextSizeA(fs, FLT_MAX, 0.0f, capBuf);
        ImVec2 tpos(cx - tsz.x * 0.5f, by1 + 8.0f * sc);
        dl->AddText(font, fs, ImVec2(tpos.x, tpos.y + 1.5f), IM_COL32(0, 0, 0, static_cast<int>(210.0f * alpha)), capBuf);
        dl->AddText(font, fs, tpos, IM_COL32(255, 225, 130, static_cast<int>(240.0f * alpha)), capBuf);
    }
}

} // namespace proplus_kick_ui
