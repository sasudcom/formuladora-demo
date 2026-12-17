(* ============================================================================ *)
(* SASUD — Formuladora (Flota) | IEC 61131-3 ST: FB_Fleet_R4PenmanshielFull *)
(* Caso: r4_penmanshiel_full | SHA-256 Expediente Flota: 9b7de9bf9da3b5c91c96a906... *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_Fleet_R4PenmanshielFull
VAR_INPUT
    in_v_wind : LREAL; (* [m/s] [3.5, 21.81] *)
    in_T_amb : LREAL; (* [degC] [-2.990000000000009, 28.24000000000001] *)
    xHasYMeas : BOOL := FALSE; (* Shadow Mode DNV-RP-A204 *)
    rYMeas : LREAL := 0.0; (* [kW] *)
END_VAR
VAR_INPUT RETAIN
    rKappa_c_2 : LREAL := -0.48176929072114; (* SI: 1 | Obs: [-0.49331252579653856, -0.4574535636659512] | Prior: [-0.5232309119167708, -0.4319101146449064] *)
END_VAR
VAR_OUTPUT
    out_P_act : LREAL;
    iQualityCode : INT; (* 0=OK, 1=NaN, 2=InOOR, 3=DomGuard, 6=ParamHold, 7=ShadowStructWarn, 8=ParamPriorWarn *)
    xParamOutOfRange : BOOL;
    xShadowStructWarn : BOOL;
    rShadowRmseRatio : LREAL;
END_VAR
VAR
    rLastValidOut : LREAL := 594.59003;
    xDomainFault : BOOL := FALSE;
    xInputOutOfRange : BOOL := FALSE;
    rEwmaResidSq : LREAL := 0.0;
    udShadowCount : UDINT := 0;
    rYPlant : LREAL := 0.0;
    rYmSi : LREAL := 0.0;
    rResSi : LREAL := 0.0;
    si_v_wind_raw : LREAL;
    si_T_amb_raw : LREAL;
    kp_si_c_2 : LREAL;
    g_lg_1 : LREAL;
    g_den_2 : LREAL;
    g_ex_3 : LREAL;
    g_pw_4 : LREAL;
    y_si_out : LREAL;
END_VAR

xParamOutOfRange := FALSE;
xInputOutOfRange := FALSE;
xShadowStructWarn := FALSE;
rShadowRmseRatio := 0.0;
xDomainFault := FALSE;
IF (rKappa_c_2 <> rKappa_c_2) THEN
    iQualityCode := 1;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
IF (in_v_wind <> in_v_wind) THEN
    iQualityCode := 1;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_amb <> in_T_amb) THEN
    iQualityCode := 1;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
IF (rKappa_c_2 < -0.5232309119167708) OR (rKappa_c_2 > -0.4319101146449064) THEN
    xParamOutOfRange := TRUE;
    iQualityCode := 6;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
IF (rKappa_c_2 < -0.49331252579653856) OR (rKappa_c_2 > -0.4574535636659512) THEN
    xParamOutOfRange := TRUE;
END_IF;
IF (in_v_wind < 3.5) OR (in_v_wind > 21.81) THEN
    iQualityCode := 2;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_amb < -2.990000000000009) OR (in_T_amb > 28.24000000000001) THEN
    iQualityCode := 2;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
si_v_wind_raw := (in_v_wind * 1.0) + (0.0);
si_T_amb_raw := (in_T_amb * 1.0) + (273.15);
kp_si_c_2 := rKappa_c_2;
g_lg_1 := ((si_T_amb_raw) / 288.15);
IF (g_lg_1 <> g_lg_1) OR (g_lg_1 <= 1.0E-18) THEN xDomainFault := TRUE; g_lg_1 := 1.0; END_IF;
g_den_2 := (kp_si_c_2 - LN(g_lg_1));
IF (g_den_2 <> g_den_2) OR (ABS(g_den_2) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_2 := 1.0; END_IF;
g_ex_3 := (((0.05276900204021813 + (((1550.7502461911204 * (si_v_wind_raw * si_v_wind_raw * si_v_wind_raw))) / 2049999.9999999998))) / g_den_2);
IF (g_ex_3 <> g_ex_3) OR (ABS(g_ex_3) > 80.0) THEN xDomainFault := TRUE; g_ex_3 := 0.0; END_IF;
g_pw_4 := (EXP(g_ex_3) - 0.999540524718945);
y_si_out := (2049999.9999999998 * (g_pw_4 * g_pw_4));
IF xDomainFault OR (y_si_out <> y_si_out) THEN
    iQualityCode := 3;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
rYPlant := (y_si_out - (0.0)) / 1000.0;
IF (rYPlant <> rYPlant) OR (rYPlant < 0.0) OR (rYPlant > 5122.7402999999995) THEN
    iQualityCode := 3;
    out_P_act := rLastValidOut;
    RETURN;
END_IF;
out_P_act := rYPlant;
rLastValidOut := rYPlant;
IF xParamOutOfRange THEN
    iQualityCode := 8;
ELSIF xInputOutOfRange THEN
    iQualityCode := 2;
ELSE
    iQualityCode := 0;
END_IF;
IF xHasYMeas AND (rYMeas = rYMeas) THEN
    rYmSi := (rYMeas * 1000.0) + (0.0);
    rResSi := rYmSi - y_si_out;
    IF udShadowCount = 0 THEN
        rEwmaResidSq := rResSi * rResSi;
    ELSE
        rEwmaResidSq := (1.0 - 0.05) * rEwmaResidSq + 0.05 * (rResSi * rResSi);
    END_IF;
    udShadowCount := udShadowCount + 1;
    rShadowRmseRatio := SQRT(rEwmaResidSq) / 50613.68795682586;
    IF (udShadowCount >= 20) AND (rShadowRmseRatio > 2.2) THEN
        xShadowStructWarn := TRUE;
        iQualityCode := 7;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
