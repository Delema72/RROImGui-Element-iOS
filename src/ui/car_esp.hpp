#pragma once

#include "config.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace car_esp {

    struct CamSnapshot {
        bool valid = false;
        Vector3 pos{ 0.0f, 0.0f, 0.0f };
        Vector3 fwd{ 0.0f, 0.0f, 1.0f };
        Vector3 up{ 0.0f, 1.0f, 0.0f };
        Vector3 right{ 1.0f, 0.0f, 0.0f };
        float fovDeg = 60.0f;
        double lastUpdateSec = 0.0;
    };

    struct CarEntry {
        int viewId = 0;
        Vector3 pos{ 0.0f, 0.0f, 0.0f };
        Vector3 fwd{ 0.0f, 0.0f, 1.0f };
        Vector3 up{ 0.0f, 1.0f, 0.0f };
        Vector3 right{ 1.0f, 0.0f, 0.0f };
        bool isLocal = false;
        bool isGhost = false;
        double lastSeenSec = 0.0;
    };

    inline std::mutex g_mutex;
    inline CamSnapshot g_cam;
    inline std::unordered_map<int, CarEntry> g_cars;

    inline float clampf(float v, float lo, float hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    inline double nowSec() {
        using clock = std::chrono::steady_clock;
        return std::chrono::duration<double>(clock::now().time_since_epoch()).count();
    }

    inline Vector3 normVec(Vector3 v, Vector3 def) {
        float l = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
        if (l < 1e-5f || !std::isfinite(l)) return def;
        return { v.x / l, v.y / l, v.z / l };
    }

    inline Vector3 crossVec(Vector3 a, Vector3 b) {
        return {
            a.y * b.z - a.z * b.y,
            a.z * b.x - a.x * b.z,
            a.x * b.y - a.y * b.x
        };
    }

    inline void makeLeftHandedBasis(Vector3 rawFwd, Vector3 rawUp, Vector3& outFwd, Vector3& outUp, Vector3& outRight) {
        outFwd = normVec(rawFwd, { 0.0f, 0.0f, 1.0f });
        Vector3 tmpUp = normVec(rawUp, { 0.0f, 1.0f, 0.0f });

        outRight = normVec(crossVec(tmpUp, outFwd), { 1.0f, 0.0f, 0.0f });
        outUp = normVec(crossVec(outFwd, outRight), { 0.0f, 1.0f, 0.0f });
    }

    inline void hsvToRgb(float h, float s, float v, float& r, float& g, float& b) {
        h = h - floorf(h);
        int i = (int)(h * 6.0f);
        float f = h * 6.0f - (float)i;
        float p = v * (1.0f - s);
        float q = v * (1.0f - f * s);
        float t = v * (1.0f - (1.0f - f) * s);
        switch (i % 6) {
            case 0: r = v; g = t; b = p; break;
            case 1: r = q; g = v; b = p; break;
            case 2: r = p; g = v; b = t; break;
            case 3: r = p; g = q; b = v; break;
            case 4: r = t; g = p; b = v; break;
            default: r = v; g = p; b = q; break;
        }
    }

    inline void drawOutlinedLine(ImDrawList* dl, ImVec2 a, ImVec2 b, ImU32 col, ImU32 outCol, float thick, float outThick) {
        dl->AddLine(a, b, outCol, outThick);
        dl->AddLine(a, b, col, thick);
    }

    inline void updateCamera(Vector3 pos, Vector3 fwd, Vector3 up, float fovDeg) {
        Vector3 nFwd, nUp, nRight;
        makeLeftHandedBasis(fwd, up, nFwd, nUp, nRight);
        if (!std::isfinite(fovDeg) || fovDeg < 20.0f || fovDeg > 150.0f) fovDeg = 60.0f;

        std::lock_guard<std::mutex> lock(g_mutex);
        g_cam.valid = true;
        g_cam.pos = pos;
        g_cam.fwd = nFwd;
        g_cam.up = nUp;
        g_cam.right = nRight;
        g_cam.fovDeg = fovDeg;
        g_cam.lastUpdateSec = nowSec();
    }

    inline void updateCar(int viewId, Vector3 pos, Vector3 fwd, Vector3 up, bool isLocal, bool isGhost) {
        if (viewId <= 0) return;
        Vector3 nFwd, nUp, nRight;
        makeLeftHandedBasis(fwd, up, nFwd, nUp, nRight);

        double now = nowSec();
        std::lock_guard<std::mutex> lock(g_mutex);
        CarEntry& e = g_cars[viewId];
        e.viewId = viewId;
        e.pos = pos;
        e.fwd = nFwd;
        e.up = nUp;
        e.right = nRight;
        e.isLocal = isLocal;
        e.isGhost = isGhost;
        e.lastSeenSec = now;
    }

    inline void clear() {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_cars.clear();
        g_cam.valid = false;
    }

    inline void render() {
        if (!opt_esp_enabled) return;

        double now = nowSec();
        CamSnapshot cam;
        std::vector<CarEntry> cars;
        {
            std::lock_guard<std::mutex> lock(g_mutex);
            cam = g_cam;
            for (auto it = g_cars.begin(); it != g_cars.end(); ) {
                if ((now - it->second.lastSeenSec) > 1.5) {
                    it = g_cars.erase(it);
                } else {
                    if ((now - it->second.lastSeenSec) <= 1.25) {
                        cars.push_back(it->second);
                    }
                    ++it;
                }
            }
        }

        if (!cam.valid || (now - cam.lastUpdateSec) > 1.0 || cars.empty()) return;

        ImGuiIO& io = ImGui::GetIO();
        float screenW = io.DisplaySize.x;
        float screenH = io.DisplaySize.y;
        if (screenW <= 1.0f || screenH <= 1.0f) return;

        ImDrawList* dl = ImGui::GetBackgroundDrawList();
        if (!dl) return;

        float sc = screenW / 1920.0f;
        float halfW = screenW * 0.5f;
        float halfH = screenH * 0.5f;
        float fovRad = cam.fovDeg * 0.0174532925f;
        float tanHalf = fmaxf(0.05f, tanf(fovRad * 0.5f));
        float focal = halfH / tanHalf;
        constexpr float kNearClip = 0.25f;

        auto toCam = [&](const Vector3& wp, float& cx, float& cy, float& cz) {
            float rx = wp.x - cam.pos.x;
            float ry = wp.y - cam.pos.y;
            float rz = wp.z - cam.pos.z;
            cx = rx * cam.right.x + ry * cam.right.y + rz * cam.right.z;
            cy = rx * cam.up.x    + ry * cam.up.y    + rz * cam.up.z;
            cz = rx * cam.fwd.x   + ry * cam.fwd.y   + rz * cam.fwd.z;
        };

        auto projectCam = [&](float cx, float cy, float cz) -> ImVec2 {
            return ImVec2(halfW + (cx / cz) * focal, halfH - (cy / cz) * focal);
        };

        auto clipAndProjectSegment = [&](const Vector3& a, const Vector3& b, ImVec2& outA, ImVec2& outB) -> bool {
            float ax, ay, az, bx, by, bz;
            toCam(a, ax, ay, az);
            toCam(b, bx, by, bz);
            if (az < kNearClip && bz < kNearClip) return false;
            if (az < kNearClip) {
                float t = (kNearClip - az) / (bz - az);
                ax += (bx - ax) * t;
                ay += (by - ay) * t;
                az = kNearClip;
            } else if (bz < kNearClip) {
                float t = (kNearClip - bz) / (az - bz);
                bx += (ax - bx) * t;
                by += (ay - by) * t;
                bz = kNearClip;
            }
            outA = projectCam(ax, ay, az);
            outB = projectCam(bx, by, bz);
            return true;
        };

        float maxD = clampf(opt_esp_max_dist, 50.0f, 2000.0f);

        struct DrawTarget {
            const CarEntry* car;
            float dist;
        };
        std::vector<DrawTarget> visibleTargets;
        visibleTargets.reserve(cars.size());
        for (const auto& c : cars) {
            if (c.isLocal && !opt_esp_show_local) continue;
            float dx = c.pos.x - cam.pos.x;
            float dy = c.pos.y - cam.pos.y;
            float dz = c.pos.z - cam.pos.z;
            float dist = sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist <= maxD) {
                visibleTargets.push_back({ &c, dist });
            }
        }
        if (visibleTargets.empty()) return;

        std::sort(visibleTargets.begin(), visibleTargets.end(), [](const DrawTarget& a, const DrawTarget& b) {
            return a.dist > b.dist;
        });

        float baseR = clampf(opt_esp_color.x, 0.0f, 1.0f);
        float baseG = clampf(opt_esp_color.y, 0.0f, 1.0f);
        float baseB = clampf(opt_esp_color.z, 0.0f, 1.0f);
        if (opt_esp_rainbow) {
            hsvToRgb(fmodf((float)ImGui::GetTime() * 0.22f, 1.0f), 0.85f, 1.0f, baseR, baseG, baseB);
        }
        int colR = (int)lroundf(baseR * 255.0f);
        int colG = (int)lroundf(baseG * 255.0f);
        int colB = (int)lroundf(baseB * 255.0f);

        float userScale = clampf(opt_esp_scale, 0.70f, 1.60f);
        float thick = fmaxf(1.2f, 1.75f * sc * userScale);
        float outThick = thick + fmaxf(1.6f, 2.0f * sc);

        constexpr float kHalfW = 1.02f;
        constexpr float kHalfL = 2.22f;
        constexpr float kYBot  = -0.05f;
        constexpr float kYTop  = 1.62f;
        static constexpr int kEdges[12][2] = {
            {0, 1}, {1, 2}, {2, 3}, {3, 0},
            {4, 5}, {5, 6}, {6, 7}, {7, 4},
            {0, 4}, {1, 5}, {2, 6}, {3, 7}
        };

        for (const auto& tgt : visibleTargets) {
            const CarEntry& c = *tgt.car;
            float dist = tgt.dist;

            float fade = 1.0f;
            float fadeStart = maxD * 0.78f;
            if (dist > fadeStart && maxD > fadeStart) {
                fade = clampf(1.0f - (dist - fadeStart) / (maxD - fadeStart), 0.0f, 1.0f);
            }
            if (fade <= 0.03f) continue;

            Vector3 wC[8];
            auto makeCorner = [&](float sx, float sy, float sz) -> Vector3 {
                return {
                    c.pos.x + c.right.x * sx + c.up.x * sy + c.fwd.x * sz,
                    c.pos.y + c.right.y * sx + c.up.y * sy + c.fwd.y * sz,
                    c.pos.z + c.right.z * sx + c.up.z * sy + c.fwd.z * sz
                };
            };
            wC[0] = makeCorner(-kHalfW, kYBot,  kHalfL);
            wC[1] = makeCorner( kHalfW, kYBot,  kHalfL);
            wC[2] = makeCorner( kHalfW, kYBot, -kHalfL);
            wC[3] = makeCorner(-kHalfW, kYBot, -kHalfL);
            wC[4] = makeCorner(-kHalfW, kYTop,  kHalfL);
            wC[5] = makeCorner( kHalfW, kYTop,  kHalfL);
            wC[6] = makeCorner( kHalfW, kYTop, -kHalfL);
            wC[7] = makeCorner(-kHalfW, kYTop, -kHalfL);

            ImVec2 segA[12], segB[12];
            bool segVis[12]{};
            int visEdges = 0;
            float minX = 1e9f, minY = 1e9f, maxX = -1e9f, maxY = -1e9f;

            for (int e = 0; e < 12; ++e) {
                if (clipAndProjectSegment(wC[kEdges[e][0]], wC[kEdges[e][1]], segA[e], segB[e])) {
                    segVis[e] = true;
                    ++visEdges;
                    minX = fminf(minX, fminf(segA[e].x, segB[e].x));
                    minY = fminf(minY, fminf(segA[e].y, segB[e].y));
                    maxX = fmaxf(maxX, fmaxf(segA[e].x, segB[e].x));
                    maxY = fmaxf(maxY, fmaxf(segA[e].y, segB[e].y));
                }
            }
            if (visEdges == 0) continue;
            if (maxX < -60.0f || minX > screenW + 60.0f || maxY < -60.0f || minY > screenH + 60.0f) {
                continue;
            }

            int r = colR, g = colG, b = colB;
            if (c.isGhost && !opt_esp_rainbow) {
                r = (r + 170) / 2;
                g = (g + 210) / 2;
                b = 255;
            }

            ImU32 mainCol  = IM_COL32(r, g, b, (int)(242.0f * fade));
            ImU32 frontCol = IM_COL32(std::min(255, r + 45), std::min(255, g + 45), std::min(255, b + 45), (int)(255.0f * fade));
            ImU32 wireOut  = IM_COL32(0, 0, 0, (int)(165.0f * fade));

            float bCx[4], bCy[4], bCz[4];
            bool botAllInFront = true;
            for (int i = 0; i < 4; ++i) {
                toCam(wC[i], bCx[i], bCy[i], bCz[i]);
                if (bCz[i] < kNearClip) { botAllInFront = false; break; }
            }
            if (botAllInFront) {
                dl->AddQuadFilled(
                    projectCam(bCx[0], bCy[0], bCz[0]),
                    projectCam(bCx[1], bCy[1], bCz[1]),
                    projectCam(bCx[2], bCy[2], bCz[2]),
                    projectCam(bCx[3], bCy[3], bCz[3]),
                    IM_COL32(r, g, b, (int)(26.0f * fade))
                );
            }

            for (int e = 0; e < 12; ++e) {
                if (!segVis[e]) continue;
                bool isFrontEdge = (e == 0 || e == 4);
                drawOutlinedLine(dl, segA[e], segB[e], isFrontEdge ? frontCol : mainCol, wireOut, thick, outThick);
            }

            if (opt_esp_lines) {
                float px, py, pz;
                toCam(c.pos, px, py, pz);
                if (pz >= kNearClip) {
                    ImVec2 dst = projectCam(px, py, pz);
                    ImVec2 src(screenW * 0.5f, screenH);
                    drawOutlinedLine(
                        dl, src, dst,
                        IM_COL32(r, g, b, (int)(175.0f * fade)),
                        IM_COL32(0, 0, 0, (int)(120.0f * fade)),
                        fmaxf(1.0f, 1.25f * sc * userScale),
                        fmaxf(2.0f, 2.5f * sc * userScale)
                    );
                }
            }
        }
    }

}
