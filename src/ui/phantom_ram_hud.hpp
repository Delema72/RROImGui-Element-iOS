#pragma once

#include "imgui.h"
#include "config.hpp"
#include "watermark.hpp"
#include "auth_guard.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>

namespace phantom_ram_hud {

    inline ImU32 withAlpha(ImU32 col, int alpha) {
        if (alpha < 0) alpha = 0;
        if (alpha > 255) alpha = 255;
        return (col & 0x00FFFFFFu) | ((ImU32)alpha << 24);
    }

    inline ImU32 scaleAlpha(ImU32 col, float factor) {
        int baseA = (int)((col >> 24) & 0xFF);
        int a = (int)roundf((float)baseA * factor);
        return withAlpha(col, a);
    }

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline void drawGripDots(ImDrawList* dl, float cx, float cy, float sc, ImU32 col) {
        float dx = 4.2f * sc;
        float dy = 4.2f * sc;
        float dotR = 1.5f * sc;
        for (int c = -1; c <= 0; c++) {
            for (int r = -1; r <= 1; r++) {
                dl->AddCircleFilled(ImVec2(cx + (c + 0.5f) * dx, cy + r * dy), dotR, col, 8);
            }
        }
    }

    inline void addIconCentered(ImDrawList* dl, ImFont* iconF, ImFont* textF, float sz,
                                float cx, float cy, ImU32 col, const char* glyph) {
        ImFont* f = iconF ? iconF : textF;
        if (!f || !glyph) return;
        ImVec2 isz = f->CalcTextSizeA(sz, FLT_MAX, 0.0f, glyph);
        dl->AddText(f, sz, ImVec2(cx - isz.x * 0.5f, cy - isz.y * 0.5f), col, glyph);
    }

    inline void render() {
        static float s_pipAlpha = 0.0f;

        ImGuiIO& io = ImGui::GetIO();
        float dt = io.DeltaTime;
        if (dt <= 0.0f || dt > 0.25f) dt = 0.016f;
        float kStep = std::min(1.0f, dt * 14.0f);

        bool menuBlocking = menu::visible || g_show_version_dialog || g_show_key_dialog || g_show_token_dialog;
        int targetVid = phantom_ram_pip::g_targetViewId.load(std::memory_order_relaxed);
        bool activePip = opt_phantom_ram_active && opt_phantom_ram_spectate &&
                       isProPlusAuthorized() && !opt_drone_enabled &&
                       !menuBlocking && targetVid > 0;

        s_pipAlpha += ((activePip ? 1.0f : 0.0f) - s_pipAlpha) * kStep;

        if (!activePip) {
            phantom_ram_pip::g_pipValid.store(false, std::memory_order_release);
            std::lock_guard<std::mutex> lk(phantom_ram_pip::g_uiMutex);
            phantom_ram_pip::g_pipRect = {};
            phantom_ram_pip::g_pipCloseRect = {};
        }

        if (s_pipAlpha < 0.02f || !activePip) return;

        float dispW = io.DisplaySize.x;
        float dispH = io.DisplaySize.y;
        if (dispW <= 1.0f || dispH <= 1.0f) return;

        float sc = dispH / 1080.0f;
        if (sc < 0.72f) sc = 0.72f;
        if (sc > 1.45f) sc = 1.45f;

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        ImFont* textF = watermark::espFont ? watermark::espFont : ImGui::GetFont();
        ImFont* iconF = watermark::iconFont ? watermark::iconFont : textF;
        if (!textF) return;

        std::string nick;
        {
            std::lock_guard<std::mutex> lk(phantom_ram_pip::g_uiMutex);
            nick = phantom_ram_pip::g_uiNick;
        }
        if (nick.empty()) nick = "Цель";

        ThemeColors theme = get_current_theme();
        ImU32 pvAcc = podval_ui::activeAccentCol(theme, 1.0f);
        ImU32 surfaceCol = IM_COL32(13, 13, 16, 232);
        ImU32 borderCol  = IM_COL32(255, 255, 255, 44);
        ImU32 dangerCol  = IM_COL32(255, 92, 96, 255);

        float viewW = clampf(dispW * 0.25f, 240.0f * sc, 440.0f * sc);
        float viewH = viewW * 0.62f;
        float hdrH  = 30.0f * sc;
        float pad   = 3.0f * sc;
        float pipW  = viewW + pad * 2.0f;
        float pipH  = hdrH + viewH + pad;
        float margin = 12.0f * sc;

        float px = (opt_pram_pip_x >= 0.0f) ? opt_pram_pip_x : (dispW - pipW - 24.0f * sc);
        float py = (opt_pram_pip_y >= 0.0f) ? opt_pram_pip_y : (135.0f * sc);
        px = clampf(px, margin, std::max(margin, dispW - pipW - margin));
        py = clampf(py, margin, std::max(margin, dispH - pipH - margin));

        phantom_ram_pip::HudRect newPipRect = { px, py, px + pipW, py + pipH };
        phantom_ram_pip::HudRect newPipViewRect = { px + pad, py + hdrH, px + pipW - pad, py + hdrH + viewH };

        float closeW = 26.0f * sc;
        float closeH = 22.0f * sc;
        float ctrlY1 = py + (hdrH - closeH) * 0.5f;
        phantom_ram_pip::HudRect newPipCloseRect = { px + pipW - 6.0f * sc - closeW, ctrlY1, px + pipW - 6.0f * sc, ctrlY1 + closeH };

        float vx = newPipViewRect.x1;
        float vy = newPipViewRect.y1;
        float vw = newPipViewRect.x2 - newPipViewRect.x1;
        float vh = newPipViewRect.y2 - newPipViewRect.y1;
        float nx = clampf(vx / dispW, 0.005f, 0.95f);
        float ny = clampf(1.0f - (vy + vh) / dispH, 0.005f, 0.95f);
        float nw = clampf(vw / dispW, 0.04f, 0.99f - nx);
        float nh = clampf(vh / dispH, 0.04f, 0.99f - ny);

        phantom_ram_pip::g_pipNormX.store(nx, std::memory_order_relaxed);
        phantom_ram_pip::g_pipNormY.store(ny, std::memory_order_relaxed);
        phantom_ram_pip::g_pipNormW.store(nw, std::memory_order_relaxed);
        phantom_ram_pip::g_pipNormH.store(nh, std::memory_order_relaxed);
        phantom_ram_pip::g_pipValid.store(true, std::memory_order_release);

        const auto& pr = newPipRect;
        const auto& vr = newPipViewRect;
        float rad = 10.0f * sc;
        bool pDrag = phantom_ram_pip::g_pipDragging.load(std::memory_order_relaxed);

        dl->AddRectFilled(ImVec2(pr.x1, pr.y1), ImVec2(pr.x2, vr.y1),
                          scaleAlpha(surfaceCol, 0.94f * s_pipAlpha), rad, ImDrawFlags_RoundCornersTop);
        dl->AddRectFilled(ImVec2(pr.x1, vr.y1), ImVec2(vr.x1 + 0.5f, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_pipAlpha));
        dl->AddRectFilled(ImVec2(vr.x2 - 0.5f, vr.y1), ImVec2(pr.x2, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_pipAlpha));
        dl->AddRectFilled(ImVec2(pr.x1, vr.y2 - 0.5f), ImVec2(pr.x2, pr.y2), scaleAlpha(surfaceCol, 0.94f * s_pipAlpha),
                          3.0f * sc, ImDrawFlags_RoundCornersBottom);

        dl->AddLine(ImVec2(pr.x1, vr.y1), ImVec2(pr.x2, vr.y1),
                    scaleAlpha(pDrag ? pvAcc : borderCol, s_pipAlpha), 1.0f * sc);
        dl->AddRect(ImVec2(pr.x1, pr.y1), ImVec2(pr.x2, pr.y2),
                    scaleAlpha(pDrag ? pvAcc : borderCol, s_pipAlpha), 6.0f * sc, 0, 1.4f * sc);

        float bArm = std::min(vw, vh) * 0.085f;
        float bPad = 7.0f * sc;
        ImU32 bCol = scaleAlpha(pvAcc, 0.72f * s_pipAlpha);
        float bTh = 1.6f * sc;
        auto drawCorner = [&](float cx, float cy, float dxOff, float dyOff) {
            dl->AddLine(ImVec2(cx, cy), ImVec2(cx + dxOff, cy), bCol, bTh);
            dl->AddLine(ImVec2(cx, cy), ImVec2(cx, cy + dyOff), bCol, bTh);
        };
        drawCorner(vr.x1 + bPad, vr.y1 + bPad,  bArm,  bArm);
        drawCorner(vr.x2 - bPad, vr.y1 + bPad, -bArm,  bArm);
        drawCorner(vr.x1 + bPad, vr.y2 - bPad,  bArm, -bArm);
        drawCorner(vr.x2 - bPad, vr.y2 - bPad, -bArm, -bArm);

        float hMidY = pr.y1 + hdrH * 0.5f;
        drawGripDots(dl, pr.x1 + 12.0f * sc, hMidY, sc * 0.78f, scaleAlpha(theme.subText, 0.85f * s_pipAlpha));
        addIconCentered(dl, iconF, textF, 13.0f * sc, pr.x1 + 27.0f * sc, hMidY,
                        scaleAlpha(theme.accent, s_pipAlpha), fa::camera);

        char pipHdr[128];
        snprintf(pipHdr, sizeof(pipHdr), "Таран · %s · %d км/ч", nick.c_str(), (int)roundf(opt_phantom_ram_speed));
        float hFs = 12.2f * sc;
        float txtStart = pr.x1 + 40.0f * sc;
        float txtLimit = newPipCloseRect.x1 - 6.0f * sc;
        if (txtLimit > txtStart + 10.0f * sc) {
            dl->PushClipRect(ImVec2(txtStart, pr.y1 + 2.0f * sc), ImVec2(txtLimit, vr.y1 - 2.0f * sc), true);
            ImVec2 hTs = textF->CalcTextSizeA(hFs, FLT_MAX, 0.0f, pipHdr);
            dl->AddText(textF, hFs, ImVec2(txtStart, hMidY - hTs.y * 0.5f),
                        scaleAlpha(theme.mainText, s_pipAlpha), pipHdr);
            dl->PopClipRect();
        }

        {
            const auto& cr = newPipCloseRect;
            dl->AddRectFilled(ImVec2(cr.x1, cr.y1), ImVec2(cr.x2, cr.y2),
                              scaleAlpha(dangerCol, 0.22f * s_pipAlpha), 6.0f * sc);
            float cx = (cr.x1 + cr.x2) * 0.5f;
            float cy = (cr.y1 + cr.y2) * 0.5f;
            float d  = 4.2f * sc;
            ImU32 xCol = scaleAlpha(dangerCol, s_pipAlpha);
            dl->AddLine(ImVec2(cx - d, cy - d), ImVec2(cx + d, cy + d), xCol, 1.8f * sc);
            dl->AddLine(ImVec2(cx + d, cy - d), ImVec2(cx - d, cy + d), xCol, 1.8f * sc);
        }

        {
            std::lock_guard<std::mutex> lk(phantom_ram_pip::g_uiMutex);
            phantom_ram_pip::g_pipRect = newPipRect;
            phantom_ram_pip::g_pipCloseRect = newPipCloseRect;
            phantom_ram_pip::g_uiDispW = dispW;
            phantom_ram_pip::g_uiDispH = dispH;
        }
    }

}
