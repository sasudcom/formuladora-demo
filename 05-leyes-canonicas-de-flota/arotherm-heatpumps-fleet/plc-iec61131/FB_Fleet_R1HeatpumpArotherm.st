(* ============================================================================ *)
(* SASUD — Formuladora (Flota) | IEC 61131-3 ST: FB_Fleet_R1HeatpumpArotherm *)
(* Caso: r1_heatpump_arotherm | SHA-256 Expediente Flota: 36bd1194638bcea389ef70a3... *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_Fleet_R1HeatpumpArotherm
VAR_INPUT
    in_Q_heat : LREAL; (* [W] [560.9, 7279.0] *)
    in_T_flow : LREAL; (* [degC] [17.30000000000001, 54.18000000000001] *)
    in_T_outside : LREAL; (* [degC] [-8.480000000000018, 19.180000000000007] *)
    in_P_nom : LREAL; (* [W] [5000.0, 10000.0] *)
    xHasYMeas : BOOL := FALSE; (* Shadow Mode DNV-RP-A204 *)
    rYMeas : LREAL := 0.0; (* [W] *)
END_VAR
VAR_INPUT RETAIN
    rKappa_c_comp : LREAL := 0.27004734101621497; (* SI: 1 | Obs: [0.23100534973243392, 0.4003501172390231] | Prior: [0.1835307511264101, 0.4003501172390231] *)
END_VAR
VAR_OUTPUT
    out_P_elec : LREAL;
    iQualityCode : INT; (* 0=OK, 1=NaN, 2=InOOR, 3=DomGuard, 6=ParamHold, 7=ShadowStructWarn, 8=ParamPriorWarn *)
    xParamOutOfRange : BOOL;
    xShadowStructWarn : BOOL;
    rShadowRmseRatio : LREAL;
END_VAR
VAR
    rLastValidOut : LREAL := 596.1500000000001;
    xDomainFault : BOOL := FALSE;
    xInputOutOfRange : BOOL := FALSE;
    rEwmaResidSq : LREAL := 0.0;
    udShadowCount : UDINT := 0;
    rYPlant : LREAL := 0.0;
    rYmSi : LREAL := 0.0;
    rResSi : LREAL := 0.0;
    si_Q_heat_raw : LREAL;
    si_T_flow_raw : LREAL;
    si_T_outside_raw : LREAL;
    si_P_nom_raw : LREAL;
    kp_si_c_comp : LREAL;
    g_den_1 : LREAL;
    g_den_2 : LREAL;
    g_rpb_3 : LREAL;
    y_si_out : LREAL;
END_VAR

xParamOutOfRange := FALSE;
xInputOutOfRange := FALSE;
xShadowStructWarn := FALSE;
rShadowRmseRatio := 0.0;
xDomainFault := FALSE;
IF (rKappa_c_comp <> rKappa_c_comp) THEN
    iQualityCode := 1;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (in_Q_heat <> in_Q_heat) THEN
    iQualityCode := 1;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_flow <> in_T_flow) THEN
    iQualityCode := 1;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_outside <> in_T_outside) THEN
    iQualityCode := 1;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (in_P_nom <> in_P_nom) THEN
    iQualityCode := 1;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (rKappa_c_comp < 0.1835307511264101) OR (rKappa_c_comp > 0.4003501172390231) THEN
    xParamOutOfRange := TRUE;
    iQualityCode := 6;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (rKappa_c_comp < 0.23100534973243392) OR (rKappa_c_comp > 0.4003501172390231) THEN
    xParamOutOfRange := TRUE;
END_IF;
IF (in_Q_heat < 560.9) OR (in_Q_heat > 7279.0) THEN
    iQualityCode := 2;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_flow < 17.30000000000001) OR (in_T_flow > 54.18000000000001) THEN
    iQualityCode := 2;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_outside < -8.480000000000018) OR (in_T_outside > 19.180000000000007) THEN
    iQualityCode := 2;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
IF (in_P_nom < 5000.0) OR (in_P_nom > 10000.0) THEN
    iQualityCode := 2;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
si_Q_heat_raw := (in_Q_heat * 1.0) + (0.0);
si_T_flow_raw := (in_T_flow * 1.0) + (273.15);
si_T_outside_raw := (in_T_outside * 1.0) + (273.15);
si_P_nom_raw := (in_P_nom * 1.0) + (0.0);
IF NOT (si_T_flow_raw > si_T_outside_raw) THEN
    iQualityCode := 3;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
kp_si_c_comp := rKappa_c_comp;
g_den_1 := si_P_nom_raw;
IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
g_den_2 := si_T_outside_raw;
IF (g_den_2 <> g_den_2) OR (ABS(g_den_2) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_2 := 1.0; END_IF;
g_rpb_3 := ((si_T_flow_raw) / g_den_2);
IF (g_rpb_3 <> g_rpb_3) OR (g_rpb_3 <= 1.0E-18) THEN xDomainFault := TRUE; g_rpb_3 := 1.0; END_IF;
IF (ABS((5.0) * LN(g_rpb_3)) > 80.0) THEN xDomainFault := TRUE; g_rpb_3 := 1.0; END_IF;
y_si_out := (((0.020334989618151385 * si_P_nom_raw) + (((0.07428540840113035 * (si_Q_heat_raw * si_Q_heat_raw))) / g_den_1)) + ((si_Q_heat_raw * kp_si_c_comp) * (EXP((5.0) * LN(g_rpb_3)) - 1.0)));
IF xDomainFault OR (y_si_out <> y_si_out) THEN
    iQualityCode := 3;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
rYPlant := (y_si_out - (0.0)) / 1.0;
IF (rYPlant <> rYPlant) OR (rYPlant < 0.0) OR (rYPlant > 8120.422197271595) THEN
    iQualityCode := 3;
    out_P_elec := rLastValidOut;
    RETURN;
END_IF;
out_P_elec := rYPlant;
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
    rResSi := rYmSi - y_si_out;
    IF udShadowCount = 0 THEN
        rEwmaResidSq := rResSi * rResSi;
    ELSE
        rEwmaResidSq := (1.0 - 0.05) * rEwmaResidSq + 0.05 * (rResSi * rResSi);
    END_IF;
    udShadowCount := udShadowCount + 1;
    rShadowRmseRatio := SQRT(rEwmaResidSq) / 50.3684300952121;
    IF (udShadowCount >= 20) AND (rShadowRmseRatio > 2.2) THEN
        xShadowStructWarn := TRUE;
        iQualityCode := 7;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
