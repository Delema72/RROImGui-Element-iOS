
namespace gp_drift_engine {

    using Wheel_VoidFn_t = void(*)(void* wheel);
    static Wheel_VoidFn_t fn_Wheel_CalcWheelMovement = nullptr;
    static Wheel_VoidFn_t fn_Wheel_EmitSkidSmoke     = nullptr;

    static bool      s_isGrandPrixCached   = false;
    static long long s_lastSceneProbeMs    = 0;

    static int       s_phase               = gp_drift::PHASE_OFF;
    static int       s_lapNum              = 1;
    static float     s_sDist               = 0.0f;
    static float     s_prevS               = 0.0f;
    static float     s_launchElapsed       = 0.0f;
    static float     s_driveElapsed        = 0.0f;
    static float     s_driveSpeed          = 0.0f;
    static float     s_smoothDt            = 0.016f;

    static float     s_slipCurDeg          = 0.0f;
    static float     s_slipVelDeg          = 0.0f;
    static float     s_slipTargetDeg       = 0.0f;
    static float     s_curSteer            = 0.0f;

    static float     s_carRideHeight       = 0.48f;
    static bool      s_rideHeightMeasured  = false;
    static bool      s_physicsTakenOver    = false;
    static float     s_smoothCarYaw        = -90.0f;
    static float     s_smoothGroundY       = 164.83f;
    static Vector3   s_smoothUp            = { 0.f, 1.f, 0.f };
    static float     s_wheelFrontZ         = 1.35f;
    static float     s_wheelRearZ          = -1.35f;
    static float     s_halfTrack           = 0.82f;
    static float     s_hitRearL_Y          = 164.83f;
    static float     s_hitRearR_Y          = 164.83f;
    static Vector3   s_curCarPos           = { 0.f, 0.f, 0.f };
    static Vector3   s_curCarFwd           = { -1.f, 0.f, 0.f };
    static Vector3   s_curCarRight         = { 0.f, 0.f, 1.f };
    static Vector3   s_lastWorldVel        = { 0.f, 0.f, 0.f };

    static uint8_t   s_curFlags            = 0;
    static int       s_curShotIdx          = 0;
    static float     s_curRoadY            = 164.83f;
    static float     s_trackFwdX           = -1.0f;
    static float     s_trackFwdZ           = 0.0f;
    static float     s_trackRightX         = 0.0f;
    static float     s_trackRightZ         = 1.0f;
    static bool      s_needStartTeleport   = false;

    static uint32_t  s_hiddenUiGoGc        = 0;
    static bool      s_uiCurrentlyHidden   = false;
    static uint32_t  s_patchedCtrlGc       = 0;
    static bool      s_origSteerAssist     = false;
    static bool      s_origTCS             = false;
    static bool      s_origABS             = false;
    static bool      s_origESP             = false;
    static bool      s_wheelsDisabled      = false;

    static float     s_smokeAccum          = 0.0f;

    static bool      s_camCaptured         = false;
    static float     s_savedOrigFov        = 60.0f;
    static bool      s_camPosInit          = false;
    static int       s_lastCamCutKey       = -1;
    static Vector3   s_camPos              = { 0.f, 0.f, 0.f };
    static Vector3   s_camLook             = { 0.f, 0.f, 0.f };
    static float     s_camFov              = 54.0f;
    static float     s_camRollDeg          = 0.0f;
    static float     s_camShotTime         = 0.0f;
    static auto      s_lastFrameTick       = std::chrono::steady_clock::now();

    static long long nowMs() {
        return std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
    }

    static void ensurePhysicsAndCamApis() {
        initAuraGcHelpers();
        initSpiderPhysicsApi();
        if (!fn_Wheel_CalcWheelMovement) {
            fn_Wheel_CalcWheelMovement = (Wheel_VoidFn_t)(il2cpp_res::resolveMethod("", "Wheel", "CalcWheelMovement", 0));
        }
        if (!fn_Wheel_EmitSkidSmoke) {
            fn_Wheel_EmitSkidSmoke = (Wheel_VoidFn_t)(il2cpp_res::resolveMethod("", "Wheel", "EmitSkidSmoke", 0));
        }
        if (!Rigidbody__get_velocity) {
            Rigidbody__get_velocity = (Vector3(*)(void*))(il2cpp_res::resolveMethod("UnityEngine", "Rigidbody", "get_velocity", 0));
        }
        if (!Rigidbody__set_velocity) {
            Rigidbody__set_velocity = (void(*)(void*, Vector3))(il2cpp_res::resolveMethod("UnityEngine", "Rigidbody", "set_velocity", 1));
        }
        if (!Rigidbody__get_angularVelocity) {
            Rigidbody__get_angularVelocity = (Vector3(*)(void*))(il2cpp_res::resolveMethod("UnityEngine", "Rigidbody", "get_angularVelocity", 0));
        }
        if (!Rigidbody__set_angularVelocity) {
            Rigidbody__set_angularVelocity = (void(*)(void*, Vector3))(il2cpp_res::resolveMethod("UnityEngine", "Rigidbody", "set_angularVelocity", 1));
        }
        if (!Camera_get_fieldOfView && fn_il2cpp_resolve_icall) {
            Camera_get_fieldOfView = (float(*)(void*))fn_il2cpp_resolve_icall(OBFUSCATE("UnityEngine.Camera::get_fieldOfView()"));
            if (!Camera_get_fieldOfView) {
                Camera_get_fieldOfView = (float(*)(void*))fn_il2cpp_resolve_icall(OBFUSCATE("UnityEngine.Camera::get_fieldOfView"));
            }
        }
        if (!Camera_set_fieldOfView && fn_il2cpp_resolve_icall) {
            Camera_set_fieldOfView = (void(*)(void*, float))fn_il2cpp_resolve_icall(OBFUSCATE("UnityEngine.Camera::set_fieldOfView(System.Single)"));
            if (!Camera_set_fieldOfView) {
                Camera_set_fieldOfView = (void(*)(void*, float))fn_il2cpp_resolve_icall(OBFUSCATE("UnityEngine.Camera::set_fieldOfView"));
            }
        }
        if (!Camera_get_main && fn_il2cpp_resolve_icall) {
            Camera_get_main = (void*(*)())fn_il2cpp_resolve_icall(OBFUSCATE("UnityEngine.Camera::get_main()"));
        }
    }

    static void* getLocalCarRigidbody() {
        void* rb = nullptr;
        void* ctrl = readGcHandle(s_patchedCtrlGc);
        if (ctrl && isNativeValidUnityObject(ctrl)) {
            KittyMemory::memRead(&rb, reinterpret_cast<void*>((uintptr_t)ctrl + 0x78), sizeof(void*));
        }
        if ((!rb || !isNativeValidUnityObject(rb)) && rccinst && isNativeValidUnityObject(rccinst)) {
            KittyMemory::memRead(&rb, reinterpret_cast<void*>((uintptr_t)rccinst + 0x180), sizeof(void*));
        }
        return (rb && isNativeValidUnityObject(rb)) ? rb : nullptr;
    }

    static void setCarWheelsPhysicsDisabled(void* carController, bool disable) {
        if (!carController || !isNativeValidUnityObject(carController)) return;
        void* axles = nullptr;
        KittyMemory::memRead(&axles, reinterpret_cast<void*>((uintptr_t)carController + 0x90), sizeof(void*));
        if (!axles || !isNativeValidUnityObject(axles)) return;

        auto setW = [&](void* w) {
            if (!w || !isNativeValidUnityObject(w)) return;
            safeHeapWrite((uintptr_t)w + 0x3F8, &disable, sizeof(bool));
        };

        uintptr_t allWhArr = 0;
        KittyMemory::memRead(&allWhArr, reinterpret_cast<void*>((uintptr_t)axles + 0x28), sizeof(uintptr_t));
        if (isValidPtr(allWhArr)) {
            int len = 0;
            KittyMemory::memRead(&len, reinterpret_cast<void*>(allWhArr + 0x18), sizeof(int));
            if (len > 0 && len < 16) {
                for (int i = 0; i < len; ++i) {
                    void* w = nullptr;
                    KittyMemory::memRead(&w, reinterpret_cast<void*>(allWhArr + 0x20 + i * sizeof(void*)), sizeof(void*));
                    setW(w);
                }
            }
        }
        void* fa = nullptr; void* ra = nullptr;
        KittyMemory::memRead(&fa, reinterpret_cast<void*>((uintptr_t)axles + 0x30), sizeof(void*));
        KittyMemory::memRead(&ra, reinterpret_cast<void*>((uintptr_t)axles + 0x38), sizeof(void*));
        if (fa && isValidPtr((uintptr_t)fa)) {
            void* wl = nullptr; void* wr = nullptr;
            KittyMemory::memRead(&wl, reinterpret_cast<void*>((uintptr_t)fa + 0x10), sizeof(void*));
            KittyMemory::memRead(&wr, reinterpret_cast<void*>((uintptr_t)fa + 0x18), sizeof(void*));
            setW(wl); setW(wr);
        }
        if (ra && isValidPtr((uintptr_t)ra)) {
            void* wl = nullptr; void* wr = nullptr;
            KittyMemory::memRead(&wl, reinterpret_cast<void*>((uintptr_t)ra + 0x10), sizeof(void*));
            KittyMemory::memRead(&wr, reinterpret_cast<void*>((uintptr_t)ra + 0x18), sizeof(void*));
            setW(wl); setW(wr);
        }
        s_wheelsDisabled = disable;
    }

    static void updateNativeWheelsAndWhiteSmoke(void* carController, float dt) {
        if (!carController || !isNativeValidUnityObject(carController)) return;
        void* axles = nullptr;
        KittyMemory::memRead(&axles, reinterpret_cast<void*>((uintptr_t)carController + 0x90), sizeof(void*));
        if (!axles || !isNativeValidUnityObject(axles)) return;

        bool isLaunchSmoke = (s_phase == gp_drift::PHASE_LAUNCH && s_launchElapsed >= 0.42f);
        bool isHb          = (s_curFlags & gp_drift_data::kFlagHandbrake) != 0;
        float absSlip      = fabsf(s_slipCurDeg);
        bool wantSmoke     = isLaunchSmoke || (s_phase == gp_drift::PHASE_DRIVING && (absSlip > 15.0f || isHb));

        float intensity = isLaunchSmoke
            ? 0.70f
            : gp_drift::clampf((absSlip - 14.0f) / 44.0f, 0.25f, 1.0f);
        if (isHb && intensity < 0.90f) intensity = 0.90f;

        bool emitSmokeNow = false;
        if (wantSmoke) {
            s_smokeAccum += dt;

            float interval = isLaunchSmoke ? 0.048f : (0.046f - 0.016f * intensity);
            if (s_smokeAccum >= interval) {
                s_smokeAccum = 0.0f;
                emitSmokeNow = true;
            }
        } else {
            s_smokeAccum = 0.0f;
        }

        float frontLinear = (s_phase == gp_drift::PHASE_LAUNCH) ? 0.0f : s_driveSpeed;
        float rearLinear  = (s_phase == gp_drift::PHASE_LAUNCH)
            ? (s_launchElapsed >= 0.42f ? 30.0f : 0.0f)
            : (s_driveSpeed * (1.0f + 0.65f * gp_drift::clampf(absSlip / 50.0f, 0.0f, 1.0f)));

        auto animateWheel = [&](void* w, float linearMps, float steerVal, bool isRear, float wheelGroundY) {
            if (!w || !isNativeValidUnityObject(w)) return;
            uintptr_t wp = (uintptr_t)w;

            float rad = 0.33f;
            KittyMemory::memRead(&rad, reinterpret_cast<void*>(wp + 0x158), sizeof(float));
            if (rad < 0.16f || rad > 0.95f) rad = 0.33f;

            float angV = linearMps / rad;
            safeHeapWrite(wp + 0x238, &angV,     sizeof(float));
            safeHeapWrite(wp + 0x228, &steerVal, sizeof(float));

            if (!isRear && fabsf(steerVal) > 0.01f) {
                float maxSteer = 38.0f, idleClamp = 38.0f;
                KittyMemory::memRead(&maxSteer,  reinterpret_cast<void*>(wp + 0x1C4), sizeof(float));
                KittyMemory::memRead(&idleClamp, reinterpret_cast<void*>(wp + 0x1C8), sizeof(float));
                if (maxSteer >= 20.0f && maxSteer <= 65.0f && idleClamp < maxSteer) {
                    safeHeapWrite(wp + 0x1C8, &maxSteer, sizeof(float));
                }
            }

            if (fn_Wheel_CalcWheelMovement) {
                fn_Wheel_CalcWheelMovement(w);
            }

            if (isRear && emitSmokeNow && fn_Wheel_EmitSkidSmoke) {
                void* myTf = nullptr;
                void* skidSmokePs = nullptr;
                KittyMemory::memRead(&myTf,        reinterpret_cast<void*>(wp + 0x208), sizeof(void*));
                KittyMemory::memRead(&skidSmokePs, reinterpret_cast<void*>(wp + 0x3D8), sizeof(void*));
                if (myTf && isNativeValidUnityObject(myTf) && skidSmokePs && isNativeValidUnityObject(skidSmokePs)) {

                    Vector3 wPos = get_position_tf ? get_position_tf(myTf) : s_curCarPos;
                    Vector3 contactPt = { wPos.x, wheelGroundY + 0.06f, wPos.z };
                    Vector3 smokeVel  = { s_lastWorldVel.x * 0.25f, 0.35f, s_lastWorldVel.z * 0.25f };

                    float thresh = 2.0f;
                    KittyMemory::memRead(&thresh, reinterpret_cast<void*>(wp + 0x248), sizeof(float));
                    if (thresh < 0.0f || thresh > 50.0f) thresh = 2.0f;
                    float slipSmoke = thresh + 10.0f * intensity;

                    int origSmokeAmt = 2;
                    KittyMemory::memRead(&origSmokeAmt, reinterpret_cast<void*>(wp + 0x11C), sizeof(int));
                    int useSmokeAmt = 2;
                    bool bTrue = true;

                    safeHeapWrite(wp + 0x124, &contactPt,   sizeof(Vector3));
                    safeHeapWrite(wp + 0x288, &smokeVel,    sizeof(Vector3));
                    safeHeapWrite(wp + 0x244, &slipSmoke,   sizeof(float));
                    safeHeapWrite(wp + 0x3E0, &bTrue,       sizeof(bool));
                    safeHeapWrite(wp + 0x11C, &useSmokeAmt, sizeof(int));

                    fn_Wheel_EmitSkidSmoke(w);

                    safeHeapWrite(wp + 0x11C, &origSmokeAmt, sizeof(int));
                }
            }
        };

        void* fa = nullptr; void* ra = nullptr;
        KittyMemory::memRead(&fa, reinterpret_cast<void*>((uintptr_t)axles + 0x30), sizeof(void*));
        KittyMemory::memRead(&ra, reinterpret_cast<void*>((uintptr_t)axles + 0x38), sizeof(void*));
        if (fa && isValidPtr((uintptr_t)fa)) {
            void* fl = nullptr; void* fr = nullptr;
            KittyMemory::memRead(&fl, reinterpret_cast<void*>((uintptr_t)fa + 0x10), sizeof(void*));
            KittyMemory::memRead(&fr, reinterpret_cast<void*>((uintptr_t)fa + 0x18), sizeof(void*));
            animateWheel(fl, frontLinear, s_curSteer, false, s_curRoadY);
            animateWheel(fr, frontLinear, s_curSteer, false, s_curRoadY);
        }
        if (ra && isValidPtr((uintptr_t)ra)) {
            void* rl = nullptr; void* rr = nullptr;
            KittyMemory::memRead(&rl, reinterpret_cast<void*>((uintptr_t)ra + 0x10), sizeof(void*));
            KittyMemory::memRead(&rr, reinterpret_cast<void*>((uintptr_t)ra + 0x18), sizeof(void*));
            animateWheel(rl, rearLinear, 0.0f, true, s_hitRearL_Y);
            animateWheel(rr, rearLinear, 0.0f, true, s_hitRearR_Y);
        }

        uintptr_t otherAxArr = 0;
        KittyMemory::memRead(&otherAxArr, reinterpret_cast<void*>((uintptr_t)axles + 0x40), sizeof(uintptr_t));
        if (isValidPtr(otherAxArr)) {
            int len = 0;
            KittyMemory::memRead(&len, reinterpret_cast<void*>(otherAxArr + 0x18), sizeof(int));
            if (len > 0 && len < 8) {
                for (int i = 0; i < len; ++i) {
                    void* oa = nullptr;
                    KittyMemory::memRead(&oa, reinterpret_cast<void*>(otherAxArr + 0x20 + i * sizeof(void*)), sizeof(void*));
                    if (!oa || !isValidPtr((uintptr_t)oa)) continue;
                    void* ol = nullptr; void* orw = nullptr;
                    KittyMemory::memRead(&ol,  reinterpret_cast<void*>((uintptr_t)oa + 0x10), sizeof(void*));
                    KittyMemory::memRead(&orw, reinterpret_cast<void*>((uintptr_t)oa + 0x18), sizeof(void*));
                    animateWheel(ol,  rearLinear, 0.0f, true, s_hitRearL_Y);
                    animateWheel(orw, rearLinear, 0.0f, true, s_hitRearR_Y);
                }
            }
        }
    }

    struct RoadSurfaceSample {
        float   groundY;
        Vector3 normal;
        float   rearLeftY;
        float   rearRightY;
        bool    valid;
    };

    static void measureCarWheelGeometry(void* carController, const Vector3& carPos, float fwdX, float fwdZ, float rightX, float rightZ) {
        s_wheelFrontZ = 1.35f;
        s_wheelRearZ  = -1.35f;
        s_halfTrack   = 0.82f;
        if (!carController || !isNativeValidUnityObject(carController) || !get_position_tf) return;

        void* axles = nullptr;
        KittyMemory::memRead(&axles, reinterpret_cast<void*>((uintptr_t)carController + 0x90), sizeof(void*));
        if (!axles || !isNativeValidUnityObject(axles)) return;

        void* fa = nullptr; void* ra = nullptr;
        KittyMemory::memRead(&fa, reinterpret_cast<void*>((uintptr_t)axles + 0x30), sizeof(void*));
        KittyMemory::memRead(&ra, reinterpret_cast<void*>((uintptr_t)axles + 0x38), sizeof(void*));

        auto readWheelPos = [&](void* w, Vector3& outP) -> bool {
            if (!w || !isNativeValidUnityObject(w)) return false;
            void* myTf = nullptr;
            KittyMemory::memRead(&myTf, reinterpret_cast<void*>((uintptr_t)w + 0x208), sizeof(void*));
            if (!myTf || !isNativeValidUnityObject(myTf)) return false;
            outP = get_position_tf(myTf);
            return true;
        };

        float sumFZ = 0.0f, sumRZ = 0.0f, sumT = 0.0f;
        int cntF = 0, cntR = 0, cntT = 0;

        auto projWheel = [&](const Vector3& wp, bool isFront) {
            float dx = wp.x - carPos.x;
            float dz = wp.z - carPos.z;
            float lz = dx * fwdX   + dz * fwdZ;
            float lx = fabsf(dx * rightX + dz * rightZ);
            if (isFront) { sumFZ += lz; cntF++; }
            else         { sumRZ += lz; cntR++; }
            if (lx > 0.35f && lx < 1.80f) { sumT += lx; cntT++; }
        };

        if (fa && isValidPtr((uintptr_t)fa)) {
            void* fl = nullptr; void* fr = nullptr;
            KittyMemory::memRead(&fl, reinterpret_cast<void*>((uintptr_t)fa + 0x10), sizeof(void*));
            KittyMemory::memRead(&fr, reinterpret_cast<void*>((uintptr_t)fa + 0x18), sizeof(void*));
            Vector3 p{};
            if (readWheelPos(fl, p)) projWheel(p, true);
            if (readWheelPos(fr, p)) projWheel(p, true);
        }
        if (ra && isValidPtr((uintptr_t)ra)) {
            void* rl = nullptr; void* rr = nullptr;
            KittyMemory::memRead(&rl, reinterpret_cast<void*>((uintptr_t)ra + 0x10), sizeof(void*));
            KittyMemory::memRead(&rr, reinterpret_cast<void*>((uintptr_t)ra + 0x18), sizeof(void*));
            Vector3 p{};
            if (readWheelPos(rl, p)) projWheel(p, false);
            if (readWheelPos(rr, p)) projWheel(p, false);
        }

        if (cntF > 0) s_wheelFrontZ = gp_drift::clampf(sumFZ / (float)cntF,  0.65f,  2.60f);
        if (cntR > 0) s_wheelRearZ  = gp_drift::clampf(sumRZ / (float)cntR, -2.60f, -0.65f);
        if (cntT > 0) s_halfTrack   = gp_drift::clampf(sumT  / (float)cntT,  0.50f,  1.35f);
    }

    static RoadSurfaceSample sampleRoadSurface(
        float cx, float cz, float fallbackY,
        float fwdX, float fwdZ, float rightX, float rightZ,
        bool inTunnel)
    {
        RoadSurfaceSample out{};
        out.groundY    = fallbackY;
        out.normal     = { 0.0f, 1.0f, 0.0f };
        out.rearLeftY  = fallbackY;
        out.rearRightY = fallbackY;
        out.valid      = false;

        if (!Spider_Physics_Raycast) return out;

        float rayStartY = fallbackY + (inTunnel ? 1.55f : 2.65f);
        float maxDist   = inTunnel ? 4.20f : 6.00f;
        Vector3 downDir = { 0.0f, -1.0f, 0.0f };

        auto castOne = [&](float x, float z, Vector3& outPt, Vector3& outN) -> bool {
            SpiderRaycastHit h{};
            Vector3 orig = { x, rayStartY, z };
            if (Spider_Physics_Raycast(orig, downDir, &h, maxDist, kSpiderEnvMask, 1  , nullptr)) {
                Vector3 hn = spiderNorm(h.m_Normal, { 0.0f, 1.0f, 0.0f });

                if (hn.y > 0.62f && fabsf(h.m_Point.y - fallbackY) < 3.0f) {
                    outPt = h.m_Point;
                    outN  = hn;
                    return true;
                }
            }
            outPt = { x, fallbackY, z };
            outN  = { 0.0f, 1.0f, 0.0f };
            return false;
        };

        float zF = s_wheelFrontZ;
        float zR = s_wheelRearZ;
        float ht = s_halfTrack;

        Vector3 pFL, nFL, pFR, nFR, pRL, nRL, pRR, nRR, pC, nC;
        bool hFL = castOne(cx + fwdX * zF - rightX * ht, cz + fwdZ * zF - rightZ * ht, pFL, nFL);
        bool hFR = castOne(cx + fwdX * zF + rightX * ht, cz + fwdZ * zF + rightZ * ht, pFR, nFR);
        bool hRL = castOne(cx + fwdX * zR - rightX * ht, cz + fwdZ * zR - rightZ * ht, pRL, nRL);
        bool hRR = castOne(cx + fwdX * zR + rightX * ht, cz + fwdZ * zR + rightZ * ht, pRR, nRR);
        bool hC  = castOne(cx, cz, pC, nC);

        int wheelHits = (int)hFL + (int)hFR + (int)hRL + (int)hRR;
        if (wheelHits == 0 && !hC) return out;

        Vector3 avgN = { 0.0f, 0.0f, 0.0f };
        int nCnt = 0;
        auto accN = [&](bool ok, const Vector3& n) {
            if (ok) { avgN.x += n.x; avgN.y += n.y; avgN.z += n.z; nCnt++; }
        };
        accN(hFL, nFL); accN(hFR, nFR); accN(hRL, nRL); accN(hRR, nRR); accN(hC, nC);
        avgN = (nCnt > 0) ? spiderNorm(avgN, { 0.0f, 1.0f, 0.0f }) : Vector3{ 0.0f, 1.0f, 0.0f };

        auto fillMissing = [&](bool ok, Vector3& p) {
            if (!ok && avgN.y > 0.5f) {
                float refY = hC ? pC.y : fallbackY;
                float dx = p.x - cx;
                float dz = p.z - cz;
                p.y = refY - (avgN.x * dx + avgN.z * dz) / avgN.y;
            }
        };
        fillMissing(hFL, pFL);
        fillMissing(hFR, pFR);
        fillMissing(hRL, pRL);
        fillMissing(hRR, pRR);

        Vector3 pFrontMid = { 0.5f * (pFL.x + pFR.x), 0.5f * (pFL.y + pFR.y), 0.5f * (pFL.z + pFR.z) };
        Vector3 pRearMid  = { 0.5f * (pRL.x + pRR.x), 0.5f * (pRL.y + pRR.y), 0.5f * (pRL.z + pRR.z) };
        Vector3 pRightMid = { 0.5f * (pFR.x + pRR.x), 0.5f * (pFR.y + pRR.y), 0.5f * (pFR.z + pRR.z) };
        Vector3 pLeftMid  = { 0.5f * (pFL.x + pRL.x), 0.5f * (pFL.y + pRL.y), 0.5f * (pFL.z + pRL.z) };

        Vector3 vFwd   = { pFrontMid.x - pRearMid.x, pFrontMid.y - pRearMid.y, pFrontMid.z - pRearMid.z };
        Vector3 vRight = { pRightMid.x - pLeftMid.x, pRightMid.y - pLeftMid.y, pRightMid.z - pLeftMid.z };
        Vector3 planeN = spiderCross(vFwd, vRight);
        if (planeN.y < 0.0f) { planeN.x = -planeN.x; planeN.y = -planeN.y; planeN.z = -planeN.z; }
        planeN = spiderNorm(planeN, avgN);

        Vector3 finalN = (wheelHits >= 3)
            ? spiderNorm({
                  planeN.x * 0.72f + avgN.x * 0.28f,
                  planeN.y * 0.72f + avgN.y * 0.28f,
                  planeN.z * 0.72f + avgN.z * 0.28f
              }, { 0.0f, 1.0f, 0.0f })
            : avgN;

        if (finalN.y < 0.85f) {
            finalN = spiderNorm({ finalN.x * 0.5f, 0.88f, finalN.z * 0.5f }, { 0.0f, 1.0f, 0.0f });
        }

        float wb = zF - zR;
        float frac = (wb > 0.2f) ? gp_drift::clampf((-zR) / wb, 0.25f, 0.75f) : 0.5f;
        float planeOriginY = pRearMid.y + (pFrontMid.y - pRearMid.y) * frac;

        float groundY = planeOriginY;
        if (hC && pC.y > groundY + 0.02f) {
            groundY = pC.y - 0.02f;
        }

        out.groundY    = groundY;
        out.normal     = finalN;
        out.rearLeftY  = pRL.y;
        out.rearRightY = pRR.y;
        out.valid      = true;
        return out;
    }

    static void applyCarPoseOnRoadPlane(
        void* carTf, float cx, float cz, float groundY,
        const Vector3& roadUp, float yawDeg)
    {
        float yawRad = yawDeg * gp_drift::kDeg2Rad;
        Vector3 horizFwd = { sinf(yawRad), 0.0f, cosf(yawRad) };

        float d = spiderDot(horizFwd, roadUp);
        Vector3 alignedFwd = spiderNorm({
            horizFwd.x - roadUp.x * d,
            horizFwd.y - roadUp.y * d,
            horizFwd.z - roadUp.z * d
        }, horizFwd);

        Vector3 alignedRight = spiderNorm(
            spiderCross(roadUp, alignedFwd),
            { horizFwd.z, 0.0f, -horizFwd.x }
        );

        s_curCarPos = {
            cx      + roadUp.x * s_carRideHeight,
            groundY + roadUp.y * s_carRideHeight,
            cz      + roadUp.z * s_carRideHeight
        };
        s_curCarFwd   = alignedFwd;
        s_curCarRight = alignedRight;

        set_position_tf(carTf, s_curCarPos);
        if (Transform__LookAt_up) {
            Vector3 lookTarget = {
                s_curCarPos.x + alignedFwd.x * 12.0f,
                s_curCarPos.y + alignedFwd.y * 12.0f,
                s_curCarPos.z + alignedFwd.z * 12.0f
            };
            Transform__LookAt_up(carTf, lookTarget, roadUp);
        } else if (set_eulerAngles_tf) {
            set_eulerAngles_tf(carTf, { 0.0f, yawDeg, 0.0f });
        }
    }

    static bool probeIsGrandPrixScene() {
        if (SceneManager__GetActiveScene && Scene__get_buildIndex) {
            int handle = SceneManager__GetActiveScene(nullptr);
            int idx = Scene__get_buildIndex(&handle, nullptr);
            if (idx == 9) return true;
            if (idx >= 0 && idx != 9) return false;
        }
        if (GameObject__Find && il2cpp_string_new) {
            void* gpTrack = GameObject__Find((void*)il2cpp_string_new("GP/GP_LAND (1)/GP_track01"));
            if (gpTrack && isNativeValidUnityObject(gpTrack)) return true;
        }
        return false;
    }

    static void setCinemaGameHudHidden(bool hide) {
        void* uiGo = readGcHandle(s_hiddenUiGoGc);
        if (hide) {
            if (!uiGo) {
                if (GameObject__Find && il2cpp_string_new) {
                    void* go = GameObject__Find((void*)il2cpp_string_new("LevelManager/UI Root/Controller"));
                    if (go && isNativeValidUnityObject(go)) {
                        freeGcHandle(&s_hiddenUiGoGc);
                        s_hiddenUiGoGc = makeGcHandle(go);
                        uiGo = go;
                    }
                }
            }
            if (uiGo && GameObject__SetActive) {
                if (!GameObject__get_activeInHierarchy || GameObject__get_activeInHierarchy(uiGo)) {
                    GameObject__SetActive(uiGo, false);
                }
                s_uiCurrentlyHidden = true;
            }
        } else {
            if (s_uiCurrentlyHidden && uiGo && GameObject__SetActive) {
                GameObject__SetActive(uiGo, true);
            }
            s_uiCurrentlyHidden = false;
        }
    }

    static void restorePatchedCarController() {
        void* ctrl = readGcHandle(s_patchedCtrlGc);
        if (ctrl) {
            uintptr_t c = (uintptr_t)ctrl;
            safeHeapWrite(c + 0xD0, &s_origSteerAssist, sizeof(bool));
            safeHeapWrite(c + 0xD8, &s_origTCS,         sizeof(bool));
            safeHeapWrite(c + 0xE8, &s_origABS,         sizeof(bool));
            safeHeapWrite(c + 0xF4, &s_origESP,         sizeof(bool));
            if (s_wheelsDisabled) {
                setCarWheelsPhysicsDisabled(ctrl, false);
            }
        }
        s_wheelsDisabled = false;
        freeGcHandle(&s_patchedCtrlGc);
    }

    static void releasePhysicsControl() {
        if (s_physicsTakenOver) {
            void* rb = getLocalCarRigidbody();
            if (rb) {
                if (Rigidbody__set_isKinematic)     Rigidbody__set_isKinematic(rb, false);
                if (Rigidbody__set_useGravity)      Rigidbody__set_useGravity(rb, true);
                if (Rigidbody__set_velocity)        Rigidbody__set_velocity(rb, s_lastWorldVel);
                if (Rigidbody__set_angularVelocity) Rigidbody__set_angularVelocity(rb, { 0.f, 0.f, 0.f });
            }
            s_physicsTakenOver = false;
        }
    }

    static void restoreCameraFov() {
        if (s_camCaptured) {
            if (Camera_get_main && Camera_set_fieldOfView) {
                void* cam = Camera_get_main();
                if (cam && isNativeValidUnityObject(cam)) {
                    float f = (s_savedOrigFov >= 30.0f && s_savedOrigFov <= 110.0f) ? s_savedOrigFov : 60.0f;
                    Camera_set_fieldOfView(cam, f);
                }
            }
            s_camCaptured = false;
        }
        s_camPosInit    = false;
        s_lastCamCutKey = -1;
    }

    static void stopAndRestore(bool resetSceneFlag) {
        releasePhysicsControl();
        restorePatchedCarController();
        s_phase              = gp_drift::PHASE_OFF;
        s_needStartTeleport  = false;
        s_rideHeightMeasured = false;
        s_curSteer           = 0.0f;
        gp_drift::g_active.store(false, std::memory_order_relaxed);
        gp_drift::g_phase.store(gp_drift::PHASE_OFF, std::memory_order_relaxed);
        gp_drift::g_startRequested.store(false, std::memory_order_relaxed);
        gp_drift::g_stopRequested.store(false, std::memory_order_relaxed);
        setCinemaGameHudHidden(false);
        restoreCameraFov();

        if (resetSceneFlag) {
            freeGcHandle(&s_hiddenUiGoGc);
            s_isGrandPrixCached = false;
            gp_drift::onRoomExit();
        }
    }

    static void startRun() {
        ensurePhysicsAndCamApis();

        if (opt_god_flight)    opt_god_flight    = false;
        if (opt_drone_enabled) opt_drone_enabled = false;

        s_phase              = gp_drift::PHASE_LAUNCH;
        s_lapNum             = 1;
        s_sDist              = 0.0f;
        s_prevS              = 0.0f;
        s_launchElapsed      = 0.0f;
        s_driveElapsed       = 0.0f;
        s_driveSpeed         = 0.0f;
        s_smoothDt           = 0.016f;
        s_slipCurDeg         = 0.0f;
        s_slipVelDeg         = 0.0f;
        s_slipTargetDeg      = 0.0f;
        s_curSteer           = 0.0f;
        s_carRideHeight      = 0.48f;
        s_rideHeightMeasured = false;
        s_physicsTakenOver   = false;
        s_wheelFrontZ        = 1.35f;
        s_wheelRearZ         = -1.35f;
        s_halfTrack          = 0.82f;
        s_curFlags           = 0;
        s_curShotIdx         = 0;
        s_smokeAccum         = 0.0f;
        s_lastWorldVel       = { 0.f, 0.f, 0.f };
        s_needStartTeleport  = true;
        s_camPosInit         = false;
        s_lastCamCutKey      = -1;
        s_camShotTime        = 0.0f;
        s_camRollDeg         = 0.0f;
        s_lastFrameTick      = std::chrono::steady_clock::now();

        auto sp0 = gp_drift::sampleTrack(0.0f);
        auto surf0 = sampleRoadSurface(sp0.x, sp0.z, sp0.y, sp0.tx, sp0.tz, sp0.rx, sp0.rz, false);
        s_curRoadY      = surf0.groundY;
        s_smoothGroundY = surf0.groundY;
        s_smoothUp      = surf0.normal;
        s_hitRearL_Y    = surf0.rearLeftY;
        s_hitRearR_Y    = surf0.rearRightY;
        s_trackFwdX     = sp0.tx;
        s_trackFwdZ     = sp0.tz;
        s_trackRightX   = sp0.rx;
        s_trackRightZ   = sp0.rz;
        s_smoothCarYaw  = atan2f(sp0.tx, sp0.tz) * gp_drift::kRad2Deg;
        s_curCarPos     = { sp0.x, surf0.groundY + s_carRideHeight, sp0.z };
        s_curCarFwd     = { sp0.tx, 0.0f, sp0.tz };
        s_curCarRight   = { sp0.rx, 0.0f, sp0.rz };

        gp_drift::g_active.store(true, std::memory_order_relaxed);
        gp_drift::g_phase.store(gp_drift::PHASE_LAUNCH, std::memory_order_relaxed);
        gp_drift::g_lapNum.store(1, std::memory_order_relaxed);
        gp_drift::g_progress01.store(0.0f, std::memory_order_relaxed);
        gp_drift::g_shotIdx.store(0, std::memory_order_relaxed);
        gp_drift::g_speedKmh.store(0.0f, std::memory_order_relaxed);
        gp_drift::g_slipDeg.store(0.0f, std::memory_order_relaxed);
        gp_drift::g_actionFlags.store(0, std::memory_order_relaxed);

        if (rccinst && isNativeValidUnityObject(rccinst) && get_transform && set_position_tf) {
            void* tf = get_transform(rccinst);
            if (tf && isNativeValidUnityObject(tf)) {
                set_position_tf(tf, { sp0.x, surf0.groundY + 0.62f, sp0.z });
                if (set_eulerAngles_tf) set_eulerAngles_tf(tf, { 0.0f, s_smoothCarYaw, 0.0f });
                s_needStartTeleport = false;
            }
            void* rb = getLocalCarRigidbody();
            if (rb) {
                if (Rigidbody__set_isKinematic)     Rigidbody__set_isKinematic(rb, false);
                if (Rigidbody__set_useGravity)      Rigidbody__set_useGravity(rb, true);
                if (Rigidbody__set_velocity)        Rigidbody__set_velocity(rb, { 0.f, 0.f, 0.f });
                if (Rigidbody__set_angularVelocity) Rigidbody__set_angularVelocity(rb, { 0.f, 0.f, 0.f });
            }
        }
    }

    static bool stepMotionRenderSynced(float dt) {
        if (s_phase == gp_drift::PHASE_OFF) return false;
        if (!rccinst || !isNativeValidUnityObject(rccinst) || !get_transform || !get_position_tf || !set_position_tf) {
            return false;
        }
        void* carTf = get_transform(rccinst);
        if (!carTf || !isNativeValidUnityObject(carTf)) return false;

        s_smoothDt = s_smoothDt * 0.72f + dt * 0.28f;
        float sdt = gp_drift::clampf(s_smoothDt, 0.004f, 0.036f);

        void* rb   = getLocalCarRigidbody();
        void* ctrl = readGcHandle(s_patchedCtrlGc);

        if (s_phase == gp_drift::PHASE_LAUNCH) {
            s_launchElapsed += sdt;
            auto sp0 = gp_drift::sampleTrack(0.0f);
            s_trackFwdX    = sp0.tx;
            s_trackFwdZ    = sp0.tz;
            s_trackRightX  = sp0.rx;
            s_trackRightZ  = sp0.rz;
            s_smoothCarYaw = atan2f(sp0.tx, sp0.tz) * gp_drift::kRad2Deg;
            s_curSteer     = 0.0f;

            if (s_needStartTeleport) {
                auto surfInit = sampleRoadSurface(sp0.x, sp0.z, sp0.y, sp0.tx, sp0.tz, sp0.rx, sp0.rz, false);
                set_position_tf(carTf, { sp0.x, surfInit.groundY + 0.62f, sp0.z });
                if (set_eulerAngles_tf) set_eulerAngles_tf(carTf, { 0.0f, s_smoothCarYaw, 0.0f });
                s_needStartTeleport = false;
            }

            Vector3 livePos = get_position_tf(carTf);

            if (!s_rideHeightMeasured) {
                if (rb) {
                    if (Rigidbody__set_isKinematic)     Rigidbody__set_isKinematic(rb, false);
                    if (Rigidbody__set_useGravity)      Rigidbody__set_useGravity(rb, true);
                    Vector3 curV = Rigidbody__get_velocity ? Rigidbody__get_velocity(rb) : Vector3{ 0.f, 0.f, 0.f };
                    if (Rigidbody__set_velocity)        Rigidbody__set_velocity(rb, { 0.f, fminf(curV.y, 0.5f), 0.f });
                    if (Rigidbody__set_angularVelocity) Rigidbody__set_angularVelocity(rb, { 0.f, 0.f, 0.f });
                }
                s_curCarPos = livePos;
                s_curCarFwd   = { sp0.tx, 0.0f, sp0.tz };
                s_curCarRight = { sp0.rx, 0.0f, sp0.rz };
                if (s_launchElapsed >= 0.44f) {

                    if (ctrl) measureCarWheelGeometry(ctrl, livePos, sp0.tx, sp0.tz, sp0.rx, sp0.rz);
                    auto surfSpawn = sampleRoadSurface(livePos.x, livePos.z, sp0.y, sp0.tx, sp0.tz, sp0.rx, sp0.rz, false);
                    float perpRide = (livePos.y - surfSpawn.groundY) * surfSpawn.normal.y;
                    s_carRideHeight      = gp_drift::clampf(perpRide, 0.20f, 1.10f);
                    s_smoothGroundY      = surfSpawn.groundY;
                    s_smoothUp           = surfSpawn.normal;
                    s_curRoadY           = surfSpawn.groundY;
                    s_hitRearL_Y         = surfSpawn.rearLeftY;
                    s_hitRearR_Y         = surfSpawn.rearRightY;
                    s_rideHeightMeasured = true;
                    if (ctrl) setCarWheelsPhysicsDisabled(ctrl, true);
                    if (rb) {
                        if (Rigidbody__set_useGravity)      Rigidbody__set_useGravity(rb, false);
                        if (Rigidbody__set_velocity)        Rigidbody__set_velocity(rb, { 0.f, 0.f, 0.f });
                        if (Rigidbody__set_angularVelocity) Rigidbody__set_angularVelocity(rb, { 0.f, 0.f, 0.f });
                        s_physicsTakenOver = true;
                    }
                }
            } else {
                if (ctrl && !s_wheelsDisabled) setCarWheelsPhysicsDisabled(ctrl, true);
                applyCarPoseOnRoadPlane(carTf, sp0.x, sp0.z, s_smoothGroundY, s_smoothUp, s_smoothCarYaw);
                if (rb) {
                    if (Rigidbody__set_useGravity)      Rigidbody__set_useGravity(rb, false);
                    if (Rigidbody__set_velocity)        Rigidbody__set_velocity(rb, { 0.f, 0.f, 0.f });
                    if (Rigidbody__set_angularVelocity) Rigidbody__set_angularVelocity(rb, { 0.f, 0.f, 0.f });
                    s_physicsTakenOver = true;
                }
            }

            s_lastWorldVel = { 0.f, 0.f, 0.f };

            if (s_wheelsDisabled && ctrl) {
                updateNativeWheelsAndWhiteSmoke(ctrl, sdt);
            }

            gp_drift::g_speedKmh.store(0.0f, std::memory_order_relaxed);
            gp_drift::g_slipDeg.store(0.0f, std::memory_order_relaxed);
            gp_drift::g_progress01.store(0.0f, std::memory_order_relaxed);

            if (s_launchElapsed >= 1.35f) {
                s_phase      = gp_drift::PHASE_DRIVING;
                s_driveSpeed = 10.0f;
                gp_drift::g_phase.store(gp_drift::PHASE_DRIVING, std::memory_order_relaxed);
            }
            return true;
        }

        if (ctrl && !s_wheelsDisabled) {
            setCarWheelsPhysicsDisabled(ctrl, true);
        }

        s_driveElapsed += sdt;

        int spdPre = gp_drift::g_speedPreset.load(std::memory_order_relaxed);
        float spdMult = (spdPre == 1) ? 1.20f : (spdPre == 2 ? 1.40f : 1.0f);

        auto peekPt = gp_drift::sampleTrack(s_sDist);
        float targetSpd = peekPt.speedMps * spdMult;

        if (s_driveSpeed < targetSpd) {
            float accel = (s_driveSpeed < 22.0f) ? (24.0f * spdMult) : (15.5f * spdMult);
            s_driveSpeed = fminf(targetSpd, s_driveSpeed + accel * sdt);
        } else {
            float decel = ((peekPt.flags & gp_drift_data::kFlagBrake) ? 19.0f : 13.0f) * spdMult;
            s_driveSpeed = fmaxf(targetSpd, s_driveSpeed - decel * sdt);
        }

        s_sDist = gp_drift::wrapS(s_sDist + s_driveSpeed * sdt);
        if (s_prevS > gp_drift_data::kLapLength * 0.85f && s_sDist < gp_drift_data::kLapLength * 0.15f) {
            s_lapNum++;
            gp_drift::g_lapNum.store(s_lapNum, std::memory_order_relaxed);
        }
        s_prevS = s_sDist;

        auto curPt   = gp_drift::sampleTrack(s_sDist);
        auto backPt  = gp_drift::sampleTrack(s_sDist - 3.5f);
        auto aheadPt = gp_drift::sampleTrack(s_sDist + 3.5f);
        bool inTunnel = (curPt.flags & gp_drift_data::kFlagTunnel) != 0;

        float splineY = 0.25f * backPt.y + 0.50f * curPt.y + 0.25f * aheadPt.y;

        s_trackFwdX   = curPt.tx;
        s_trackFwdZ   = curPt.tz;
        s_trackRightX = curPt.rx;
        s_trackRightZ = curPt.rz;
        s_curFlags    = curPt.flags;
        s_curShotIdx  = gp_drift::findShotForNode(curPt.nodeIdx);

        float spdFactor = gp_drift::clampf((s_driveSpeed - 7.0f) / 14.0f, 0.0f, 1.0f);
        s_slipTargetDeg = curPt.slipDeg * spdFactor;

        bool snappy = ((curPt.flags & (gp_drift_data::kFlagHandbrake | gp_drift_data::kFlagTransition)) != 0);
        float omega = snappy ? 7.4f : 5.4f;
        float slipAcc = (omega * omega) * (s_slipTargetDeg - s_slipCurDeg) - (2.0f * omega) * s_slipVelDeg;
        s_slipVelDeg += slipAcc * sdt;
        s_slipCurDeg += s_slipVelDeg * sdt;

        bool isHb = (curPt.flags & gp_drift_data::kFlagHandbrake) != 0;
        bool isTr = (curPt.flags & gp_drift_data::kFlagTransition) != 0;
        float wantSteer = gp_drift::clampf(-s_slipCurDeg / 38.0f, -1.0f, 1.0f);
        if (isHb && fabsf(s_slipCurDeg) < 14.0f && fabsf(s_slipTargetDeg) > 25.0f) {
            wantSteer = gp_drift::clampf(s_slipTargetDeg / 45.0f, -0.55f, 0.55f);
        } else if (isTr && fabsf(s_slipCurDeg) < 10.0f) {
            wantSteer = gp_drift::clampf(s_slipTargetDeg / 55.0f, -0.40f, 0.40f);
        }
        s_curSteer += (wantSteer - s_curSteer) * (1.0f - expf(-14.0f * sdt));

        float velYawDeg  = atan2f(curPt.tx, curPt.tz) * gp_drift::kRad2Deg;
        float wantCarYaw = velYawDeg + s_slipCurDeg;
        float yawDelta   = gp_drift::wrapDeg(wantCarYaw - s_smoothCarYaw);
        s_smoothCarYaw   = gp_drift::wrapDeg(s_smoothCarYaw + yawDelta * (1.0f - expf(-22.0f * sdt)));

        float carYawRad = s_smoothCarYaw * gp_drift::kDeg2Rad;
        float hFwdX     = sinf(carYawRad);
        float hFwdZ     = cosf(carYawRad);
        float hRightX   =  hFwdZ;
        float hRightZ   = -hFwdX;

        auto surf = sampleRoadSurface(curPt.x, curPt.z, splineY, hFwdX, hFwdZ, hRightX, hRightZ, inTunnel);

        float targetGroundY = surf.groundY;
        float gk = 1.0f - expf(-42.0f * sdt);
        s_smoothGroundY += (targetGroundY - s_smoothGroundY) * gk;
        if (s_smoothGroundY < targetGroundY - 0.035f) s_smoothGroundY = targetGroundY - 0.035f;
        if (s_smoothGroundY > targetGroundY + 0.035f) s_smoothGroundY = targetGroundY + 0.035f;

        float nk = 1.0f - expf(-22.0f * sdt);
        s_smoothUp = spiderNorm({
            s_smoothUp.x + (surf.normal.x - s_smoothUp.x) * nk,
            s_smoothUp.y + (surf.normal.y - s_smoothUp.y) * nk,
            s_smoothUp.z + (surf.normal.z - s_smoothUp.z) * nk
        }, { 0.0f, 1.0f, 0.0f });

        s_curRoadY   = s_smoothGroundY;
        s_hitRearL_Y = surf.rearLeftY;
        s_hitRearR_Y = surf.rearRightY;

        applyCarPoseOnRoadPlane(carTf, curPt.x, curPt.z, s_smoothGroundY, s_smoothUp, s_smoothCarYaw);

        Vector3 horizTr = { curPt.tx, 0.0f, curPt.tz };
        float trDot = spiderDot(horizTr, s_smoothUp);
        Vector3 trOnPlane = spiderNorm({
            horizTr.x - s_smoothUp.x * trDot,
            horizTr.y - s_smoothUp.y * trDot,
            horizTr.z - s_smoothUp.z * trDot
        }, horizTr);
        s_lastWorldVel = {
            trOnPlane.x * s_driveSpeed,
            trOnPlane.y * s_driveSpeed,
            trOnPlane.z * s_driveSpeed
        };

        if (rb) {
            if (Rigidbody__set_useGravity)      Rigidbody__set_useGravity(rb, false);
            if (Rigidbody__set_velocity)        Rigidbody__set_velocity(rb, s_lastWorldVel);
            if (Rigidbody__set_angularVelocity) Rigidbody__set_angularVelocity(rb, { 0.f, 0.f, 0.f });
            s_physicsTakenOver = true;
        }
        safeHeapWrite((uintptr_t)rccinst + 0x1C0, &s_lastWorldVel, sizeof(Vector3));

        if (ctrl) {
            updateNativeWheelsAndWhiteSmoke(ctrl, sdt);
        }

        gp_drift::g_speedKmh.store(s_driveSpeed * 3.6f, std::memory_order_relaxed);
        gp_drift::g_slipDeg.store(s_slipCurDeg, std::memory_order_relaxed);
        gp_drift::g_progress01.store(s_sDist / gp_drift_data::kLapLength, std::memory_order_relaxed);
        gp_drift::g_actionFlags.store(s_curFlags, std::memory_order_relaxed);
        gp_drift::g_shotIdx.store(s_curShotIdx, std::memory_order_relaxed);
        return true;
    }

}

static void resetGpDriftOnRoomExit() {
    gp_drift_engine::stopAndRestore(true);
}

static void tickGpDriftUnity() {
    using namespace gp_drift_engine;
    bool inRoom   = (PhotonNetwork__get_room && PhotonNetwork__get_room() != nullptr);
    bool carAlive = inRoom && rccinst && isNativeValidUnityObject(rccinst) &&
                    (g_hijackedViewId.load(std::memory_order_relaxed) == 0);

    if (!carAlive) {
        if (s_phase != gp_drift::PHASE_OFF || gp_drift::g_onGrandPrix.load(std::memory_order_relaxed)) {
            stopAndRestore(true);
        }
        return;
    }

    long long tMs = nowMs();
    if (tMs - s_lastSceneProbeMs >= 400) {
        s_lastSceneProbeMs  = tMs;
        s_isGrandPrixCached = probeIsGrandPrixScene();
    }

    gp_drift::g_onGrandPrix.store(s_isGrandPrixCached, std::memory_order_relaxed);
    if (!s_isGrandPrixCached) {
        if (s_phase != gp_drift::PHASE_OFF) {
            stopAndRestore(false);
        }
        return;
    }

    bool menuBlocked = manual_gearbox::g_menu_blocked.load(std::memory_order_relaxed);
    gp_drift::pollTouches(menuBlocked);

    if (gp_drift::g_stopRequested.exchange(false, std::memory_order_acq_rel)) {
        stopAndRestore(false);
        return;
    }

    if (gp_drift::g_startRequested.exchange(false, std::memory_order_acq_rel)) {
        if (s_phase == gp_drift::PHASE_OFF) {
            startRun();
        }
    }

    if (s_phase != gp_drift::PHASE_OFF) {
        if (opt_god_flight || opt_drone_enabled) {
            stopAndRestore(false);
            return;
        }
        bool wantHideHud = gp_drift::g_cinemaBars.load(std::memory_order_relaxed) && !menuBlocked;
        setCinemaGameHudHidden(wantHideHud);
    } else if (s_uiCurrentlyHidden) {
        setCinemaGameHudHidden(false);
    }
}

static void applyGpDriftInputsOnUpdate(void* carController) {
    using namespace gp_drift_engine;
    if (s_phase == gp_drift::PHASE_OFF) {
        if (s_patchedCtrlGc != 0) restorePatchedCarController();
        return;
    }
    if (!carController || !isNativeValidUnityObject(carController)) return;

    ensurePhysicsAndCamApis();
    uintptr_t c = (uintptr_t)carController;

    void* curPatched = readGcHandle(s_patchedCtrlGc);
    if (curPatched != carController) {
        restorePatchedCarController();
        KittyMemory::memRead(&s_origSteerAssist, reinterpret_cast<void*>(c + 0xD0), sizeof(bool));
        KittyMemory::memRead(&s_origTCS,         reinterpret_cast<void*>(c + 0xD8), sizeof(bool));
        KittyMemory::memRead(&s_origABS,         reinterpret_cast<void*>(c + 0xE8), sizeof(bool));
        KittyMemory::memRead(&s_origESP,         reinterpret_cast<void*>(c + 0xF4), sizeof(bool));
        s_patchedCtrlGc = makeGcHandle(carController);
    }

    bool bFalse = false;
    bool bTrue  = true;
    safeHeapWrite(c + 0x20,  &bTrue,  sizeof(bool));
    safeHeapWrite(c + 0xD0,  &bFalse, sizeof(bool));
    safeHeapWrite(c + 0xD8,  &bFalse, sizeof(bool));
    safeHeapWrite(c + 0xE8,  &bFalse, sizeof(bool));
    safeHeapWrite(c + 0xF4,  &bFalse, sizeof(bool));
    safeHeapWrite(c + 0x100, &bFalse, sizeof(bool));

    float throttle = 0.0f;
    float brake    = 0.0f;
    float steer    = s_curSteer;
    float hb       = 0.0f;
    bool  brakeKey = false;
    bool  accelKey = false;

    if (s_phase == gp_drift::PHASE_LAUNCH) {
        throttle = 1.0f;
        brake    = (s_launchElapsed < 1.15f) ? 0.35f : 0.0f;
        hb       = (s_launchElapsed < 1.25f) ? 1.0f  : 0.0f;
        steer    = 0.0f;
        accelKey = true;
        brakeKey = (brake > 0.1f);
    } else {
        bool isBrake = (s_curFlags & gp_drift_data::kFlagBrake) != 0;
        bool isHb    = (s_curFlags & gp_drift_data::kFlagHandbrake) != 0;

        if (isBrake) {
            brake    = 0.85f;
            throttle = 0.05f;
            hb       = isHb ? 0.90f : 0.0f;
            brakeKey = true;
            accelKey = false;
        } else if (isHb) {
            hb       = 1.0f;
            throttle = 0.92f;
            brake    = 0.22f;
            accelKey = true;
            brakeKey = true;
        } else {
            float mod = 0.86f + 0.14f * sinf(s_driveElapsed * 6.2f);
            throttle = (fabsf(s_slipCurDeg) > 14.0f) ? mod : 1.0f;
            brake    = 0.0f;
            hb       = 0.0f;
            accelKey = true;
            brakeKey = false;
        }
    }

    safeHeapWrite(c + 0x38, &brake,    sizeof(float));
    safeHeapWrite(c + 0x3C, &throttle, sizeof(float));
    safeHeapWrite(c + 0x40, &steer,    sizeof(float));
    safeHeapWrite(c + 0x44, &hb,       sizeof(float));
    safeHeapWrite(c + 0x5C, &brakeKey, sizeof(bool));
    safeHeapWrite(c + 0x5D, &accelKey, sizeof(bool));
    safeHeapWrite(c + 0x60, &steer,    sizeof(float));
    safeHeapWrite(c + 0x64, &brake,    sizeof(float));
    safeHeapWrite(c + 0x68, &throttle, sizeof(float));
    safeHeapWrite(c + 0x6C, &hb,       sizeof(float));
}

static void tickGpDriftFixed(void* carController) {
    using namespace gp_drift_engine;
    if (s_phase == gp_drift::PHASE_OFF || !carController || !isNativeValidUnityObject(carController)) return;

    if (s_physicsTakenOver) {
        void* rb = nullptr;
        KittyMemory::memRead(&rb, reinterpret_cast<void*>((uintptr_t)carController + 0x78), sizeof(void*));
        if (rb && isNativeValidUnityObject(rb)) {
            if (Rigidbody__set_useGravity)      Rigidbody__set_useGravity(rb, false);
            if (Rigidbody__set_velocity)        Rigidbody__set_velocity(rb, s_lastWorldVel);
            if (Rigidbody__set_angularVelocity) Rigidbody__set_angularVelocity(rb, { 0.f, 0.f, 0.f });
        }
    }
}

static bool tickGpDriftCamera(void*  ) {
    using namespace gp_drift_engine;
    if (s_phase == gp_drift::PHASE_OFF) {
        if (s_camCaptured) restoreCameraFov();
        return false;
    }

    ensurePhysicsAndCamApis();

    auto now = std::chrono::steady_clock::now();
    float rawDt = std::chrono::duration<float>(now - s_lastFrameTick).count();
    s_lastFrameTick = now;
    if (rawDt < 0.001f || rawDt > 0.06f) rawDt = 0.016f;

    if (!stepMotionRenderSynced(rawDt)) {
        return false;
    }

    int camMode = gp_drift::g_camMode.load(std::memory_order_relaxed);
    if (camMode == gp_drift::CAM_GAME) {
        if (s_camCaptured) restoreCameraFov();
        return false;
    }

    if (!Camera_get_main || !get_transform || !set_position_tf || !Transform__LookAt_up) {
        return false;
    }

    void* cam = Camera_get_main();
    if (!cam || !isNativeValidUnityObject(cam)) return false;
    void* camTf = get_transform(cam);
    if (!camTf || !isNativeValidUnityObject(camTf)) return false;

    if (!s_camCaptured) {
        s_camCaptured = true;
        if (Camera_get_fieldOfView) {
            float f = Camera_get_fieldOfView(cam);
            s_savedOrigFov = (f >= 30.0f && f <= 110.0f) ? f : 60.0f;
        } else {
            s_savedOrigFov = 60.0f;
        }
    }

    float dt = gp_drift::clampf(s_smoothDt, 0.004f, 0.036f);

    Vector3 carPos   = s_curCarPos;
    Vector3 carFwd   = s_curCarFwd;
    Vector3 carRight = s_curCarRight;
    Vector3 trFwd    = { s_trackFwdX, 0.0f, s_trackFwdZ };
    Vector3 trRight  = { s_trackRightX, 0.0f, s_trackRightZ };
    bool inTunnel    = (s_curFlags & gp_drift_data::kFlagTunnel) != 0;

    int shIdx = s_curShotIdx;
    if (shIdx < 0 || shIdx >= gp_drift_data::kShotCount) shIdx = 0;
    const auto& sh = gp_drift_data::kShots[shIdx];

    bool isLaunchIntro = (s_phase == gp_drift::PHASE_LAUNCH) || (s_lapNum == 1 && s_driveElapsed < 0.70f);
    uint8_t effType = sh.type;
    int cutKey = shIdx;

    if (isLaunchIntro) {
        cutKey = 1000;
    } else if (camMode != gp_drift::CAM_AUTO) {
        cutKey = 2000 + camMode;
        if (inTunnel) {
            effType = gp_drift_data::SHOT_TUNNEL_SPEED;
        } else if (camMode == gp_drift::CAM_DRONE) {
            effType = gp_drift_data::SHOT_FPV_DRONE;
        } else if (camMode == gp_drift::CAM_WHEEL) {
            effType = gp_drift_data::SHOT_LOW_WHEEL;
        } else if (camMode == gp_drift::CAM_FRONT) {
            effType = gp_drift_data::SHOT_FRONT_DRIFT;
        } else if (camMode == gp_drift::CAM_HELI) {
            effType = gp_drift_data::SHOT_HELI_SWEEP;
        }
    }

    bool hardCut = (!s_camPosInit || cutKey != s_lastCamCutKey);
    if (hardCut) {
        s_lastCamCutKey = cutKey;
        s_camShotTime   = 0.0f;
    } else {
        s_camShotTime += dt;
    }

    Vector3 desiredPos  = carPos;
    Vector3 desiredLook = { carPos.x, carPos.y + 0.68f, carPos.z };
    float   desiredFov  = 54.0f;
    float   desiredRoll = 0.0f;
    float   posSmoothK  = 6.5f;
    float   lookSmoothK = 10.5f;

    if (isLaunchIntro) {
        float totalT = (s_phase == gp_drift::PHASE_LAUNCH) ? s_launchElapsed : (1.35f + s_driveElapsed);
        float u = gp_drift::clampf(totalT / 2.05f, 0.0f, 1.0f);
        float e = u * u * (3.0f - 2.0f * u);
        float orbitDeg = -40.0f - 112.0f * e;
        float rad = orbitDeg * gp_drift::kDeg2Rad;
        float radius = 4.25f + 1.45f * e;
        float camH   = 0.85f + 0.68f * e;

        float ox = sinf(rad) * radius;
        float oz = cosf(rad) * radius;
        desiredPos = {
            carPos.x + carRight.x * ox + carFwd.x * oz,
            carPos.y + camH,
            carPos.z + carRight.z * ox + carFwd.z * oz
        };
        desiredLook = { carPos.x + carFwd.x * 0.45f, carPos.y + 0.65f, carPos.z + carFwd.z * 0.45f };
        desiredFov  = 43.0f + 16.0f * e;
        desiredRoll = -3.2f * sinf(u * gp_drift::kPi);
        posSmoothK  = 14.0f;
        lookSmoothK = 16.0f;
    } else {
        float slipSide = (fabsf(s_slipCurDeg) > 10.0f)
            ? (s_slipCurDeg < 0.0f ? 1.0f : -1.0f)
            : (float)(sh.side != 0 ? sh.side : 1);

        switch (effType) {
            case gp_drift_data::SHOT_TRACKSIDE: {
                desiredPos = { sh.camX, sh.camY, sh.camZ };
                desiredLook = {
                    carPos.x + trFwd.x * 1.2f,
                    carPos.y + 0.68f,
                    carPos.z + trFwd.z * 1.2f
                };
                float dx = desiredPos.x - carPos.x;
                float dz = desiredPos.z - carPos.z;
                float dist = sqrtf(dx * dx + dz * dz);
                float zoomT = gp_drift::clampf((56.0f - dist) / 48.0f, 0.0f, 1.0f);
                desiredFov  = sh.fovMin + (sh.fovMax - sh.fovMin) * zoomT;
                desiredRoll = gp_drift::clampf(-s_slipCurDeg * 0.07f, -4.2f, 4.2f);
                posSmoothK  = 50.0f;
                lookSmoothK = 12.0f;
                break;
            }
            case gp_drift_data::SHOT_FPV_DRONE: {
                float sideSign = (camMode == gp_drift::CAM_AUTO && sh.side != 0) ? (float)sh.side : slipSide;
                float driftRatio = fabsf(s_slipCurDeg) / 58.0f;
                float backD = 5.7f + 1.2f * driftRatio;
                float sideD = sideSign * (3.0f + 1.6f * driftRatio + 0.55f * sinf(s_camShotTime * 0.9f));
                float camH  = 2.05f + 0.40f * sinf(s_camShotTime * 0.7f);
                desiredPos = {
                    carPos.x - trFwd.x * backD + trRight.x * sideD,
                    carPos.y + camH,
                    carPos.z - trFwd.z * backD + trRight.z * sideD
                };
                desiredLook = {
                    carPos.x + trFwd.x * 2.2f,
                    carPos.y + 0.62f,
                    carPos.z + trFwd.z * 2.2f
                };
                desiredFov  = 52.0f + 10.0f * gp_drift::clampf((s_driveSpeed - 28.0f) / 24.0f, 0.0f, 1.0f);
                desiredRoll = gp_drift::clampf(-s_slipCurDeg * 0.16f, -9.0f, 9.0f);
                posSmoothK  = 6.8f;
                lookSmoothK = 11.5f;
                break;
            }
            case gp_drift_data::SHOT_LOW_FENDER: {
                float sideSign = (sh.side != 0) ? (float)sh.side : 1.0f;
                desiredPos = {
                    carPos.x - trFwd.x * 4.4f + trRight.x * (sideSign * 1.95f),
                    carPos.y + 0.78f,
                    carPos.z - trFwd.z * 4.4f + trRight.z * (sideSign * 1.95f)
                };
                desiredLook = {
                    carPos.x + trFwd.x * 3.0f,
                    carPos.y + 0.58f,
                    carPos.z + trFwd.z * 3.0f
                };
                desiredFov  = 59.0f + 8.0f * gp_drift::clampf(s_driveSpeed / 52.0f, 0.0f, 1.0f);
                desiredRoll = gp_drift::clampf(-s_slipCurDeg * 0.11f, -6.5f, 6.5f);
                posSmoothK  = 11.0f;
                lookSmoothK = 14.0f;
                break;
            }
            case gp_drift_data::SHOT_LOW_WHEEL: {
                float sideSign = (camMode == gp_drift::CAM_AUTO && sh.side != 0) ? (float)sh.side : slipSide;
                float sweep = sinf(s_camShotTime * 0.95f) * 1.0f;
                desiredPos = {
                    carPos.x + trRight.x * (sideSign * 3.25f) + trFwd.x * (-1.35f + sweep),
                    carPos.y + 0.62f,
                    carPos.z + trRight.z * (sideSign * 3.25f) + trFwd.z * (-1.35f + sweep)
                };
                desiredLook = {
                    carPos.x + carFwd.x * 0.35f,
                    carPos.y + 0.48f,
                    carPos.z + carFwd.z * 0.35f
                };
                desiredFov  = 60.0f;
                desiredRoll = sideSign * 3.8f;
                posSmoothK  = 10.0f;
                lookSmoothK = 14.0f;
                break;
            }
            case gp_drift_data::SHOT_FRONT_DRIFT: {
                float sideSign = (camMode == gp_drift::CAM_AUTO && sh.side != 0) ? (float)sh.side : -slipSide;
                float aheadD = 7.4f + 0.8f * sinf(s_camShotTime * 0.85f);
                float sideD  = sideSign * (3.7f + 0.7f * cosf(s_camShotTime * 0.75f));
                desiredPos = {
                    carPos.x + trFwd.x * aheadD + trRight.x * sideD,
                    carPos.y + 1.32f,
                    carPos.z + trFwd.z * aheadD + trRight.z * sideD
                };
                desiredLook = {
                    carPos.x + carFwd.x * 0.30f,
                    carPos.y + 0.64f,
                    carPos.z + carFwd.z * 0.30f
                };
                desiredFov  = 49.0f + 7.0f * gp_drift::clampf(fabsf(s_slipCurDeg) / 56.0f, 0.0f, 1.0f);
                desiredRoll = gp_drift::clampf(s_slipCurDeg * 0.12f, -7.0f, 7.0f);
                posSmoothK  = 8.5f;
                lookSmoothK = 13.0f;
                break;
            }
            case gp_drift_data::SHOT_HELI_SWEEP: {
                float sideSign = (camMode == gp_drift::CAM_AUTO && sh.side != 0) ? (float)sh.side : 1.0f;
                float orbit = s_camShotTime * 0.28f;
                float backD = 9.0f + 3.8f * cosf(orbit);
                float sideD = sideSign * (11.2f + 3.2f * sinf(orbit));
                desiredPos = {
                    carPos.x - trFwd.x * backD + trRight.x * sideD,
                    carPos.y + 10.8f + 1.4f * sinf(orbit * 0.8f),
                    carPos.z - trFwd.z * backD + trRight.z * sideD
                };
                desiredLook = {
                    carPos.x + trFwd.x * 3.5f,
                    carPos.y + 0.45f,
                    carPos.z + trFwd.z * 3.5f
                };
                desiredFov  = 47.0f;
                desiredRoll = 0.0f;
                posSmoothK  = 4.5f;
                lookSmoothK = 9.0f;
                break;
            }
            case gp_drift_data::SHOT_TUNNEL_SPEED: {
                float weave = 0.42f * sinf(s_camShotTime * 1.6f);
                desiredPos = {
                    carPos.x - trFwd.x * 4.65f + trRight.x * weave,
                    carPos.y + 1.28f,
                    carPos.z - trFwd.z * 4.65f + trRight.z * weave
                };
                desiredLook = {
                    carPos.x + trFwd.x * 8.5f,
                    carPos.y + 0.82f,
                    carPos.z + trFwd.z * 8.5f
                };
                desiredFov  = 70.0f + 5.0f * gp_drift::clampf((s_driveSpeed - 42.0f) / 14.0f, 0.0f, 1.0f);
                desiredRoll = -weave * 4.5f;
                posSmoothK  = 14.0f;
                lookSmoothK = 16.0f;
                break;
            }
            case gp_drift_data::SHOT_FINISH_HERO:
            default: {
                float u = gp_drift::clampf(s_camShotTime / 3.0f, 0.0f, 1.0f);
                float aheadD = 9.2f - 15.5f * u;
                float sideD  = -4.2f - 1.2f * u;
                desiredPos = {
                    carPos.x + trFwd.x * aheadD + trRight.x * sideD,
                    carPos.y + 1.22f + 0.85f * u,
                    carPos.z + trFwd.z * aheadD + trRight.z * sideD
                };
                desiredLook = {
                    carPos.x + trFwd.x * 1.5f,
                    carPos.y + 0.66f,
                    carPos.z + trFwd.z * 1.5f
                };
                desiredFov  = 48.0f + 12.0f * u;
                desiredRoll = -3.8f * (1.0f - u);
                posSmoothK  = 9.0f;
                lookSmoothK = 13.0f;
                break;
            }
        }
    }

    float minCamY = fmaxf(carPos.y, s_curRoadY) + 0.45f;
    if (desiredPos.y < minCamY) desiredPos.y = minCamY;
    if (inTunnel) {
        float maxTunnelY = s_curRoadY + 2.05f;
        if (desiredPos.y > maxTunnelY) desiredPos.y = maxTunnelY;
    }

    if (hardCut) {
        s_camPos     = desiredPos;
        s_camLook    = desiredLook;
        s_camFov     = desiredFov;
        s_camRollDeg = desiredRoll;
        s_camPosInit = true;
    } else {
        float pk = 1.0f - expf(-posSmoothK * dt);
        float lk = 1.0f - expf(-lookSmoothK * dt);
        float fk = 1.0f - expf(-6.0f * dt);
        s_camPos.x   += (desiredPos.x  - s_camPos.x)   * pk;
        s_camPos.y   += (desiredPos.y  - s_camPos.y)   * pk;
        s_camPos.z   += (desiredPos.z  - s_camPos.z)   * pk;
        s_camLook.x  += (desiredLook.x - s_camLook.x)  * lk;
        s_camLook.y  += (desiredLook.y - s_camLook.y)  * lk;
        s_camLook.z  += (desiredLook.z - s_camLook.z)  * lk;
        s_camFov     += (desiredFov    - s_camFov)     * fk;
        s_camRollDeg += (desiredRoll   - s_camRollDeg) * fk;
    }

    if (s_camPos.y < minCamY) s_camPos.y = minCamY;
    if (inTunnel && s_camPos.y > s_curRoadY + 2.05f) s_camPos.y = s_curRoadY + 2.05f;

    Vector3 lookDir = {
        s_camLook.x - s_camPos.x,
        s_camLook.y - s_camPos.y,
        s_camLook.z - s_camPos.z
    };
    float ldLen = sqrtf(lookDir.x * lookDir.x + lookDir.y * lookDir.y + lookDir.z * lookDir.z);
    Vector3 camUp = { 0.0f, 1.0f, 0.0f };
    if (ldLen > 0.05f && fabsf(s_camRollDeg) > 0.05f) {
        float rLen = sqrtf(lookDir.z * lookDir.z + lookDir.x * lookDir.x);
        if (rLen > 0.05f) {
            float rx =  lookDir.z / rLen;
            float rz = -lookDir.x / rLen;
            float rr = s_camRollDeg * gp_drift::kDeg2Rad;
            float sr = sinf(rr);
            float cr = cosf(rr);
            camUp = { rx * sr, cr, rz * sr };
        }
    }

    set_position_tf(camTf, s_camPos);
    Transform__LookAt_up(camTf, s_camLook, camUp);
    if (Camera_set_fieldOfView) {
        Camera_set_fieldOfView(cam, gp_drift::clampf(s_camFov, 32.0f, 80.0f));
    }
    return true;
}
