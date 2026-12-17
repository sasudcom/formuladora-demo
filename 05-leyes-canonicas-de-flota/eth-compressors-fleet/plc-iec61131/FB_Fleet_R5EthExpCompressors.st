(* ============================================================================ *)
(* SASUD — Formuladora (Flota) | IEC 61131-3 ST: FB_Fleet_R5EthExpCompressors *)
(* Caso: r5_eth_exp_compressors | SHA-256 Expediente Flota: d90cb3bd006fdd8909a80b44... *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_Fleet_R5EthExpCompressors
VAR_INPUT
    in_p_suc : LREAL; (* [bar] [0.4726, 45.2266] *)
    in_p_dis : LREAL; (* [bar] [2.1003, 95.1423] *)
    in_T_suc : LREAL; (* [degC] [3.4499999999999886, 102.09000000000003] *)
    xHasYMeas : BOOL := FALSE; (* Shadow Mode DNV-RP-A204 *)
    rYMeas : LREAL := 0.0; (* [1] *)
END_VAR
VAR_INPUT RETAIN
    rKappa_c_cl : LREAL := 0.03384376721618049; (* SI: 1 | Obs: [0.023774686951422055, 0.037858225539920444] | Prior: [0.017944569442124934, 0.060459182206446145] *)
END_VAR
VAR_OUTPUT
    out_eta_vol : LREAL;
    iQualityCode : INT; (* 0=OK, 1=NaN, 2=InOOR, 3=DomGuard, 6=ParamHold, 7=ShadowStructWarn, 8=ParamPriorWarn *)
    xParamOutOfRange : BOOL;
    xShadowStructWarn : BOOL;
    rShadowRmseRatio : LREAL;
END_VAR
VAR
    rLastValidOut : LREAL := 0.774;
    xDomainFault : BOOL := FALSE;
    xInputOutOfRange : BOOL := FALSE;
    rEwmaResidSq : LREAL := 0.0;
    udShadowCount : UDINT := 0;
    rYPlant : LREAL := 0.0;
    rYmSi : LREAL := 0.0;
    rResSi : LREAL := 0.0;
    si_p_suc_raw : LREAL;
    si_p_dis_raw : LREAL;
    si_T_suc_raw : LREAL;
    kp_si_c_cl : LREAL;
    g_den_1 : LREAL;
    y_si_out : LREAL;
END_VAR

xParamOutOfRange := FALSE;
xInputOutOfRange := FALSE;
xShadowStructWarn := FALSE;
rShadowRmseRatio := 0.0;
xDomainFault := FALSE;
IF (rKappa_c_cl <> rKappa_c_cl) THEN
    iQualityCode := 1;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
IF (in_p_suc <> in_p_suc) THEN
    iQualityCode := 1;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
IF (in_p_dis <> in_p_dis) THEN
    iQualityCode := 1;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_suc <> in_T_suc) THEN
    iQualityCode := 1;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
IF (rKappa_c_cl < 0.017944569442124934) OR (rKappa_c_cl > 0.060459182206446145) THEN
    xParamOutOfRange := TRUE;
    iQualityCode := 6;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
IF (rKappa_c_cl < 0.023774686951422055) OR (rKappa_c_cl > 0.037858225539920444) THEN
    xParamOutOfRange := TRUE;
END_IF;
IF (in_p_suc < 0.4726) OR (in_p_suc > 45.2266) THEN
    iQualityCode := 2;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
IF (in_p_dis < 2.1003) OR (in_p_dis > 95.1423) THEN
    iQualityCode := 2;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
IF (in_T_suc < 3.4499999999999886) OR (in_T_suc > 102.09000000000003) THEN
    iQualityCode := 2;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
si_p_suc_raw := (in_p_suc * 100000.0) + (0.0);
si_p_dis_raw := (in_p_dis * 100000.0) + (0.0);
si_T_suc_raw := (in_T_suc * 1.0) + (273.15);
IF NOT (si_p_dis_raw > si_p_suc_raw) THEN
    iQualityCode := 3;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
kp_si_c_cl := rKappa_c_cl;
g_den_1 := si_p_suc_raw;
IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
y_si_out := ((((0.6536106306603113 + (5.0249049856064166E-08 * si_p_suc_raw)) + (((0.30661166984680976 * si_T_suc_raw)) / 332.47999999999996)) - (5.0249049856064166E-08 * si_p_dis_raw)) - ((0.9602223005071211 * kp_si_c_cl) * (((si_p_dis_raw) / g_den_1) - 1.0)));
IF xDomainFault OR (y_si_out <> y_si_out) THEN
    iQualityCode := 3;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
rYPlant := (y_si_out - (0.0)) / 1.0;
IF (rYPlant <> rYPlant) OR (rYPlant < -1.4922) OR (rYPlant > 2.549) THEN
    iQualityCode := 3;
    out_eta_vol := rLastValidOut;
    RETURN;
END_IF;
out_eta_vol := rYPlant;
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
    rShadowRmseRatio := SQRT(rEwmaResidSq) / 0.011939763294086555;
    IF (udShadowCount >= 20) AND (rShadowRmseRatio > 2.2) THEN
        xShadowStructWarn := TRUE;
        iQualityCode := 7;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
