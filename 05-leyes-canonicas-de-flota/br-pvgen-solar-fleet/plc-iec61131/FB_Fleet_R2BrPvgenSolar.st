(* ============================================================================ *)
(* SASUD — Formuladora (Flota) | IEC 61131-3 ST: FB_Fleet_R2BrPvgenSolar *)
(* Caso: r2_br_pvgen_solar | SHA-256 Expediente Flota: adeacec2bed076e106e05090... *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_Fleet_R2BrPvgenSolar
VAR_INPUT
    in_G_poa : LREAL; (* [W/m**2] [80.07340467961728, 1384.4341433835373] *)
    in_A_array : LREAL; (* [m2] [6150.57696, 31040.82432] *)
    in_P_nom : LREAL; (* [W] [1000000.0, 5000000.0] *)
    xHasYMeas : BOOL := FALSE; (* Shadow Mode DNV-RP-A204 *)
    rYMeas : LREAL := 0.0; (* [W] *)
END_VAR
VAR_OUTPUT
    out_P_ac : LREAL;
    iQualityCode : INT; (* 0=OK, 1=NaN, 2=InOOR, 3=DomGuard, 6=ParamHold, 7=ShadowStructWarn, 8=ParamPriorWarn *)
    xParamOutOfRange : BOOL;
    xShadowStructWarn : BOOL;
    rShadowRmseRatio : LREAL;
END_VAR
VAR
    rLastValidOut : LREAL := 1379505.060416559;
    xDomainFault : BOOL := FALSE;
    xInputOutOfRange : BOOL := FALSE;
    rEwmaResidSq : LREAL := 0.0;
    udShadowCount : UDINT := 0;
    rYPlant : LREAL := 0.0;
    rYmSi : LREAL := 0.0;
    rResSi : LREAL := 0.0;
    si_G_poa_raw : LREAL;
    si_A_array_raw : LREAL;
    si_P_nom_raw : LREAL;
    g_den_1 : LREAL;
    t_ssa_0 : LREAL;
    g_den_2 : LREAL;
    g_rpb_3 : LREAL;
    g_rpb_4 : LREAL;
    g_den_5 : LREAL;
    y_si_out : LREAL;
END_VAR

xParamOutOfRange := FALSE;
xInputOutOfRange := FALSE;
xShadowStructWarn := FALSE;
rShadowRmseRatio := 0.0;
xDomainFault := FALSE;
IF (in_G_poa <> in_G_poa) THEN
    iQualityCode := 1;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
IF (in_A_array <> in_A_array) THEN
    iQualityCode := 1;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
IF (in_P_nom <> in_P_nom) THEN
    iQualityCode := 1;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
IF (in_G_poa < 80.07340467961728) OR (in_G_poa > 1384.4341433835373) THEN
    iQualityCode := 2;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
IF (in_A_array < 6150.57696) OR (in_A_array > 31040.82432) THEN
    iQualityCode := 2;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
IF (in_P_nom < 1000000.0) OR (in_P_nom > 5000000.0) THEN
    iQualityCode := 2;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
si_G_poa_raw := (in_G_poa * 1.0) + (0.0);
si_A_array_raw := (in_A_array * 1.0) + (0.0);
si_P_nom_raw := (in_P_nom * 1.0) + (0.0);
g_den_1 := (1.0 + (((0.19537343559595913 * si_G_poa_raw)) / 615.0619930379346));
IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
t_ssa_0 := (((si_A_array_raw * si_G_poa_raw)) / g_den_1);
g_den_2 := si_P_nom_raw;
IF (g_den_2 <> g_den_2) OR (ABS(g_den_2) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_2 := 1.0; END_IF;
g_rpb_3 := ((t_ssa_0) / g_den_2);
IF (g_rpb_3 <> g_rpb_3) OR (g_rpb_3 <= 1.0E-18) THEN xDomainFault := TRUE; g_rpb_3 := 1.0; END_IF;
IF (ABS((8.978029322678996) * LN(g_rpb_3)) > 80.0) THEN xDomainFault := TRUE; g_rpb_3 := 1.0; END_IF;
g_rpb_4 := (1.0 + (8.329072246947959E-07 * EXP((8.978029322678996) * LN(g_rpb_3))));
IF (g_rpb_4 <> g_rpb_4) OR (g_rpb_4 <= 1.0E-18) THEN xDomainFault := TRUE; g_rpb_4 := 1.0; END_IF;
IF (ABS((0.11138301781594152) * LN(g_rpb_4)) > 80.0) THEN xDomainFault := TRUE; g_rpb_4 := 1.0; END_IF;
g_den_5 := EXP((0.11138301781594152) * LN(g_rpb_4));
IF (g_den_5 <> g_den_5) OR (ABS(g_den_5) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_5 := 1.0; END_IF;
y_si_out := (((0.21030892623950137 * t_ssa_0)) / g_den_5);
IF xDomainFault OR (y_si_out <> y_si_out) THEN
    iQualityCode := 3;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
rYPlant := (y_si_out - (0.0)) / 1.0;
IF (rYPlant <> rYPlant) OR (rYPlant < 0.0) OR (rYPlant > 28954288.345174454) THEN
    iQualityCode := 3;
    out_P_ac := rLastValidOut;
    RETURN;
END_IF;
out_P_ac := rYPlant;
rLastValidOut := rYPlant;
IF xParamOutOfRange THEN
    iQualityCode := 8;
ELSIF xInputOutOfRange THEN
    iQualityCode := 2;
ELSE
    iQualityCode := 0;
END_IF;
IF xHasYMeas AND (rYMeas = rYMeas) THEN
    rYmSi := (rYMeas * 1.0) + (0.0);
    IF (rYmSi > 1.0E-12) AND (y_si_out > 1.0E-12) THEN
        rResSi := LN(rYmSi / y_si_out);
        IF udShadowCount = 0 THEN
            rEwmaResidSq := rResSi * rResSi;
        ELSE
            rEwmaResidSq := (1.0 - 0.05) * rEwmaResidSq + 0.05 * (rResSi * rResSi);
        END_IF;
        udShadowCount := udShadowCount + 1;
        rShadowRmseRatio := SQRT(rEwmaResidSq) / 0.25960667554306355;
        IF (udShadowCount >= 20) AND (rShadowRmseRatio > 2.2) THEN
            xShadowStructWarn := TRUE;
            iQualityCode := 7;
        END_IF;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
