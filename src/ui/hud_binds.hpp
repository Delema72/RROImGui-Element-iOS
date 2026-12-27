#pragma once

#include "imgui.h"
#include "fa_data.h"
#include "config.hpp"
#include "watermark.hpp"
#include "auth_guard.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

extern Vector3 carpos;
extern void teleportTo(Vector3 pos);
extern void flingPlayer(float force);
extern void actNoclipStep();
extern void applyNoclipIgnoreLayers(bool state);
extern void spawnBlockPrefabDirect();
extern void applySpeedhack(bool enabled, float speedMultiplier);

namespace hud_binds {

    inline float flash_fling = 0.0f;
    inline float flash_block = 0.0f;

    inline bool is_dragging = false;
    inline ImVec2 drag_offset = ImVec2(0.0f, 0.0f);
    inline bool prev_down = false;
    inline ImVec2 touch_down_pos = ImVec2(0.0f, 0.0f);
    inline bool touch_moved = false;

    struct BindItem {
        int id;
        const char* label;
        const char* icon;
        const char* text_badge;
        bool is_toggle;
        bool* p_toggle_val;
        float* p_flash_val;
        void (*on_click)();
    };

    inline void render() {
        if (!opt_hud_binds) return;

        ImGuiIO& io = ImGui::GetIO();
        float sw = io.DisplaySize.x;
        float sh = io.DisplaySize.y;
        if (sw <= 0.0f || sh <= 0.0f) return;

        float sc = sw / 1920.f;

        float dt = io.DeltaTime;
        if (dt < 0.0f || dt > 0.5f) dt = 0.016f;
        if (flash_fling > 0.0f) flash_fling = std::max(0.0f, flash_fling - dt * 4.0f);
        if (flash_block > 0.0f) flash_block = std::max(0.0f, flash_block - dt * 4.0f);

        std::vector<BindItem> items;
        items.reserve(6);

        if (opt_bind_rocket) {
            items.push_back({
                1, "500", fa::bolt, nullptr, true, &opt_rocket_speed_300, nullptr,
                []() {
                    opt_rocket_speed_300 = !opt_rocket_speed_300;
                    saveConfig();
                }
            });
        }

        if (opt_bind_speedhack) {
            items.push_back({
                2, "SPD", nullptr, "x2", true, &opt_speedhack, nullptr,
                []() {
                    opt_speedhack = !opt_speedhack;
                    saveConfig();
                }
            });
        }

        if (opt_bind_noclip) {
            items.push_back({
                3, "СТЕНЫ", fa::ghost, nullptr, true, &opt_noclip_ignore_layers, nullptr,
                []() {
                    opt_noclip_ignore_layers = !opt_noclip_ignore_layers;
                    saveConfig();
                }
            });
        }

        if (opt_bind_fling) {
            items.push_back({
                4, "SLAP", fa::arrow_up, nullptr, false, nullptr, &flash_fling,
                []() {
                    flash_fling = 1.0f;
                    flingPlayer(10.0f);
                }
            });
        }

        if (opt_bind_block) {
            items.push_back({
                5, "БЛОК", fa::cube, nullptr, false, nullptr, &flash_block,
                []() {
                    flash_block = 1.0f;
                    spawnBlockPrefabDirect();
                }
            });
        }

        if (opt_bind_fpv && g_local_car_has_interior) {
            items.push_back({
                6, "САЛОН", fa::camera, nullptr, true, &opt_fpv_view, nullptr,
                []() {
                    opt_fpv_view = !opt_fpv_view;
                    saveConfig();
                }
            });
        }

        if (opt_bind_god_flight) {
            items.push_back({
                7, "ПОЛЁТ", fa::bolt, nullptr, true, &opt_god_flight, nullptr,
                []() {
                    opt_god_flight = !opt_god_flight;
                }
            });
        }

        if (items.empty()) return;

        float tile_w = 46.f * sc;
        float tile_h = 46.f * sc;
        float tile_gap = 8.f * sc;
        float pad_x = 8.f * sc;
        float pad_y = 6.f * sc;
        float handle_w = 18.f * sc;
        float collapse_w = 22.f * sc;

        float total_w = handle_w + pad_x + (float)items.size() * tile_w + ((float)items.size() - 1.0f) * tile_gap + pad_x + collapse_w;
        float total_h = tile_h + pad_y * 2.0f;

        float pill_w = 54.f * sc;
        float pill_h = 32.f * sc;

        float widget_w = opt_hud_binds_collapsed ? pill_w : total_w;
        float widget_h = opt_hud_binds_collapsed ? pill_h : total_h;

        if (opt_hud_binds_x < 0.0f || opt_hud_binds_y < 0.0f || btn_reset_binds_pos) {
            opt_hud_binds_x = (sw - widget_w) * 0.5f;
            opt_hud_binds_y = 155.f * sc;
            btn_reset_binds_pos = false;
        }

        if (opt_hud_binds_x < 4.f) opt_hud_binds_x = 4.f;
        if (opt_hud_binds_y < 4.f) opt_hud_binds_y = 4.f;
        if (opt_hud_binds_x + widget_w > sw - 4.f) opt_hud_binds_x = sw - widget_w - 4.f;
        if (opt_hud_binds_y + widget_h > sh - 4.f) opt_hud_binds_y = sh - widget_h - 4.f;

        float hud_x = opt_hud_binds_x;
        float hud_y = opt_hud_binds_y;

        bool down = io.MouseDown[0];
        bool pressed = down && !prev_down;
        bool released = !down && prev_down;
        prev_down = down;

        float mx = io.MousePos.x;
        float my = io.MousePos.y;

        if (pressed) {
            touch_down_pos = ImVec2(mx, my);
            touch_moved = false;

            if (opt_hud_binds_collapsed) {

                if (mx >= hud_x && mx <= hud_x + widget_w && my >= hud_y && my <= hud_y + widget_h) {
                    is_dragging = true;
                    drag_offset = ImVec2(mx - hud_x, my - hud_y);
                }
            } else {

                if (mx >= hud_x + widget_w - collapse_w - pad_x && mx <= hud_x + widget_w && my >= hud_y && my <= hud_y + widget_h) {
                    opt_hud_binds_collapsed = true;
                    saveConfig();
                }

                else {
                    bool hit_tile = false;
                    float cur_tile_x = hud_x + handle_w + pad_x;
                    float cur_tile_y = hud_y + pad_y;
                    for (size_t i = 0; i < items.size(); i++) {
                        if (mx >= cur_tile_x && mx <= cur_tile_x + tile_w && my >= cur_tile_y && my <= cur_tile_y + tile_h) {
                            hit_tile = true;
                            if (items[i].on_click) {
                                items[i].on_click();
                            }
                            break;
                        }
                        cur_tile_x += tile_w + tile_gap;
                    }

                    if (!hit_tile && mx >= hud_x && mx <= hud_x + widget_w && my >= hud_y && my <= hud_y + widget_h) {
                        is_dragging = true;
                        drag_offset = ImVec2(mx - hud_x, my - hud_y);
                    }
                }
            }
        }

        if (down && is_dragging) {
            float dx = mx - touch_down_pos.x;
            float dy = my - touch_down_pos.y;
            if (sqrtf(dx*dx + dy*dy) > 6.f * sc) {
                touch_moved = true;
            }
            opt_hud_binds_x = mx - drag_offset.x;
            opt_hud_binds_y = my - drag_offset.y;

            if (opt_hud_binds_x < 4.f) opt_hud_binds_x = 4.f;
            if (opt_hud_binds_y < 4.f) opt_hud_binds_y = 4.f;
            if (opt_hud_binds_x + widget_w > sw - 4.f) opt_hud_binds_x = sw - widget_w - 4.f;
            if (opt_hud_binds_y + widget_h > sh - 4.f) opt_hud_binds_y = sh - widget_h - 4.f;
            hud_x = opt_hud_binds_x;
            hud_y = opt_hud_binds_y;
        }

        if (released) {
            if (is_dragging) {
                is_dragging = false;
                if (opt_hud_binds_collapsed && !touch_moved) {
                    opt_hud_binds_collapsed = false;
                }
                saveConfig();
            }
        }

        if (!menu::visible) {
            int min_x = std::min(menu::win_x, (int)hud_x);
            int min_y = std::min(menu::win_y, (int)hud_y);
            int max_x = std::max(menu::win_x + menu::win_w, (int)(hud_x + widget_w));
            int max_y = std::max(menu::win_y + menu::win_h, (int)(hud_y + widget_h));
            menu::win_x = min_x;
            menu::win_y = min_y;
            menu::win_w = max_x - min_x;
            menu::win_h = max_y - min_y;
        }

        ImDrawList* dl = ImGui::GetForegroundDrawList();
        float hudA = opt_watermark_alpha / 100.0f;
        if (hudA < 0.20f) hudA = 0.20f;
        if (hudA > 1.00f) hudA = 1.00f;

        ThemeColors theme = get_current_theme();
        ImU32 accCol  = podval_ui::activeAccentCol(theme, hudA);
        ImU32 knobCol = podval_ui::accentKnobCol(theme, hudA);
        ImU32 whiteA  = podval_ui::scaleAlpha(podval_ui::kWhite, hudA);
        ImU32 greyA   = podval_ui::scaleAlpha(podval_ui::kGrey, hudA);
        int ar = (accCol >> 0) & 0xFF;
        int ag = (accCol >> 8) & 0xFF;
        int ab = (accCol >> 16) & 0xFF;

        ImFont* icon_font = watermark::iconFont ? watermark::iconFont : (watermark::espFont ? watermark::espFont : ImGui::GetFont());
        ImFont* text_font = watermark::espFont ? watermark::espFont : ImGui::GetFont();

        if (opt_hud_binds_collapsed) {

            float rounding = pill_h * 0.5f;
            podval_ui::drawSurface(dl, hud_x, hud_y, pill_w, pill_h, rounding, hudA, sc,  true,  true);
            if (icon_font) {
                float isz = 14.f * sc;
                ImVec2 tsz = icon_font->CalcTextSizeA(isz, FLT_MAX, 0.f, fa::bolt);
                float ix = hud_x + (pill_w - tsz.x) * 0.5f - 5.f * sc;
                float iy = hud_y + (pill_h - tsz.y) * 0.5f;
                dl->AddText(icon_font, isz, ImVec2(ix, iy), whiteA, fa::bolt);
                float arr_x = hud_x + pill_w - 13.f * sc;
                float arr_y = hud_y + pill_h * 0.5f;
                dl->AddLine(ImVec2(arr_x - 3.f * sc, arr_y - 3.8f * sc), ImVec2(arr_x + 1.f * sc, arr_y), greyA, 1.4f * sc);
                dl->AddLine(ImVec2(arr_x + 1.f * sc, arr_y), ImVec2(arr_x - 3.f * sc, arr_y + 3.8f * sc), greyA, 1.4f * sc);
            }
            return;
        }

        float rounding = 15.f * sc;
        podval_ui::drawSurface(dl, hud_x, hud_y, total_w, total_h, rounding, hudA, sc,  true,  true);
        if (is_dragging) {
            dl->AddRect(ImVec2(hud_x, hud_y), ImVec2(hud_x + total_w, hud_y + total_h),
                        IM_COL32(ar, ag, ab, (int)(130.f * hudA)), rounding, 0, 1.2f * sc);
        }

        float handle_cx = hud_x + handle_w * 0.5f + 2.f * sc;
        float handle_cy = hud_y + total_h * 0.5f;
        float dot_r = 1.7f * sc;
        float dot_gap = 6.f * sc;
        ImU32 dot_col = is_dragging ? accCol : IM_COL32(255, 255, 255, (int)(95.f * hudA));
        dl->AddCircleFilled(ImVec2(handle_cx, handle_cy - dot_gap), dot_r, dot_col, 8);
        dl->AddCircleFilled(ImVec2(handle_cx, handle_cy), dot_r, dot_col, 8);
        dl->AddCircleFilled(ImVec2(handle_cx, handle_cy + dot_gap), dot_r, dot_col, 8);

        float cur_x = hud_x + handle_w + pad_x;
        float cur_y = hud_y + pad_y;
        float tile_rounding = 10.f * sc;

        for (size_t i = 0; i < items.size(); i++) {
            const auto& it = items[i];
            bool active = it.is_toggle && it.p_toggle_val && *it.p_toggle_val;
            float flash = (it.p_flash_val ? *it.p_flash_val : 0.0f);

            ImVec2 p0(cur_x, cur_y);
            ImVec2 p1(cur_x + tile_w, cur_y + tile_h);

            ImU32 tile_bg = active ? accCol : IM_COL32(255, 255, 255, (int)(16.f * hudA));
            if (flash > 0.01f) {
                int fA = (int)((16.f + flash * 230.f) * hudA);
                tile_bg = IM_COL32(ar, ag, ab, fA);
            }
            dl->AddRectFilled(p0, p1, tile_bg, tile_rounding);

            ImU32 tile_border = active
                ? accCol
                : (flash > 0.01f ? IM_COL32(ar, ag, ab, (int)((40.f + flash * 215.f) * hudA)) : IM_COL32(255, 255, 255, (int)(34.f * hudA)));
            dl->AddRect(p0, p1, tile_border, tile_rounding, 0, 1.0f);

            if (active) {
                float led_x = p1.x - 6.5f * sc;
                float led_y = p0.y + 6.5f * sc;
                dl->AddCircleFilled(ImVec2(led_x, led_y), 2.4f * sc, knobCol, 10);
            }

            bool darkFg = active || (flash > 0.55f);
            ImU32 fgIcon = darkFg ? knobCol : whiteA;
            ImU32 fgText = darkFg ? knobCol : greyA;

            if (it.text_badge && text_font) {
                float bsz = 16.5f * sc;
                ImVec2 bsz_vec = text_font->CalcTextSizeA(bsz, FLT_MAX, 0.f, it.text_badge);
                float bx = p0.x + (tile_w - bsz_vec.x) * 0.5f;
                float by = p0.y + 7.f * sc;
                podval_ui::drawTextEx(dl, text_font, bsz, ImVec2(bx, by), fgIcon, it.text_badge, true);
            } else if (icon_font && it.icon) {
                float isz = 16.5f * sc;
                ImVec2 isz_vec = icon_font->CalcTextSizeA(isz, FLT_MAX, 0.f, it.icon);
                float ix = p0.x + (tile_w - isz_vec.x) * 0.5f;
                float iy = p0.y + 7.5f * sc;
                dl->AddText(icon_font, isz, ImVec2(ix, iy), fgIcon, it.icon);
            }

            if (text_font && it.label) {
                float tsz = 9.8f * sc;
                ImVec2 tsz_vec = text_font->CalcTextSizeA(tsz, FLT_MAX, 0.f, it.label);
                float tx = p0.x + (tile_w - tsz_vec.x) * 0.5f;
                float ty = p1.y - tsz_vec.y - 4.5f * sc;
                podval_ui::drawTextEx(dl, text_font, tsz, ImVec2(tx, ty), fgText, it.label, darkFg);
            }

            cur_x += tile_w + tile_gap;
        }

        float col_x = hud_x + total_w - collapse_w - 4.f * sc;
        float col_cy = hud_y + total_h * 0.5f;
        dl->AddLine(ImVec2(col_x + 6.f * sc, col_cy - 4.5f * sc), ImVec2(col_x + 2.f * sc, col_cy), greyA, 1.4f * sc);
        dl->AddLine(ImVec2(col_x + 2.f * sc, col_cy), ImVec2(col_x + 6.f * sc, col_cy + 4.5f * sc), greyA, 1.4f * sc);
    }
}
