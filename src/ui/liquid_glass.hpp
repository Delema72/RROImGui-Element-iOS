#pragma once

#include "imgui.h"
#include "config.hpp"
#include <cmath>

namespace liquid_glass {

    inline void shutdown() {}

    inline void beginFrame(int, int) {}

    inline void addGlassPanel(ImDrawList* dl, float x, float y, float w, float h,
                              float radius, float bezelPx, float refractPx,
                              float alpha = 1.0f, float tintDarkness = 0.56f,
                              float shadowAlpha = 0.22f) {
        (void)bezelPx;
        (void)refractPx;
        (void)shadowAlpha;
        if (!dl || alpha <= 0.01f || w <= 2.0f || h <= 2.0f) return;

        if (tintDarkness <= 0.01f) {
            int aFill = (int)roundf(165.0f * alpha);
            int aRim  = (int)roundf(58.0f * alpha);
            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(14, 14, 17, aFill), radius);
            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(255, 255, 255, aRim), radius, 0, 1.0f);
        } else {
            int aFill = (int)roundf(218.0f * alpha);
            int aRim  = (int)roundf(62.0f * alpha);
            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(12, 12, 14, aFill), radius);
            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(255, 255, 255, aRim), radius, 0, 1.0f);
        }
    }

    inline void drawGlassSubCard(ImDrawList* dl, float x, float y, float w, float h, float radius,
                                 bool active, bool searchMode, float pulse, float alphaMul,
                                 int ar, int ag, int ab) {
        if (!dl || alphaMul <= 0.01f) return;

        int fillA = (int)roundf((active ? 156.0f : 138.0f) * alphaMul);
        dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), IM_COL32(16, 16, 19, fillA), radius);

        if (searchMode) {
            dl->AddRectFilledMultiColor(
                ImVec2(x, y), ImVec2(x + w, y + h),
                IM_COL32(ar, ag, ab, (int)((32 + 22 * pulse) * alphaMul)),
                IM_COL32(ar, ag, ab, (int)((8 + 8 * pulse) * alphaMul)),
                IM_COL32(ar, ag, ab, (int)((8 + 8 * pulse) * alphaMul)),
                IM_COL32(ar, ag, ab, (int)((32 + 22 * pulse) * alphaMul)));
            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                        IM_COL32(ar, ag, ab, (int)((160 + 55 * pulse) * alphaMul)), radius, 0, 1.4f);
            dl->AddRectFilled(ImVec2(x + 2.0f, y + 10.0f), ImVec2(x + 5.0f, y + h - 10.0f),
                              IM_COL32(ar, ag, ab, (int)((190 + 55 * pulse) * alphaMul)), 2.0f);
        } else if (active) {
            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                        IM_COL32(ar, ag, ab, (int)(74 * alphaMul)), radius, 0, 1.1f);
        } else {
            dl->AddRect(ImVec2(x, y), ImVec2(x + w, y + h),
                        IM_COL32(255, 255, 255, (int)(28 * alphaMul)), radius, 0, 1.0f);
        }

        float hlInset = fminf(radius, w * 0.4f);
        if (w > hlInset * 2.0f + 4.0f) {
            dl->AddLine(ImVec2(x + hlInset, y + 1.0f), ImVec2(x + w - hlInset, y + 1.0f),
                        IM_COL32(255, 255, 255, (int)((active ? 54 : 26) * alphaMul)), 1.0f);
        }
    }

}
