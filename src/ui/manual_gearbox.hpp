#pragma once

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <stdint.h>
#include "podval_style.hpp"

namespace manual_gearbox {

struct UnityTouch {
    int fingerId;
    float posX, posY;
    float rawX, rawY;
    float dX, dY;
    float timeDelta;
    int tapCount;
    int phase;
    int type;
    float pressure;
    float maximumPossiblePressure;
    float radius;
    float radiusVariance;
    float altitudeAngle;
    float azimuthAngle;
    uint8_t _pad[32];
};

struct PointerSample {
    int id = -1;
    float x = 0.0f;
    float y = 0.0f;
    int phase = 0;
};

struct OrigDrivetrainState {
    uintptr_t dt = 0;
    bool saved = false;
    bool shifter = false;
    bool automatic = true;
    bool autoReverse = true;
    bool autoClutch = true;
    float shiftTime = 0.2f;
    float finalDrive = 3.5f;
};

struct LayoutRects {
    float sw = 1920.f;
    float sh = 1080.f;
    float sc = 1.0f;
    float uisc = 1.0f;

    float clX = 0.f, clY = 0.f, clW = 106.f, clH = 204.f;
    float gbX = 0.f, gbY = 0.f, gbW = 296.f, gbH = 228.f;

    float hdrH = 36.f;
    float editX = 0.f, editY = 0.f, editW = 56.f, editH = 24.f;

    float gateX = 0.f, gateY = 0.f, gateW = 0.f, gateH = 0.f;
};

struct HGateGrid {
    float colX[3];
    float cellW;
    float topY, rowH;
    float neuX, neuY, neuW, neuH;
    float botY;
};

inline int (*fn_Input_get_touchCount)(void* method) = nullptr;
inline void (*fn_Input_GetTouch_Injected)(int index, UnityTouch* ret, void* method) = nullptr;
inline bool (*fn_Input_GetMouseButton)(int button, void* method) = nullptr;
inline void (*fn_Input_get_mousePosition_Injected)(Vector3* ret, void* method) = nullptr;
inline int (*fn_Screen_get_width)(void* method) = nullptr;
inline int (*fn_Screen_get_height)(void* method) = nullptr;
inline void (*fn_Drivetrain_Shift)(void* drivetrain, int gear) = nullptr;
inline void (*fn_Drivetrain_StartEngine)(void* drivetrain) = nullptr;
inline bool (*fn_is_valid_unity_obj)(void* obj) = nullptr;

inline std::atomic<bool> g_in_match{false};
inline std::atomic<uintptr_t> g_local_car_transform{0};
inline std::atomic<uintptr_t> g_active_drivetrain{0};
inline std::atomic<int64_t> g_last_local_cc_ms{0};
inline std::atomic<float> g_disp_w{1920.0f};
inline std::atomic<float> g_disp_h{1080.0f};
inline std::atomic<bool> g_menu_blocked{false};
inline std::atomic<float> g_pedal_pos_vis{0.0f};
inline std::atomic<float> g_live_rpm_vis{850.0f};
inline std::atomic<float> g_live_max_rpm_vis{7000.0f};
inline std::atomic<bool> g_in_bite_zone_vis{false};
inline std::atomic<float> g_grind_flash_vis{0.0f};
inline std::atomic<float> g_knob_nx_vis{0.0f};
inline std::atomic<float> g_knob_ny_vis{0.0f};

inline OrigDrivetrainState s_saved;

inline std::atomic<int> g_manual_gear{0};
inline std::atomic<bool> g_pending_shift{false};

inline float g_pedal_raw_target = 0.0f;
inline float g_pedal_pos = 0.0f;
inline float g_clutch_engagement = 1.0f;
inline float g_auto_shift_clutch_timer = 0.0f;
inline float g_grind_flash_timer = 0.0f;
inline bool g_in_bite_zone = false;

inline float g_live_rpm = 850.0f;
inline float g_live_max_rpm = 7000.0f;
inline float g_live_speed_kmh = 0.0f;

inline float g_knob_nx = 0.0f;
inline float g_knob_ny = 0.0f;

inline int s_clutch_fid = -1;
inline int s_gb_fid = -1;
inline float s_clutch_down_y = 0.0f;
inline int s_drag_mode = 0;
inline int s_drag_fid = -1;
inline float s_drag_off_x = 0.0f;
inline float s_drag_off_y = 0.0f;
inline int s_last_layout_preset = -1;
inline bool s_prev_mouse_down = false;

inline std::atomic<int64_t> g_last_edit_toggle_ms{0};
inline int s_gb_start_col = -2;
inline std::atomic<int> g_pressed_gear_vis{-99};
inline int s_gl_drag_mode = 0;
inline float s_gl_drag_off_x = 0.0f;
inline float s_gl_drag_off_y = 0.0f;
inline bool s_gl_prev_down = false;

inline int64_t nowMs() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

inline float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

inline bool isHudActive() {
    return opt_manual_gearbox && !opt_drone_enabled && (g_in_match.load(std::memory_order_relaxed) || opt_manual_edit_pos);
}

inline void getGearTargetNorm(int g, float& nx, float& ny) {
    switch (g) {
        case 1:  nx = -1.0f; ny = -1.0f; break;
        case 2:  nx = -1.0f; ny =  1.0f; break;
        case 3:  nx =  0.0f; ny = -1.0f; break;
        case 4:  nx =  0.0f; ny =  1.0f; break;
        case 5:  nx =  1.0f; ny = -1.0f; break;
        case -1: nx =  1.0f; ny =  1.0f; break;
        default: nx =  0.0f; ny =  0.0f; break;
    }
}

inline const char* gearLabel(int g) {
    switch (g) {
        case -1: return "R";
        case 0:  return "N";
        case 1:  return "1";
        case 2:  return "2";
        case 3:  return "3";
        case 4:  return "4";
        case 5:  return "5";
        default: return "N";
    }
}

inline LayoutRects computeLayout(float sw, float sh) {
    LayoutRects L;
    L.sw = sw > 1.f ? sw : 1920.f;
    L.sh = sh > 1.f ? sh : 1080.f;
    L.sc = L.sw / 1920.f;
    L.uisc = clampf(opt_manual_ui_scale, 0.70f, 1.40f);
    float m = L.sc * L.uisc;

    if (s_last_layout_preset == -1) {
        s_last_layout_preset = opt_manual_layout_preset;
    } else if (s_last_layout_preset != opt_manual_layout_preset) {
        s_last_layout_preset = opt_manual_layout_preset;
        opt_gearbox_x = -1.0f;
        opt_gearbox_y = -1.0f;
        opt_clutch_x = -1.0f;
        opt_clutch_y = -1.0f;
    }
    if (btn_manual_reset_pos) {
        btn_manual_reset_pos = false;
        opt_gearbox_x = -1.0f;
        opt_gearbox_y = -1.0f;
        opt_clutch_x = -1.0f;
        opt_clutch_y = -1.0f;
        saveConfig();
    }

    L.clW = 106.f * m;
    L.clH = 204.f * m;
    L.gbW = 296.f * m;
    L.gbH = 228.f * m;

    float defClX = 0.f, defClY = 0.f;
    float defGbX = 0.f, defGbY = 0.f;

    if (opt_manual_layout_preset == 1) {

        defClX = 110.f * L.sc;
        defClY = L.sh - L.clH - 330.f * L.sc;
        defGbX = L.sw * 0.5f + 64.f * L.sc;
        defGbY = L.sh - L.gbH - 250.f * L.sc;
    } else {

        defClX = L.sw * 0.5f + 136.f * L.sc;
        defClY = L.sh - L.clH - 30.f * L.sc;
        defGbX = L.sw * 0.5f + 64.f * L.sc;
        defGbY = defClY - L.gbH - 14.f * L.sc;
    }

    L.clX = (opt_clutch_x >= 0.f) ? opt_clutch_x : defClX;
    L.clY = (opt_clutch_y >= 0.f) ? opt_clutch_y : defClY;
    L.gbX = (opt_gearbox_x >= 0.f) ? opt_gearbox_x : defGbX;
    L.gbY = (opt_gearbox_y >= 0.f) ? opt_gearbox_y : defGbY;

    float margin = 4.f * L.sc;
    L.clX = clampf(L.clX, margin, L.sw - L.clW - margin);
    L.clY = clampf(L.clY, margin, L.sh - L.clH - margin);
    L.gbX = clampf(L.gbX, margin, L.sw - L.gbW - margin);
    L.gbY = clampf(L.gbY, margin, L.sh - L.gbH - margin);

    L.hdrH = 36.f * m;
    L.editW = 56.f * m;
    L.editH = 24.f * m;
    L.editX = L.gbX + L.gbW - L.editW - 8.f * m;
    L.editY = L.gbY + (L.hdrH - L.editH) * 0.5f;

    L.gateX = L.gbX + 10.f * m;
    L.gateY = L.gbY + L.hdrH + 6.f * m;
    L.gateW = L.gbW - 20.f * m;
    L.gateH = L.gbH - L.hdrH - 14.f * m;

    return L;
}

inline HGateGrid computeHGateGrid(const LayoutRects& L) {
    float m = L.sc * L.uisc;
    HGateGrid G{};
    float colGap = 10.f * m;
    float rowGap = 8.f * m;
    G.cellW = (L.gateW - colGap * 2.0f) / 3.0f;
    G.colX[0] = L.gateX;
    G.colX[1] = L.gateX + G.cellW + colGap;
    G.colX[2] = L.gateX + (G.cellW + colGap) * 2.0f;

    G.neuH = 38.f * m;
    G.rowH = (L.gateH - G.neuH - rowGap * 2.0f) * 0.5f;
    G.topY = L.gateY;
    G.neuY = G.topY + G.rowH + rowGap;
    G.botY = G.neuY + G.neuH + rowGap;
    G.neuX = L.gateX;
    G.neuW = L.gateW;
    return G;
}

inline bool hitRect(float px, float py, float rx, float ry, float rw, float rh, float pad = 0.0f) {
    return px >= (rx - pad) && px <= (rx + rw + pad) && py >= (ry - pad) && py <= (ry + rh + pad);
}

inline void tryRequestGear(int desiredGear) {
    if (desiredGear < -1 || desiredGear > 5) return;
    int cur = g_manual_gear.load(std::memory_order_relaxed);
    if (desiredGear == cur) return;

    if (desiredGear != 0) {
        if (opt_manual_clutch_mode == 0) {
            float pressed = std::max(g_pedal_pos, g_pedal_raw_target);
            if (pressed < opt_clutch_shift_threshold) {
                g_grind_flash_timer = 0.45f;
                return;
            }
        } else {
            g_auto_shift_clutch_timer = 0.14f;
        }
    }

    g_manual_gear.store(desiredGear, std::memory_order_relaxed);
    g_pending_shift.store(true, std::memory_order_relaxed);
}

inline void restoreLiveDrivetrain(uintptr_t liveDt) {
    if (s_saved.saved && liveDt != 0 && s_saved.dt == liveDt &&
        fn_is_valid_unity_obj && fn_is_valid_unity_obj((void*)liveDt))
    {
        *reinterpret_cast<bool*>(liveDt + 0xFC) = s_saved.shifter;
        *reinterpret_cast<bool*>(liveDt + 0xFD) = s_saved.automatic;
        *reinterpret_cast<bool*>(liveDt + 0xFE) = s_saved.autoReverse;
        *reinterpret_cast<bool*>(liveDt + 0x110) = s_saved.autoClutch;
        *reinterpret_cast<float*>(liveDt + 0x108) = s_saved.shiftTime;
        *reinterpret_cast<float*>(liveDt + 0xF4) = s_saved.finalDrive;
        *reinterpret_cast<float*>(liveDt + 0x138) = 1.0f;

        uintptr_t clutchPtr = 0;
        KittyMemory::memRead(&clutchPtr, reinterpret_cast<void*>(liveDt + 0x30), sizeof(uintptr_t));
        if (clutchPtr > 0x10000 && clutchPtr < 0x7FFFFFFFFFFF) {
            *reinterpret_cast<float*>(clutchPtr + 0x18) = 1.0f;
        }
    }
    s_saved = {};
}

inline void onRoomExit() {

    s_saved = {};
    g_in_match.store(false, std::memory_order_relaxed);
    g_local_car_transform.store(0, std::memory_order_relaxed);
    g_active_drivetrain.store(0, std::memory_order_relaxed);
    g_last_local_cc_ms.store(0, std::memory_order_relaxed);
    g_manual_gear.store(0, std::memory_order_relaxed);
    g_pending_shift.store(false, std::memory_order_relaxed);
    g_pedal_raw_target = 0.0f;
    g_pedal_pos = 0.0f;
    g_pedal_pos_vis.store(0.0f, std::memory_order_relaxed);
    g_clutch_engagement = 1.0f;
    g_auto_shift_clutch_timer = 0.0f;
    g_grind_flash_timer = 0.0f;
    g_grind_flash_vis.store(0.0f, std::memory_order_relaxed);
    g_in_bite_zone = false;
    g_in_bite_zone_vis.store(false, std::memory_order_relaxed);
    g_live_rpm = 850.0f;
    g_live_rpm_vis.store(850.0f, std::memory_order_relaxed);
    g_live_max_rpm = 7000.0f;
    g_live_max_rpm_vis.store(7000.0f, std::memory_order_relaxed);
    g_knob_nx = 0.0f;
    g_knob_ny = 0.0f;
    g_knob_nx_vis.store(0.0f, std::memory_order_relaxed);
    g_knob_ny_vis.store(0.0f, std::memory_order_relaxed);
    s_clutch_fid = -1;
    s_gb_fid = -1;
    s_gb_start_col = -2;
    g_pressed_gear_vis.store(-99, std::memory_order_relaxed);
    s_clutch_down_y = 0.0f;
    s_drag_mode = 0;
    s_drag_fid = -1;
    s_gl_drag_mode = 0;
    s_gl_prev_down = false;
    opt_manual_edit_pos = false;
}

inline void ensureDrivetrainCaptured(void* cc, uintptr_t dt) {
    if (!dt || !fn_is_valid_unity_obj || !fn_is_valid_unity_obj((void*)dt)) return;
    if (s_saved.saved && s_saved.dt == dt) return;
    if (s_saved.saved && s_saved.dt != dt) {

        s_saved = {};
    }

    s_saved.dt = dt;
    s_saved.saved = true;
    KittyMemory::memRead(&s_saved.shifter,     reinterpret_cast<void*>(dt + 0xFC),  sizeof(bool));
    KittyMemory::memRead(&s_saved.automatic,   reinterpret_cast<void*>(dt + 0xFD),  sizeof(bool));
    KittyMemory::memRead(&s_saved.autoReverse, reinterpret_cast<void*>(dt + 0xFE),  sizeof(bool));
    KittyMemory::memRead(&s_saved.autoClutch,  reinterpret_cast<void*>(dt + 0x110), sizeof(bool));
    KittyMemory::memRead(&s_saved.shiftTime,   reinterpret_cast<void*>(dt + 0x108), sizeof(float));
    KittyMemory::memRead(&s_saved.finalDrive,  reinterpret_cast<void*>(dt + 0xF4),  sizeof(float));
    if (s_saved.finalDrive < 0.5f || s_saved.finalDrive > 20.0f) s_saved.finalDrive = 3.5f;

    float speedKmh = 0.0f;
    if (cc) KittyMemory::memRead(&speedKmh, reinterpret_cast<void*>((uintptr_t)cc + 0x9C), sizeof(float));

    int curGear = *reinterpret_cast<int*>(dt + 0x18C);
    int firstG = *reinterpret_cast<int*>(dt + 0xEC);
    int revG = *reinterpret_cast<int*>(dt + 0xF0);
    if (firstG <= 0) firstG = 2;

    if (fabsf(speedKmh) < 8.0f) {
        g_manual_gear.store(0, std::memory_order_relaxed);
    } else if (curGear == revG) {
        g_manual_gear.store(-1, std::memory_order_relaxed);
    } else if (curGear >= firstG) {
        int m = curGear - firstG + 1;
        if (m < 1) m = 1;
        if (m > 5) m = 5;
        g_manual_gear.store(m, std::memory_order_relaxed);
    } else {
        g_manual_gear.store(0, std::memory_order_relaxed);
    }
    g_pending_shift.store(true, std::memory_order_relaxed);

    float tx = 0.0f, ty = 0.0f;
    getGearTargetNorm(g_manual_gear.load(std::memory_order_relaxed), tx, ty);
    g_knob_nx = tx;
    g_knob_ny = ty;
}

inline int resolveDtGearAndOverdrive(uintptr_t dt, int manualGear) {
    void* grArr = *reinterpret_cast<void**>(dt + 0xE0);
    int arrLen = 0;
    if (grArr && (uintptr_t)grArr >= 0x10000 && (uintptr_t)grArr < 0x7FFFFFFFFFFF) {
        arrLen = *reinterpret_cast<int*>((uintptr_t)grArr + 0x18);
    }
    if (arrLen < 3) return *reinterpret_cast<int*>(dt + 0x18C);

    int neuG = *reinterpret_cast<int*>(dt + 0xE8);
    int firstG = *reinterpret_cast<int*>(dt + 0xEC);
    int revG = *reinterpret_cast<int*>(dt + 0xF0);
    if (neuG < 0 || neuG >= arrLen) neuG = 1;
    if (firstG <= 0 || firstG >= arrLen) firstG = 2;
    if (revG < 0 || revG >= arrLen) revG = 0;

    float desiredFinal = s_saved.saved ? s_saved.finalDrive : *reinterpret_cast<float*>(dt + 0xF4);
    int targetDtGear = neuG;

    if (manualGear == -1) {
        targetDtGear = revG;
    } else if (manualGear == 0) {
        targetDtGear = neuG;
    } else {
        int idx = firstG + manualGear - 1;
        if (idx < arrLen) {
            targetDtGear = idx;
        } else {

            targetDtGear = arrLen - 1;
            if (manualGear == 5 && s_saved.saved) {
                desiredFinal = s_saved.finalDrive * 0.80f;
            }
        }
    }

    *reinterpret_cast<float*>(dt + 0xF4) = desiredFinal;
    return targetDtGear;
}

inline float computeClutchEngagement(float depress) {
    if (g_manual_gear.load(std::memory_order_relaxed) == 0) {
        return 0.0f;
    }
    float u = clampf(1.0f - depress, 0.0f, 1.0f);
    float bite = clampf(opt_clutch_bite_point, 0.15f, 0.85f);
    float sharp = clampf(opt_clutch_sharpness, 0.50f, 3.00f);
    float halfW = 0.28f / std::max(0.45f, sharp);
    float lo = bite - halfW;
    float hi = bite + halfW;
    float t = clampf((u - lo) / std::max(0.05f, hi - lo), 0.0f, 1.0f);
    float s = t * t * (3.0f - 2.0f * t);
    float eng = powf(s, 0.65f + sharp * 0.35f);
    return clampf(eng, 0.0f, 1.0f);
}

inline void applyClutchAndGearToEngine(void* cc, uintptr_t dt) {
    if (!cc || !dt || !fn_is_valid_unity_obj || !fn_is_valid_unity_obj((void*)dt)) return;

    int mGear = g_manual_gear.load(std::memory_order_relaxed);
    int targetDtGear = resolveDtGearAndOverdrive(dt, mGear);

    int curGear = *reinterpret_cast<int*>(dt + 0x18C);
    int nextGear = *reinterpret_cast<int*>(dt + 0x1EC);
    bool changing = *reinterpret_cast<bool*>(dt + 0x1E8);

    uintptr_t clutchPtr = 0;
    KittyMemory::memRead(&clutchPtr, reinterpret_cast<void*>(dt + 0x30), sizeof(uintptr_t));
    bool hasClutch = (clutchPtr > 0x10000 && clutchPtr < 0x7FFFFFFFFFFF);

    if (g_pending_shift.exchange(false, std::memory_order_relaxed) ||
        (curGear != targetDtGear && (!changing || nextGear != targetDtGear)))
    {
        *reinterpret_cast<bool*>(dt + 0x1E8) = false;
        *reinterpret_cast<bool*>(dt + 0x180) = true;
        if (hasClutch) {
            *reinterpret_cast<float*>(clutchPtr + 0x18) = 0.0f;
        }
        if (fn_Drivetrain_Shift) {
            fn_Drivetrain_Shift(reinterpret_cast<void*>(dt), targetDtGear);
        }
        *reinterpret_cast<int*>(dt + 0x1EC) = targetDtGear;
    }

    float effDepress = (g_auto_shift_clutch_timer > 0.0f) ? 1.0f : g_pedal_pos;
    float engagement = computeClutchEngagement(effDepress);
    g_clutch_engagement = engagement;
    g_in_bite_zone = (mGear != 0 && engagement > 0.06f && engagement < 0.92f);

    float clutchIn = 1.0f - engagement;
    *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(cc) + 0x70) = clutchIn;
    *reinterpret_cast<float*>(dt + 0x138) = engagement;
    if (hasClutch) {
        *reinterpret_cast<float*>(clutchPtr + 0x18) = engagement;
    }
}

inline void onCarControllerPreUpdate(void* cc, uintptr_t dt) {
    if (!opt_manual_gearbox || opt_drone_enabled || !g_in_match.load(std::memory_order_relaxed)) {
        restoreLiveDrivetrain(dt);
        return;
    }
    if (!cc || !dt || !fn_is_valid_unity_obj || !fn_is_valid_unity_obj((void*)dt)) return;

    ensureDrivetrainCaptured(cc, dt);

    *reinterpret_cast<bool*>(dt + 0xAC) = false;
    *reinterpret_cast<bool*>(dt + 0xFC) = true;
    *reinterpret_cast<bool*>(dt + 0xFD) = false;
    *reinterpret_cast<bool*>(dt + 0xFE) = false;
    *reinterpret_cast<bool*>(dt + 0x110) = false;
    *reinterpret_cast<float*>(dt + 0x108) = 0.02f;
    *reinterpret_cast<bool*>(reinterpret_cast<uintptr_t>(cc) + 0x100) = false;

    float rpm = *reinterpret_cast<float*>(dt + 0x190);
    if (rpm <= 10.0f && fn_Drivetrain_StartEngine) {
        fn_Drivetrain_StartEngine(reinterpret_cast<void*>(dt));
        rpm = *reinterpret_cast<float*>(dt + 0x190);
    }
    if (rpm < 550.0f) {
        *reinterpret_cast<float*>(dt + 0x190) = 650.0f;
    }
}

inline void onCarControllerPostUpdate(void* cc, uintptr_t dt) {
    if (!opt_manual_gearbox || opt_drone_enabled || !g_in_match.load(std::memory_order_relaxed)) return;
    if (!cc || !dt || !fn_is_valid_unity_obj || !fn_is_valid_unity_obj((void*)dt)) return;

    *reinterpret_cast<bool*>(reinterpret_cast<uintptr_t>(cc) + 0x100) = false;
    applyClutchAndGearToEngine(cc, dt);

    g_live_rpm = *reinterpret_cast<float*>(dt + 0x190);
    g_live_max_rpm = *reinterpret_cast<float*>(dt + 0xA8);
    if (g_live_max_rpm < 2000.0f) g_live_max_rpm = 7000.0f;
    float spd = 0.0f;
    KittyMemory::memRead(&spd, reinterpret_cast<void*>((uintptr_t)cc + 0x9C), sizeof(float));
    g_live_speed_kmh = fabsf(spd);

    g_live_rpm_vis.store(g_live_rpm, std::memory_order_relaxed);
    g_live_max_rpm_vis.store(g_live_max_rpm, std::memory_order_relaxed);
    g_in_bite_zone_vis.store(g_in_bite_zone, std::memory_order_relaxed);
}

inline void onCarControllerPreFixedUpdate(void* cc, uintptr_t dt) {
    if (!opt_manual_gearbox || opt_drone_enabled || !g_in_match.load(std::memory_order_relaxed)) {
        restoreLiveDrivetrain(dt);
        return;
    }
    if (!cc || !dt || !fn_is_valid_unity_obj || !fn_is_valid_unity_obj((void*)dt)) return;

    *reinterpret_cast<bool*>(dt + 0x110) = false;
    applyClutchAndGearToEngine(cc, dt);
    g_in_bite_zone_vis.store(g_in_bite_zone, std::memory_order_relaxed);
}

inline void pollTouchesAndStep(float dtSec, bool menuBlocked) {
    if (dtSec < 0.001f || dtSec > 0.25f) dtSec = 0.016f;

    if (g_auto_shift_clutch_timer > 0.0f) {
        g_auto_shift_clutch_timer = std::max(0.0f, g_auto_shift_clutch_timer - dtSec);
    }
    if (g_grind_flash_timer > 0.0f) {
        g_grind_flash_timer = std::max(0.0f, g_grind_flash_timer - dtSec);
    }

    if (!isHudActive() || menuBlocked) {
        s_clutch_fid = -1;
        s_gb_fid = -1;
        s_gb_start_col = -2;
        g_pressed_gear_vis.store(-99, std::memory_order_relaxed);
        s_drag_mode = 0;
        s_drag_fid = -1;
        g_pedal_raw_target = 0.0f;
        g_pedal_pos = std::max(0.0f, g_pedal_pos - opt_clutch_release_speed * dtSec);
        g_pedal_pos_vis.store(g_pedal_pos, std::memory_order_relaxed);
        g_grind_flash_vis.store(g_grind_flash_timer, std::memory_order_relaxed);
        return;
    }

    int uw = fn_Screen_get_width ? fn_Screen_get_width(nullptr) : 0;
    int uh = fn_Screen_get_height ? fn_Screen_get_height(nullptr) : 0;
    float sw = g_disp_w.load(std::memory_order_relaxed);
    float sh = g_disp_h.load(std::memory_order_relaxed);
    if (sw <= 1.f && uw > 1) sw = (float)uw;
    if (sh <= 1.f && uh > 1) sh = (float)uh;
    if (sw <= 1.f || sh <= 1.f) return;

    LayoutRects L = computeLayout(sw, sh);

    PointerSample pts[12];
    int pCount = 0;

    if (fn_Input_get_touchCount && fn_Input_GetTouch_Injected) {
        int tc = fn_Input_get_touchCount(nullptr);
        if (tc < 0) tc = 0;
        if (tc > 12) tc = 12;
        for (int i = 0; i < tc; i++) {
            UnityTouch ut{};
            fn_Input_GetTouch_Injected(i, &ut, nullptr);
            float sx = (uw > 1) ? (ut.posX * (sw / (float)uw)) : ut.posX;
            float sy = (uh > 1) ? (((float)uh - ut.posY) * (sh / (float)uh)) : (sh - ut.posY);
            pts[pCount++] = { ut.fingerId, sx, sy, ut.phase };
        }
    }
    if (pCount == 0 && fn_Input_GetMouseButton && fn_Input_get_mousePosition_Injected) {
        bool mDown = fn_Input_GetMouseButton(0, nullptr);
        if (mDown || s_prev_mouse_down) {
            Vector3 mp{};
            fn_Input_get_mousePosition_Injected(&mp, nullptr);
            int ph = 2;
            if (mDown && !s_prev_mouse_down) ph = 0;
            else if (mDown && s_prev_mouse_down) ph = 1;
            else ph = 3;
            float sx = (uw > 1) ? (mp.x * (sw / (float)uw)) : mp.x;
            float sy = (uh > 1) ? (((float)uh - mp.y) * (sh / (float)uh)) : (sh - mp.y);
            pts[pCount++] = { 999, sx, sy, ph };
        }
        s_prev_mouse_down = mDown;
    } else {
        s_prev_mouse_down = false;
    }

    auto findSample = [&](int fid) -> const PointerSample* {
        for (int i = 0; i < pCount; i++) {
            if (pts[i].id == fid && pts[i].phase != 3 && pts[i].phase != 4) {
                return &pts[i];
            }
        }
        return nullptr;
    };

    if (opt_manual_edit_pos) {
        s_clutch_fid = -1;
        s_gb_fid = -1;
        s_gb_start_col = -2;
        g_pressed_gear_vis.store(-99, std::memory_order_relaxed);
        s_drag_mode = 0;
        s_drag_fid = -1;
        g_pedal_raw_target = 0.0f;
        g_pedal_pos = std::max(0.0f, g_pedal_pos - opt_clutch_release_speed * dtSec);
        g_pedal_pos_vis.store(g_pedal_pos, std::memory_order_relaxed);
        g_grind_flash_vis.store(g_grind_flash_timer, std::memory_order_relaxed);
        return;
    }

    for (int i = 0; i < pCount; i++) {
        if (pts[i].phase == 0 && hitRect(pts[i].x, pts[i].y, L.editX, L.editY, L.editW, L.editH, 8.f * L.sc)) {
            int64_t tNow = nowMs();
            if (tNow - g_last_edit_toggle_ms.load(std::memory_order_relaxed) > 300) {
                g_last_edit_toggle_ms.store(tNow, std::memory_order_relaxed);
                opt_manual_edit_pos = true;
                s_drag_mode = 0;
                s_drag_fid = -1;
                s_clutch_fid = -1;
                s_gb_fid = -1;
                s_gb_start_col = -2;
                g_pressed_gear_vis.store(-99, std::memory_order_relaxed);
            }
            return;
        }
    }

    if (s_clutch_fid != -1) {
        if (!findSample(s_clutch_fid)) {
            s_clutch_fid = -1;
        }
    }
    if (s_clutch_fid == -1) {
        for (int i = 0; i < pCount; i++) {
            if (pts[i].phase == 0 && pts[i].id != s_gb_fid &&
                hitRect(pts[i].x, pts[i].y, L.clX, L.clY, L.clW, L.clH, 12.f * L.sc))
            {
                s_clutch_fid = pts[i].id;
                s_clutch_down_y = pts[i].y;
                break;
            }
        }
    }
    if (s_clutch_fid != -1) {
        const PointerSample* cp = findSample(s_clutch_fid);
        if (cp) {
            if (opt_clutch_input_mode == 1) {

                float topY = L.clY + 26.f * L.sc * L.uisc;
                float botY = L.clY + L.clH - 22.f * L.sc * L.uisc;
                float norm = clampf((cp->y - topY) / std::max(10.f, botY - topY), 0.0f, 1.0f);
                g_pedal_raw_target = clampf(0.10f + norm * 0.90f, 0.05f, 1.0f);
            } else {

                float dy = cp->y - s_clutch_down_y;
                if (dy < -18.f * L.sc) {
                    g_pedal_raw_target = clampf(1.0f + (dy + 18.f * L.sc) / (115.f * L.sc * L.uisc), 0.08f, 1.0f);
                } else {
                    g_pedal_raw_target = 1.0f;
                }
            }
        }
    } else {
        g_pedal_raw_target = 0.0f;
    }

    if (g_pedal_raw_target >= g_pedal_pos) {
        g_pedal_pos += (g_pedal_raw_target - g_pedal_pos) * std::min(1.0f, dtSec * 36.0f);
    } else {
        g_pedal_pos = std::max(g_pedal_raw_target, g_pedal_pos - opt_clutch_release_speed * dtSec);
    }

    if (s_gb_fid != -1) {
        if (!findSample(s_gb_fid)) {
            s_gb_fid = -1;
            s_gb_start_col = -2;
            g_pressed_gear_vis.store(-99, std::memory_order_relaxed);
        }
    }
    if (s_gb_fid == -1) {
        for (int i = 0; i < pCount; i++) {
            if (pts[i].phase == 0 && pts[i].id != s_clutch_fid &&
                !hitRect(pts[i].x, pts[i].y, L.editX, L.editY, L.editW, L.editH, 8.f * L.sc) &&
                hitRect(pts[i].x, pts[i].y, L.gbX, L.gbY, L.gbW, L.gbH, 6.f * L.sc))
            {
                s_gb_fid = pts[i].id;
                s_gb_start_col = -2;
                break;
            }
        }
    }

    if (s_gb_fid != -1) {
        const PointerSample* gp = findSample(s_gb_fid);
        if (gp) {
            float m = L.sc * L.uisc;
            if (opt_manual_ui_style == 0) {
                HGateGrid G = computeHGateGrid(L);
                const int topGears[3] = { 1, 3, 5 };
                const int botGears[3] = { 2, 4, -1 };

                if (gp->phase == 0) {
                    bool hitAny = false;
                    for (int c = 0; c < 3; c++) {
                        if (hitRect(gp->x, gp->y, G.colX[c], G.topY, G.cellW, G.rowH, 3.f * m)) {
                            s_gb_start_col = c;
                            g_pressed_gear_vis.store(topGears[c], std::memory_order_relaxed);
                            tryRequestGear(topGears[c]);
                            hitAny = true;
                            break;
                        }
                        if (hitRect(gp->x, gp->y, G.colX[c], G.botY, G.cellW, G.rowH, 3.f * m)) {
                            s_gb_start_col = c;
                            g_pressed_gear_vis.store(botGears[c], std::memory_order_relaxed);
                            tryRequestGear(botGears[c]);
                            hitAny = true;
                            break;
                        }
                    }
                    if (!hitAny && hitRect(gp->x, gp->y, G.neuX, G.neuY, G.neuW, G.neuH, 2.f * m)) {
                        s_gb_start_col = -1;
                        g_pressed_gear_vis.store(0, std::memory_order_relaxed);
                        tryRequestGear(0);
                    }
                } else {

                    int activeCol = -1;
                    float hyst = 14.f * m;
                    if (s_gb_start_col >= 0 && s_gb_start_col <= 2 &&
                        gp->x >= G.colX[s_gb_start_col] - hyst &&
                        gp->x <= G.colX[s_gb_start_col] + G.cellW + hyst)
                    {
                        activeCol = s_gb_start_col;
                    } else {
                        for (int c = 0; c < 3; c++) {
                            if (gp->x >= G.colX[c] - 2.f * m && gp->x <= G.colX[c] + G.cellW + 2.f * m) {
                                activeCol = c;
                                s_gb_start_col = c;
                                break;
                            }
                        }
                    }

                    if (activeCol >= 0 && activeCol <= 2) {
                        if (gp->y <= G.topY + G.rowH + 2.f * m) {
                            int tg = topGears[activeCol];
                            g_pressed_gear_vis.store(tg, std::memory_order_relaxed);
                            tryRequestGear(tg);
                        } else if (gp->y >= G.botY - 2.f * m) {
                            int bg = botGears[activeCol];
                            g_pressed_gear_vis.store(bg, std::memory_order_relaxed);
                            tryRequestGear(bg);
                        }
                    } else if (s_gb_start_col == -1 && hitRect(gp->x, gp->y, G.neuX, G.neuY, G.neuW, G.neuH, 4.f * m)) {
                        g_pressed_gear_vis.store(0, std::memory_order_relaxed);
                    }
                }
            } else {

                float gap = 10.f * m;
                float bw = (L.gateW - gap) * 0.5f;
                float topH = (L.gateH - gap) * 0.62f;
                float botH = (L.gateH - gap) * 0.38f;
                float botY = L.gateY + topH + gap;
                int hitAction = -99;
                if (hitRect(gp->x, gp->y, L.gateX, L.gateY, bw, topH, 3.f * m)) hitAction = -10;
                else if (hitRect(gp->x, gp->y, L.gateX + bw + gap, L.gateY, bw, topH, 3.f * m)) hitAction = +10;
                else if (hitRect(gp->x, gp->y, L.gateX, botY, bw, botH, 3.f * m)) hitAction = 0;
                else if (hitRect(gp->x, gp->y, L.gateX + bw + gap, botY, bw, botH, 3.f * m)) hitAction = -1;

                g_pressed_gear_vis.store(hitAction, std::memory_order_relaxed);
                if (gp->phase == 0 && hitAction != -99) {
                    int cur = g_manual_gear.load(std::memory_order_relaxed);
                    if (hitAction == -10) {
                        if (cur > -1) tryRequestGear(cur - 1);
                    } else if (hitAction == +10) {
                        if (cur < 5) tryRequestGear(cur + 1);
                    } else {
                        tryRequestGear(hitAction);
                    }
                }
            }
        }
    } else {
        s_gb_start_col = -2;
        g_pressed_gear_vis.store(-99, std::memory_order_relaxed);
    }

    g_pedal_pos_vis.store(g_pedal_pos, std::memory_order_relaxed);
    g_grind_flash_vis.store(g_grind_flash_timer, std::memory_order_relaxed);
    g_knob_nx_vis.store(g_knob_nx, std::memory_order_relaxed);
    g_knob_ny_vis.store(g_knob_ny, std::memory_order_relaxed);
}

inline ImU32 withAlpha(ImU32 col, float aMul) {
    int a = (int)(((col >> 24) & 0xFF) * clampf(aMul, 0.0f, 1.0f));
    return (col & 0x00FFFFFF) | ((ImU32)a << 24);
}

inline void drawChamferedPedalPoly(
    ImDrawList* dl,
    float cx, float topY, float botY,
    float topHW, float botHW, float cut,
    ImU32 fillCol, ImU32 brdCol, float brdTh)
{
    ImVec2 pts[8] = {
        ImVec2(cx - topHW + cut, topY),
        ImVec2(cx + topHW - cut, topY),
        ImVec2(cx + topHW,       topY + cut),
        ImVec2(cx + botHW,       botY - cut),
        ImVec2(cx + botHW - cut, botY),
        ImVec2(cx - botHW + cut, botY),
        ImVec2(cx - botHW,       botY - cut),
        ImVec2(cx - topHW,       topY + cut)
    };
    dl->AddConvexPolyFilled(pts, 8, fillCol);
    if ((brdCol >> 24) > 0 && brdTh > 0.05f) {
        dl->AddPolyline(pts, 8, brdCol, ImDrawFlags_Closed, brdTh);
    }
}

inline void render(ImFont* font, bool menuVisible) {
    ImGuiIO& io = ImGui::GetIO();
    float sw = io.DisplaySize.x;
    float sh = io.DisplaySize.y;
    if (sw > 1.f && sh > 1.f) {
        g_disp_w.store(sw, std::memory_order_relaxed);
        g_disp_h.store(sh, std::memory_order_relaxed);
    }

    if (!isHudActive()) {
        s_gl_drag_mode = 0;
        s_gl_prev_down = false;
        return;
    }
    if (sw <= 1.f || sh <= 1.f) return;

    ImDrawList* dl = menuVisible ? ImGui::GetBackgroundDrawList() : ImGui::GetForegroundDrawList();
    if (!dl) return;
    if (!font) font = ImGui::GetFont();

    LayoutRects L = computeLayout(sw, sh);

    float barW = 540.f * L.sc;
    float barH = 44.f * L.sc;
    float barX = (sw - barW) * 0.5f;
    float barY = 16.f * L.sc;
    float rstW = 92.f * L.sc, rstH = 32.f * L.sc;
    float rstX = barX + barW - 210.f * L.sc, rstY = barY + (barH - rstH) * 0.5f;
    float okW = 104.f * L.sc, okH = 32.f * L.sc;
    float okX = barX + barW - okW - 8.f * L.sc, okY = rstY;

    if (!menuVisible) {
        bool down = io.MouseDown[0];
        bool pressed = down && !s_gl_prev_down;
        bool released = !down && s_gl_prev_down;
        s_gl_prev_down = down;
        float mx = io.MousePos.x;
        float my = io.MousePos.y;

        if (!opt_manual_edit_pos) {
            if (pressed && hitRect(mx, my, L.editX, L.editY, L.editW, L.editH, 6.f * L.sc)) {
                int64_t tNow = nowMs();
                if (tNow - g_last_edit_toggle_ms.load(std::memory_order_relaxed) > 300) {
                    g_last_edit_toggle_ms.store(tNow, std::memory_order_relaxed);
                    opt_manual_edit_pos = true;
                    s_gl_drag_mode = 0;
                }
            }
        } else {
            if (pressed) {
                if (hitRect(mx, my, okX, okY, okW, okH, 6.f * L.sc) ||
                    hitRect(mx, my, L.editX, L.editY, L.editW, L.editH, 8.f * L.sc))
                {
                    g_last_edit_toggle_ms.store(nowMs(), std::memory_order_relaxed);
                    opt_manual_edit_pos = false;
                    s_gl_drag_mode = 0;
                    saveConfig();
                } else if (hitRect(mx, my, rstX, rstY, rstW, rstH, 6.f * L.sc)) {
                    btn_manual_reset_pos = true;
                    s_gl_drag_mode = 0;
                    L = computeLayout(sw, sh);
                } else if (hitRect(mx, my, L.gbX, L.gbY, L.gbW, L.gbH, 4.f * L.sc)) {
                    s_gl_drag_mode = 1;
                    s_gl_drag_off_x = mx - L.gbX;
                    s_gl_drag_off_y = my - L.gbY;
                } else if (hitRect(mx, my, L.clX, L.clY, L.clW, L.clH, 6.f * L.sc)) {
                    s_gl_drag_mode = 2;
                    s_gl_drag_off_x = mx - L.clX;
                    s_gl_drag_off_y = my - L.clY;
                }
            }
            if (down && s_gl_drag_mode != 0) {
                float margin = 4.f * L.sc;
                if (s_gl_drag_mode == 1) {
                    opt_gearbox_x = clampf(mx - s_gl_drag_off_x, margin, sw - L.gbW - margin);
                    opt_gearbox_y = clampf(my - s_gl_drag_off_y, margin, sh - L.gbH - margin);
                } else if (s_gl_drag_mode == 2) {
                    opt_clutch_x = clampf(mx - s_gl_drag_off_x, margin, sw - L.clW - margin);
                    opt_clutch_y = clampf(my - s_gl_drag_off_y, margin, sh - L.clH - margin);
                }
                L = computeLayout(sw, sh);
            }
            if (released && s_gl_drag_mode != 0) {
                s_gl_drag_mode = 0;
                saveConfig();
            }
        }
    } else {
        s_gl_prev_down = false;
        s_gl_drag_mode = 0;
    }

    float m = L.sc * L.uisc;

    ThemeColors theme = get_current_theme();
    ImU32 pvAcc  = podval_ui::activeAccentCol(theme, 1.0f);
    ImU32 pvKnob = podval_ui::accentKnobCol(theme, 1.0f);
    int ar = (pvAcc >> 0) & 0xFF;
    int ag = (pvAcc >> 8) & 0xFF;
    int ab = (pvAcc >> 16) & 0xFF;
    float op = clampf(opt_manual_ui_opacity, 0.40f, 1.0f) * (menuVisible ? 0.35f : 1.0f);

    ImU32 bgCol = withAlpha(IM_COL32(13, 13, 16, 255), op * 0.92f);
    ImU32 cardCol = withAlpha(IM_COL32(22, 22, 26, 255), op * 0.94f);
    ImU32 txtCol = withAlpha(podval_ui::kWhite, op);
    ImU32 subCol = withAlpha(podval_ui::kGrey, op);
    ImU32 accCol = IM_COL32(ar, ag, ab, (int)(255.f * op));
    ImU32 accSoft = IM_COL32(ar, ag, ab, (int)(55.f * op));
    ImU32 editGreen = IM_COL32(85, 238, 150, (int)(245.f * op));
    ImU32 brdCol = opt_manual_edit_pos
        ? editGreen
        : IM_COL32(255, 255, 255, (int)(56.f * op));

    int curGear = g_manual_gear.load(std::memory_order_relaxed);
    float pedalPosVis = g_pedal_pos_vis.load(std::memory_order_relaxed);
    float liveRpmVis = g_live_rpm_vis.load(std::memory_order_relaxed);
    float liveMaxRpmVis = g_live_max_rpm_vis.load(std::memory_order_relaxed);
    bool inBiteVis = g_in_bite_zone_vis.load(std::memory_order_relaxed);
    bool grindAlert = (g_grind_flash_vis.load(std::memory_order_relaxed) > 0.0f);
    float knobNxVis = g_knob_nx_vis.load(std::memory_order_relaxed);
    float knobNyVis = g_knob_ny_vis.load(std::memory_order_relaxed);

    {
        if (opt_manual_edit_pos) {
            dl->AddRectFilled(ImVec2(L.clX, L.clY), ImVec2(L.clX + L.clW, L.clY + L.clH), IM_COL32(25, 95, 55, (int)(55.f * op)), 14.f * m);
            dl->AddRect(ImVec2(L.clX, L.clY), ImVec2(L.clX + L.clW, L.clY + L.clH), (s_gl_drag_mode == 2 ? accCol : editGreen), 14.f * m, 0, 2.2f * m);
            if (font) {
                const char* tag = "ТАЩИ";
                float tfs = 12.f * m;
                ImVec2 tsz = font->CalcTextSizeA(tfs, FLT_MAX, 0.f, tag);
                dl->AddText(font, tfs, ImVec2(L.clX + (L.clW - tsz.x) * 0.5f, L.clY + L.clH - tsz.y - 4.f * m), editGreen, tag);
            }
        }

        float p = clampf(pedalPosVis, 0.0f, 1.0f);
        bool activePress = (p > 0.03f);

        float gx0 = L.clX + 4.f * m;
        float gx1 = gx0 + 7.f * m;
        float gy0 = L.clY + 42.f * m;
        float gy1 = L.clY + L.clH - 22.f * m;
        float gh = std::max(10.f, gy1 - gy0);
        dl->AddRectFilled(ImVec2(gx0, gy0), ImVec2(gx1, gy1), IM_COL32(10, 12, 18, (int)(185.f * op)), 3.5f * m);
        dl->AddRect(ImVec2(gx0, gy0), ImVec2(gx1, gy1), IM_COL32(255, 255, 255, (int)(35.f * op)), 3.5f * m, 0, 0.9f * m);
        float fillH = gh * p;
        if (fillH > 1.5f * m) {
            ImU32 gFill = inBiteVis ? IM_COL32(65, 245, 145, (int)(225.f * op)) : accCol;
            dl->AddRectFilled(ImVec2(gx0 + 1.f * m, gy0 + 1.f * m), ImVec2(gx1 - 1.f * m, gy0 + fillH), gFill, 3.f * m);
        }
        float biteY = gy0 + clampf(1.0f - opt_clutch_bite_point, 0.10f, 0.90f) * gh;
        dl->AddLine(ImVec2(gx0 - 2.f * m, biteY), ImVec2(gx1 + 3.f * m, biteY),
            inBiteVis ? IM_COL32(80, 255, 160, (int)(255.f * op)) : IM_COL32(255, 210, 75, (int)(220.f * op)),
            (inBiteVis ? 2.4f : 1.6f) * m);

        float pcx = L.clX + L.clW * 0.56f;
        float pivTop = L.clY + 6.f * m;
        float pivBot = pivTop + 15.f * m;
        float pivHW = 19.f * m;

        dl->AddRectFilled(ImVec2(pcx - pivHW, pivTop), ImVec2(pcx + pivHW, pivBot), IM_COL32(34, 38, 46, (int)(235.f * op)), 4.f * m);
        dl->AddRect(ImVec2(pcx - pivHW, pivTop), ImVec2(pcx + pivHW, pivBot), IM_COL32(180, 190, 210, (int)(110.f * op)), 4.f * m, 0, 1.1f * m);
        dl->AddCircleFilled(ImVec2(pcx, (pivTop + pivBot) * 0.5f), 4.f * m, IM_COL32(140, 150, 168, (int)(230.f * op)), 14);
        dl->AddCircle(ImVec2(pcx, (pivTop + pivBot) * 0.5f), 4.f * m, IM_COL32(25, 28, 34, (int)(230.f * op)), 14, 1.0f * m);

        float padTopY = L.clY + (38.f + 18.f * p) * m;
        float padH = (146.f - 18.f * p) * m;
        float padBotY = padTopY + padH;
        float topHW = (41.f - 2.5f * p) * m;
        float botHW = (33.f - 3.5f * p) * m;
        float cut = 9.f * m;

        float armTopHW = 6.5f * m;
        float armBotHW = 9.0f * m;
        float armJoinY = padTopY + 12.f * m;
        dl->AddQuadFilled(
            ImVec2(pcx - armTopHW, pivBot),
            ImVec2(pcx + armTopHW, pivBot),
            ImVec2(pcx + armBotHW, armJoinY),
            ImVec2(pcx - armBotHW, armJoinY),
            IM_COL32(72, 78, 90, (int)(245.f * op))
        );
        dl->AddLine(ImVec2(pcx - 2.f * m, pivBot), ImVec2(pcx - 2.5f * m, armJoinY), IM_COL32(195, 205, 222, (int)(155.f * op)), 2.2f * m);
        dl->AddQuad(
            ImVec2(pcx - armTopHW, pivBot),
            ImVec2(pcx + armTopHW, pivBot),
            ImVec2(pcx + armBotHW, armJoinY),
            ImVec2(pcx - armBotHW, armJoinY),
            IM_COL32(20, 22, 28, (int)(220.f * op)), 1.1f * m
        );

        float shOffY = (9.5f - 6.0f * p) * m;
        float shOffX = (3.5f - 2.0f * p) * m;
        drawChamferedPedalPoly(
            dl, pcx + shOffX, padTopY + shOffY, padBotY + shOffY,
            topHW + 1.5f * m, botHW + 1.5f * m, cut,
            IM_COL32(0, 0, 0, (int)((145.f - 35.f * p) * op)), 0, 0.f
        );

        ImU32 outerBrd = grindAlert
            ? IM_COL32(255, 65, 75, (int)(255.f * op))
            : (inBiteVis ? IM_COL32(65, 245, 145, (int)(250.f * op))
                         : (activePress ? accCol : IM_COL32(ar, ag, ab, (int)(175.f * op))));
        drawChamferedPedalPoly(
            dl, pcx, padTopY, padBotY, topHW, botHW, cut,
            IM_COL32(20, 22, 28, (int)(246.f * op)),
            outerBrd, (inBiteVis || grindAlert || activePress) ? 2.1f * m : 1.5f * m
        );

        float ins = 5.5f * m;
        float inTopY = padTopY + ins;
        float inBotY = padBotY - ins;
        float inTopHW = topHW - ins;
        float inBotHW = botHW - ins;
        ImU32 plateFill = activePress
            ? IM_COL32((ar * 28 + 44 * 72) / 100, (ag * 28 + 48 * 72) / 100, (ab * 28 + 56 * 72) / 100, (int)(242.f * op))
            : IM_COL32(48, 52, 62, (int)(240.f * op));
        drawChamferedPedalPoly(
            dl, pcx, inTopY, inBotY, inTopHW, inBotHW, cut * 0.72f,
            plateFill,
            IM_COL32(255, 255, 255, (int)((activePress ? 115.f : 70.f) * op)), 1.0f * m
        );

        dl->AddLine(
            ImVec2(pcx - inTopHW + cut * 0.72f, inTopY + 1.5f * m),
            ImVec2(pcx + inTopHW - cut * 0.72f, inTopY + 1.5f * m),
            IM_COL32(255, 255, 255, (int)(135.f * op)), 1.4f * m
        );

        if (font) {
            const char* pLbl = "СЦЕПЛ";
            float pfs = 10.8f * m;
            ImVec2 psz = font->CalcTextSizeA(pfs, FLT_MAX, 0.f, pLbl);
            dl->AddText(font, pfs, ImVec2(pcx - psz.x * 0.5f, inTopY + 5.f * m),
                grindAlert ? IM_COL32(255, 95, 100, (int)(255.f * op))
                           : (activePress ? accCol : IM_COL32(225, 230, 240, (int)(215.f * op))), pLbl);
        }

        float ribStartY = inTopY + 25.f * m;
        float ribEndY = inBotY - 22.f * m;
        float ribSpan = std::max(10.f, ribEndY - ribStartY);
        float ribH = std::max(3.5f * m, 6.2f * m * (1.0f - 0.14f * p));
        for (int ri = 0; ri < 5; ri++) {
            float rt = (float)ri / 4.0f;
            float ry = ribStartY + rt * ribSpan;
            float u = (ry - inTopY) / std::max(10.f, inBotY - inTopY);
            float rw = (inTopHW + (inBotHW - inTopHW) * clampf(u, 0.0f, 1.0f)) - 5.5f * m;
            dl->AddRectFilled(ImVec2(pcx - rw, ry - ribH * 0.5f), ImVec2(pcx + rw, ry + ribH * 0.5f), IM_COL32(14, 16, 20, (int)(235.f * op)), 2.5f * m);
            dl->AddLine(ImVec2(pcx - rw + 2.f * m, ry - ribH * 0.5f), ImVec2(pcx + rw - 2.f * m, ry - ribH * 0.5f),
                activePress ? IM_COL32(ar, ag, ab, (int)(135.f * op)) : IM_COL32(255, 255, 255, (int)(55.f * op)), 0.9f * m);
        }

        float rvr = 2.1f * m;
        ImU32 rvCol = IM_COL32(185, 195, 210, (int)(185.f * op));
        dl->AddCircleFilled(ImVec2(pcx - inTopHW + 6.f * m, inTopY + 7.f * m), rvr, rvCol, 10);
        dl->AddCircleFilled(ImVec2(pcx + inTopHW - 6.f * m, inTopY + 7.f * m), rvr, rvCol, 10);
        dl->AddCircleFilled(ImVec2(pcx - inBotHW + 6.f * m, inBotY - 7.f * m), rvr, rvCol, 10);
        dl->AddCircleFilled(ImVec2(pcx + inBotHW - 6.f * m, inBotY - 7.f * m), rvr, rvCol, 10);

        if (font && !opt_manual_edit_pos) {
            char pctBuf[16];
            snprintf(pctBuf, sizeof(pctBuf), "%d%%", (int)(p * 100.0f + 0.5f));
            float fs = 12.f * m;
            ImVec2 sz = font->CalcTextSizeA(fs, FLT_MAX, 0.f, pctBuf);
            dl->AddText(font, fs, ImVec2(pcx - sz.x * 0.5f, inBotY - sz.y - 3.f * m),
                inBiteVis ? IM_COL32(90, 255, 165, (int)(255.f * op))
                          : (activePress ? txtCol : IM_COL32(190, 200, 215, (int)(165.f * op))), pctBuf);
        }
    }

    {
        float r = 15.f * m;
        if (!menuVisible) {
            podval_ui::drawSurface(dl, L.gbX, L.gbY, L.gbW, L.gbH, r, op, L.sc,  true,  true);
        } else {
            dl->AddRectFilled(ImVec2(L.gbX, L.gbY), ImVec2(L.gbX + L.gbW, L.gbY + L.gbH), IM_COL32(13, 13, 16, (int)(225.f * op)), r);
            dl->AddRect(ImVec2(L.gbX, L.gbY), ImVec2(L.gbX + L.gbW, L.gbY + L.gbH), IM_COL32(255, 255, 255, (int)(40.f * op)), r, 0, 1.0f);
        }
        if (opt_manual_edit_pos || grindAlert) {
            ImU32 alertBrd = opt_manual_edit_pos ? editGreen : IM_COL32(245, 80, 86, (int)(245.f * op));
            dl->AddRect(ImVec2(L.gbX, L.gbY), ImVec2(L.gbX + L.gbW, L.gbY + L.gbH), alertBrd, r, 0, 1.8f * m);
        }

        dl->AddLine(
            ImVec2(L.gbX + 10.f * m, L.gbY + L.hdrH),
            ImVec2(L.gbX + L.gbW - 10.f * m, L.gbY + L.hdrH),
            IM_COL32(255, 255, 255, (int)(16.f * op)), 1.0f * m
        );

        const char* gStr = gearLabel(curGear);
        ImU32 gearCol = (curGear == -1)
            ? IM_COL32(230, 95, 90, (int)(255.f * op))
            : (curGear == 0 ? IM_COL32(226, 232, 240, (int)(240.f * op)) : accCol);

        if (font) {
            float gfs = 18.f * m;
            ImVec2 gsz = font->CalcTextSizeA(gfs, FLT_MAX, 0.f, gStr);
            float gx = L.gbX + 14.f * m;
            float gy = L.gbY + (L.hdrH - gsz.y) * 0.5f;
            dl->AddText(font, gfs, ImVec2(gx, gy), gearCol, gStr);

            char infoBuf[40];
            ImU32 infoCol = IM_COL32(142, 150, 166, (int)(220.f * op));
            if (grindAlert) {
                snprintf(infoBuf, sizeof(infoBuf), "ВЫЖМИ СЦЕПЛЕНИЕ");
                infoCol = IM_COL32(238, 78, 82, (int)(255.f * op));
            } else if (opt_manual_edit_pos) {
                snprintf(infoBuf, sizeof(infoBuf), "ПЕРЕМЕЩЕНИЕ");
                infoCol = editGreen;
            } else {
                snprintf(infoBuf, sizeof(infoBuf), "%d RPM", (int)liveRpmVis);
            }
            float rfs = 13.f * m;
            ImVec2 rsz = font->CalcTextSizeA(rfs, FLT_MAX, 0.f, infoBuf);
            float ix = gx + gsz.x + 12.f * m;
            float iy = L.gbY + (L.hdrH - rsz.y) * 0.5f;
            dl->AddCircleFilled(ImVec2(ix - 6.f * m, L.gbY + L.hdrH * 0.5f), 1.6f * m, IM_COL32(255, 255, 255, (int)(45.f * op)), 8);
            dl->AddText(font, rfs, ImVec2(ix, iy), infoCol, infoBuf);
        }

        dl->AddRectFilled(
            ImVec2(L.editX, L.editY),
            ImVec2(L.editX + L.editW, L.editY + L.editH),
            opt_manual_edit_pos ? editGreen : IM_COL32(28, 31, 39, (int)(230.f * op)),
            6.f * m
        );
        dl->AddRect(
            ImVec2(L.editX, L.editY),
            ImVec2(L.editX + L.editW, L.editY + L.editH),
            opt_manual_edit_pos ? IM_COL32(255, 255, 255, (int)(180.f * op)) : IM_COL32(255, 255, 255, (int)(30.f * op)),
            6.f * m, 0, 1.0f * m
        );
        if (font) {
            const char* eLbl = opt_manual_edit_pos ? "ОК" : "ДВИГ";
            float efs = 11.f * m;
            ImVec2 esz = font->CalcTextSizeA(efs, FLT_MAX, 0.f, eLbl);
            dl->AddText(
                font, efs,
                ImVec2(L.editX + (L.editW - esz.x) * 0.5f, L.editY + (L.editH - esz.y) * 0.5f),
                opt_manual_edit_pos ? IM_COL32(12, 16, 14, (int)(255.f * op)) : IM_COL32(170, 178, 192, (int)(230.f * op)),
                eLbl
            );
        }

        int pressedVis = g_pressed_gear_vis.load(std::memory_order_relaxed);

        auto drawGearKeycap = [&](float rx, float ry, float rw, float rh, int gearVal, const char* lbl, float fontSz, bool isActionKey = false) {
            bool isActive = (!isActionKey && curGear == gearVal);
            bool isPressed = (pressedVis == gearVal);
            float inset = isPressed ? (1.8f * m) : 0.0f;
            float x0 = rx + inset, y0 = ry + inset;
            float x1 = rx + rw - inset, y1 = ry + rh - inset;
            float kr = 9.f * m;

            ImU32 kFill = isActive
                ? ((gearVal == -1) ? IM_COL32(230, 82, 86, (int)(242.f * op)) : accCol)
                : (isPressed ? IM_COL32(255, 255, 255, (int)(34.f * op)) : IM_COL32(255, 255, 255, (int)(14.f * op)));
            ImU32 kBrd = isActive
                ? ((gearVal == -1) ? IM_COL32(255, 130, 134, (int)(255.f * op)) : accCol)
                : IM_COL32(255, 255, 255, (int)((isPressed ? 70.f : 30.f) * op));

            dl->AddRectFilled(ImVec2(x0, y0), ImVec2(x1, y1), kFill, kr);
            dl->AddRect(ImVec2(x0, y0), ImVec2(x1, y1), kBrd, kr, 0, 1.0f);

            if (font) {
                ImVec2 tsz = font->CalcTextSizeA(fontSz, FLT_MAX, 0.f, lbl);
                ImU32 tCol;
                if (isActive) {
                    tCol = (gearVal == -1) ? IM_COL32(255, 255, 255, (int)(255.f * op)) : podval_ui::scaleAlpha(pvKnob, op);
                } else if (!isActionKey && gearVal == -1) {
                    tCol = IM_COL32(235, 105, 105, (int)(230.f * op));
                } else if (!isActionKey && gearVal == 0) {
                    tCol = IM_COL32(172, 172, 178, (int)(220.f * op));
                } else {
                    tCol = IM_COL32(238, 238, 242, (int)(240.f * op));
                }
                podval_ui::drawTextEx(dl, font, fontSz, ImVec2((x0 + x1 - tsz.x) * 0.5f, (y0 + y1 - tsz.y) * 0.5f), tCol, lbl, isActive);
            }
        };

        if (opt_manual_ui_style == 0) {
            HGateGrid G = computeHGateGrid(L);

            ImU32 stemIdle = IM_COL32(255, 255, 255, (int)(18.f * op));
            ImU32 stemAct = (curGear == -1) ? IM_COL32(230, 95, 90, (int)(120.f * op)) : IM_COL32(ar, ag, ab, (int)(120.f * op));
            float neuCy = G.neuY + G.neuH * 0.5f;
            float topAttachY = G.topY + G.rowH * 0.5f;
            float botAttachY = G.botY + G.rowH * 0.5f;
            for (int c = 0; c < 3; c++) {
                float cx = G.colX[c] + G.cellW * 0.5f;
                dl->AddLine(ImVec2(cx, topAttachY), ImVec2(cx, botAttachY), stemIdle, 3.0f * m);
                bool activeTop = (c == 0 && curGear == 1) || (c == 1 && curGear == 3) || (c == 2 && curGear == 5);
                bool activeBot = (c == 0 && curGear == 2) || (c == 1 && curGear == 4) || (c == 2 && curGear == -1);
                if (activeTop) {
                    dl->AddLine(ImVec2(cx, topAttachY), ImVec2(cx, neuCy), stemAct, 3.0f * m);
                } else if (activeBot) {
                    dl->AddLine(ImVec2(cx, neuCy), ImVec2(cx, botAttachY), stemAct, 3.0f * m);
                }
            }

            drawGearKeycap(G.neuX,    G.neuY, G.neuW,  G.neuH, 0,  "N", 17.f * m);
            drawGearKeycap(G.colX[0], G.topY, G.cellW, G.rowH, 1,  "1", 24.f * m);
            drawGearKeycap(G.colX[1], G.topY, G.cellW, G.rowH, 3,  "3", 24.f * m);
            drawGearKeycap(G.colX[2], G.topY, G.cellW, G.rowH, 5,  "5", 24.f * m);
            drawGearKeycap(G.colX[0], G.botY, G.cellW, G.rowH, 2,  "2", 24.f * m);
            drawGearKeycap(G.colX[1], G.botY, G.cellW, G.rowH, 4,  "4", 24.f * m);
            drawGearKeycap(G.colX[2], G.botY, G.cellW, G.rowH, -1, "R", 24.f * m);
        } else {

            float gap = 10.f * m;
            float bw = (L.gateW - gap) * 0.5f;
            float topH = (L.gateH - gap) * 0.62f;
            float botH = (L.gateH - gap) * 0.38f;
            float botY = L.gateY + topH + gap;
            drawGearKeycap(L.gateX,            L.gateY, bw, topH, -10, "-", 28.f * m, true);
            drawGearKeycap(L.gateX + bw + gap, L.gateY, bw, topH, +10, "+", 28.f * m, true);
            drawGearKeycap(L.gateX,            botY,    bw, botH, 0,   "N", 20.f * m, false);
            drawGearKeycap(L.gateX + bw + gap, botY,    bw, botH, -1,  "R", 20.f * m, false);
        }

        if (opt_manual_edit_pos && font) {
            const char* gh = (s_gl_drag_mode == 1) ? "ПЕРЕМЕЩЕНИЕ..." : "ТАЩИ КПП";
            float gfs = 12.f * m;
            ImVec2 gsz = font->CalcTextSizeA(gfs, FLT_MAX, 0.f, gh);
            float gx = L.gbX + (L.gbW - gsz.x) * 0.5f;
            float gy = L.gbY + L.gbH - gsz.y - 5.f * m;
            dl->AddRectFilled(ImVec2(gx - 8.f * m, gy - 2.f * m), ImVec2(gx + gsz.x + 8.f * m, gy + gsz.y + 2.f * m), IM_COL32(12, 15, 20, 225), 5.f * m);
            dl->AddText(font, gfs, ImVec2(gx, gy), editGreen, gh);
        }
    }

    if (opt_manual_edit_pos && !menuVisible) {
        float sr = 13.f * L.sc;
        podval_ui::drawSurface(dl, barX, barY, barW, barH, sr, 1.0f, L.sc,  true,  true);

        if (font) {
            const char* bTitle = "ПЕРЕТАЩИ КПП И ПЕДАЛЬ";
            float bfs = 14.5f * L.sc;
            ImVec2 bsz = font->CalcTextSizeA(bfs, FLT_MAX, 0.f, bTitle);
            podval_ui::drawTextEx(dl, font, bfs, ImVec2(barX + 14.f * L.sc, barY + (barH - bsz.y) * 0.5f), podval_ui::kWhite, bTitle, true);
        }

        podval_ui::drawButton(dl, font, rstX, rstY, rstW, rstH, 8.f * L.sc, "СБРОС",  13.f * L.sc, false, false, 1.0f, pvAcc, pvKnob);
        podval_ui::drawButton(dl, font, okX,  okY,  okW,  okH,  8.f * L.sc, "ГОТОВО", 13.5f * L.sc, true,  false, 1.0f, pvAcc, pvKnob);
    }
}

}
