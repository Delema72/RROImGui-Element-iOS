#pragma once

#include "imgui.h"
#include "config.hpp"
#include "watermark.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <mutex>
#include <string>

namespace menu {
    extern bool visible;
}

namespace t34_hud {

    struct HudLayout {
        float dispW = 1920.0f;
        float dispH = 1080.0f;
        float sc    = 1.0f;
        float btnX  = -1.0f;
        float btnY  = -1.0f;
        float btnR  = 38.0f;
    };

    inline std::mutex        g_uiMutex;
    inline HudLayout         g_layout;
    inline std::string       g_lockName;

    inline std::atomic<bool>  g_tankActiveInRoom{ false };
    inline std::atomic<bool>  g_fireRequested{ false };
    inline std::atomic<bool>  g_btnPressed{ false };
    inline std::atomic<float> g_reloadRatio{ 1.0f };
    inline std::atomic<float> g_reloadSecLeft{ 0.0f };
    inline std::atomic<float> g_aimScreenX{ -1.0f };
    inline std::atomic<float> g_aimScreenY{ -1.0f };
    inline std::atomic<bool>  g_lockActive{ false };
    inline std::atomic<float> g_lockScreenX{ -1.0f };
    inline std::atomic<float> g_lockScreenY{ -1.0f };
    inline std::atomic<float> g_lockDistM{ 0.0f };
    inline std::atomic<float> g_hitFlash{ 0.0f };
    inline std::atomic<int>   g_lastLaunchedCount{ 0 };

    inline void render() {
        bool menuBlocking = menu::visible || g_show_version_dialog || g_show_key_dialog || g_show_token_dialog;
        if (!opt_t34_visual || !opt_t34_hud || !g_tankActiveInRoom.load(std::memory_order_relaxed) || menuBlocking) {
            return;
        }

        ImGuiIO& io = ImGui::GetIO();
        float sw = io.DisplaySize.x;
        float sh = io.DisplaySize.y;
        if (sw <= 1.0f || sh <= 1.0f) return;

        float dt = io.DeltaTime;
        if (dt <= 0.0f || dt > 0.25f) dt = 0.016f;

        float flash = g_hitFlash.load(std::memory_order_relaxed);
        if (flash > 0.0f) {
            flash = std::max(0.0f, flash - dt * 2.6f);
            g_hitFlash.store(flash, std::memory_order_relaxed);
        }

        float sc = sh / 1080.0f;
        if (sc < 0.72f) sc = 0.72f;
        if (sc > 1.45f) sc = 1.45f;

        float btnR = 38.0f * sc;
        float btnX = 0.0f, btnY = 0.0f;
        std::string lockNick;
        {
            std::lock_guard<std::mutex> lk(g_uiMutex);
            g_layout.dispW = sw;
            g_layout.dispH = sh;
            g_layout.sc    = sc;
            g_layout.btnR  = btnR;
            if (g_layout.btnX < 0.0f || g_layout.btnY < 0.0f) {
                g_layout.btnX = sw * 0.85f;
                g_layout.btnY = sh * 0.48f;
            }
            g_layout.btnX = std::clamp(g_layout.btnX, btnR + 10.0f, sw - btnR - 10.0f);
            g_layout.btnY = std::clamp(g_layout.btnY, btnR + 10.0f, sh - btnR - 10.0f);
            btnX = g_layout.btnX;
            btnY = g_layout.btnY;
            lockNick = g_lockName;
        }

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        if (!dl) return;

        ImFont* textF = watermark::espFont ? watermark::espFont : ImGui::GetFont();
        ThemeColors theme = get_current_theme();
        ImU32 accent = podval_ui::activeAccentCol(theme, 1.0f);
        ImU32 knobC  = podval_ui::accentKnobCol(theme, 1.0f);
        int ar = (accent >> 0) & 0xFF;
        int ag = (accent >> 8) & 0xFF;
        int ab = (accent >> 16) & 0xFF;

        float reload = std::clamp(g_reloadRatio.load(std::memory_order_relaxed), 0.0f, 1.0f);
        float secLeft = g_reloadSecLeft.load(std::memory_order_relaxed);
        bool ready = (reload >= 0.995f);
        bool locked = g_lockActive.load(std::memory_order_relaxed);

        float ax = g_aimScreenX.load(std::memory_order_relaxed);
        float ay = g_aimScreenY.load(std::memory_order_relaxed);
        if (ax > 24.0f && ax < sw - 24.0f && ay > 24.0f && ay < sh - 24.0f) {
            float ringR = (26.0f + flash * 12.0f + (1.0f - reload) * 6.0f) * sc;
            ImU32 colMain = ready
                ? (locked ? IM_COL32(110, 245, 145, 225) : IM_COL32(235, 242, 250, 200))
                : IM_COL32(255, 115, 85, 205);
            ImU32 colDim = IM_COL32(15, 20, 28, 165);

            const float segHalf = 0.42f;
            const float centers[4] = { 0.0f, 1.5707963f, 3.1415926f, 4.7123889f };
            for (int i = 0; i < 4; ++i) {
                dl->PathClear();
                dl->PathArcTo(ImVec2(ax, ay), ringR, centers[i] - segHalf, centers[i] + segHalf, 16);
                dl->PathStroke(colDim, 0, 3.4f * sc);
                dl->PathClear();
                dl->PathArcTo(ImVec2(ax, ay), ringR, centers[i] - segHalf, centers[i] + segHalf, 16);
                dl->PathStroke(colMain, 0, 1.7f * sc);
            }

            if (!ready && reload > 0.02f) {
                float rIn = ringR - 5.0f * sc;
                dl->PathClear();
                dl->PathArcTo(ImVec2(ax, ay), rIn, -1.5707963f, -1.5707963f + reload * 6.2831853f, 28);
                dl->PathStroke(IM_COL32(255, 175, 65, 230), 0, 2.0f * sc);
            }

            float stOut = ringR + 12.0f * sc;
            float stIn  = ringR + 3.0f * sc;
            dl->AddLine(ImVec2(ax - stOut, ay), ImVec2(ax - stIn, ay), colMain, 1.5f * sc);
            dl->AddLine(ImVec2(ax + stIn, ay), ImVec2(ax + stOut, ay), colMain, 1.5f * sc);

            dl->AddLine(ImVec2(ax - 6.0f * sc, ay + 4.5f * sc), ImVec2(ax, ay), colDim, 3.0f * sc);
            dl->AddLine(ImVec2(ax + 6.0f * sc, ay + 4.5f * sc), ImVec2(ax, ay), colDim, 3.0f * sc);
            dl->AddLine(ImVec2(ax - 6.0f * sc, ay + 4.5f * sc), ImVec2(ax, ay), colMain, 1.6f * sc);
            dl->AddLine(ImVec2(ax + 6.0f * sc, ay + 4.5f * sc), ImVec2(ax, ay), colMain, 1.6f * sc);
            dl->AddCircleFilled(ImVec2(ax, ay), 2.1f * sc, colMain, 10);

            if (textF) {
                char statusBuf[32];
                if (ready) {
                    snprintf(statusBuf, sizeof(statusBuf), locked ? "ЗАХВАТ" : "ГОТОВ");
                } else {
                    snprintf(statusBuf, sizeof(statusBuf), "%.1fс", secLeft);
                }
                float sfs = 11.0f * sc;
                ImVec2 ssz = textF->CalcTextSizeA(sfs, FLT_MAX, 0.0f, statusBuf);
                float sx = ax - ssz.x * 0.5f;
                float sy = ay + ringR + 6.0f * sc;
                dl->AddText(textF, sfs, ImVec2(sx + 1.0f, sy + 1.0f), IM_COL32(0, 0, 0, 180), statusBuf);
                dl->AddText(textF, sfs, ImVec2(sx, sy), colMain, statusBuf);
            }

            if (flash > 0.02f) {
                dl->AddCircle(ImVec2(ax, ay), ringR + (1.0f - flash) * 28.0f * sc,
                              IM_COL32(255, 180, 70, (int)(flash * 210.0f)), 28, 2.0f * sc);
            }
        }

        if (locked) {
            float lx = g_lockScreenX.load(std::memory_order_relaxed);
            float ly = g_lockScreenY.load(std::memory_order_relaxed);
            float distM = g_lockDistM.load(std::memory_order_relaxed);
            if (lx > 16.0f && lx < sw - 16.0f && ly > 16.0f && ly < sh - 16.0f) {
                float bs = 18.0f * sc;
                float arm = 7.0f * sc;
                ImU32 lockCol = ready ? IM_COL32(255, 175, 55, 240) : IM_COL32(255, 95, 80, 215);
                float lth = 2.0f * sc;

                dl->AddLine(ImVec2(lx - bs, ly - bs), ImVec2(lx - bs + arm, ly - bs), lockCol, lth);
                dl->AddLine(ImVec2(lx - bs, ly - bs), ImVec2(lx - bs, ly - bs + arm), lockCol, lth);
                dl->AddLine(ImVec2(lx + bs, ly - bs), ImVec2(lx + bs - arm, ly - bs), lockCol, lth);
                dl->AddLine(ImVec2(lx + bs, ly - bs), ImVec2(lx + bs, ly - bs + arm), lockCol, lth);
                dl->AddLine(ImVec2(lx - bs, ly + bs), ImVec2(lx - bs + arm, ly + bs), lockCol, lth);
                dl->AddLine(ImVec2(lx - bs, ly + bs), ImVec2(lx - bs, ly + bs - arm), lockCol, lth);
                dl->AddLine(ImVec2(lx + bs, ly + bs), ImVec2(lx + bs - arm, ly + bs), lockCol, lth);
                dl->AddLine(ImVec2(lx + bs, ly + bs), ImVec2(lx + bs, ly + bs - arm), lockCol, lth);

                if (textF) {
                    char tagBuf[96];
                    if (!lockNick.empty()) {
                        snprintf(tagBuf, sizeof(tagBuf), "%s • %d м", lockNick.c_str(), (int)roundf(distM));
                    } else {
                        snprintf(tagBuf, sizeof(tagBuf), "ЦЕЛЬ • %d м", (int)roundf(distM));
                    }
                    float tfs = 11.5f * sc;
                    ImVec2 tsz = textF->CalcTextSizeA(tfs, FLT_MAX, 0.0f, tagBuf);
                    float px = lx - tsz.x * 0.5f;
                    float py = ly - bs - tsz.y - 6.0f * sc;
                    dl->AddRectFilled(ImVec2(px - 7.0f * sc, py - 3.0f * sc),
                                      ImVec2(px + tsz.x + 7.0f * sc, py + tsz.y + 3.0f * sc),
                                      IM_COL32(13, 13, 16, 224), 7.0f * sc);
                    dl->AddRect(ImVec2(px - 7.0f * sc, py - 3.0f * sc),
                                ImVec2(px + tsz.x + 7.0f * sc, py + tsz.y + 3.0f * sc),
                                IM_COL32(255, 255, 255, 56), 7.0f * sc, 0, 1.0f);
                    dl->AddText(textF, tfs, ImVec2(px, py), lockCol, tagBuf);
                }
            }
        }

        bool pressed = g_btnPressed.load(std::memory_order_relaxed);
        float drawR = pressed ? (btnR * 0.93f) : btnR;

        ImU32 bgCol = (pressed && ready) ? accent : IM_COL32(13, 13, 16, 222);
        dl->AddCircleFilled(ImVec2(btnX, btnY), drawR, bgCol, 36);
        dl->AddCircle(ImVec2(btnX, btnY), drawR, IM_COL32(255, 255, 255, 58), 36, 1.2f * sc);

        if (reload > 0.01f) {
            const float aStart = -1.5707963f;
            const float aEnd = aStart + reload * 6.2831853f;
            dl->PathClear();
            dl->PathArcTo(ImVec2(btnX, btnY), drawR - 1.6f * sc, aStart, aEnd, 36);
            ImU32 arcCol = ready ? (locked ? IM_COL32(110, 245, 145, 245) : accent)
                                 : IM_COL32(ar, ag, ab, 175);
            dl->PathStroke(arcCol, 0, 2.8f * sc);
        }

        {
            float icx = btnX;
            float icy = btnY - 8.5f * sc;
            float ir  = 9.5f * sc;
            ImU32 iCol = (pressed && ready) ? knobC
                       : (ready ? (locked ? IM_COL32(125, 250, 155, 250) : podval_ui::kWhite)
                                : podval_ui::kGrey);
            dl->AddCircle(ImVec2(icx, icy), ir, iCol, 20, 1.5f * sc);
            dl->AddLine(ImVec2(icx - ir - 3.0f * sc, icy), ImVec2(icx - 3.5f * sc, icy), iCol, 1.5f * sc);
            dl->AddLine(ImVec2(icx + 3.5f * sc, icy), ImVec2(icx + ir + 3.0f * sc, icy), iCol, 1.5f * sc);
            dl->AddLine(ImVec2(icx, icy - ir - 3.0f * sc), ImVec2(icx, icy - 3.5f * sc), iCol, 1.5f * sc);
            dl->AddLine(ImVec2(icx, icy + 3.5f * sc), ImVec2(icx, icy + ir + 3.0f * sc), iCol, 1.5f * sc);
            dl->AddCircleFilled(ImVec2(icx, icy), 2.0f * sc, iCol, 10);
        }

        if (textF) {
            const char* lbl = ready ? "ОГОНЬ" : "КД";
            float lfs = 11.5f * sc;
            ImVec2 ls = textF->CalcTextSizeA(lfs, FLT_MAX, 0.0f, lbl);
            ImU32 lCol = (pressed && ready) ? knobC : (ready ? podval_ui::kWhite : podval_ui::kGrey);
            podval_ui::drawTextEx(dl, textF, lfs, ImVec2(btnX - ls.x * 0.5f, btnY + 8.0f * sc), lCol, lbl, ready);
        }
    }

}
