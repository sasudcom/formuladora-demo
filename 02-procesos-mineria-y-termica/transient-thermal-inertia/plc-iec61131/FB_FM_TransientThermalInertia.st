(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_TransientThermalInertia     *)
(* Caso: transient_thermal_inertia | SHA-256 Expediente: 0867f18cabab5f20a4140721... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_TransientThermalInertia
VAR_INPUT
    in_x1 : LREAL := 296.3139041318486; (* [K] Rango validado: [291.41, 300.59] *)
    in_x2 : LREAL := 6149.059860415376; (* [W] Rango validado: [602.144, 16710.9] *)
    in_x3 : LREAL := 199.9306516810751; (* [W/K] Rango validado: [194.656, 204.212] *)
    rDtScan_s : LREAL := 5.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 331.5784526365835; (* [K] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_y : LREAL := 331.5784526365835; (* [K] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 331.5784526365835;
    rState_zoh_x2_lpf : LREAL := 0.0;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    rAlphaZoh : LREAL := 0.0;
    si_x1_raw : LREAL := 0.0;
    si_x2_raw : LREAL := 0.0;
    si_x3_raw : LREAL := 0.0;
    xPrevInit : BOOL := FALSE;
    si_dyn_x2_lpf : LREAL := 0.0;
    rPrevState_zoh_x2_lpf : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_den_2 : LREAL := 0.0;
    g_ex_3 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 331.5784526365835;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDomainFault := FALSE;
IF (in_x1 <> in_x1) OR (ABS(in_x1) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_x2 <> in_x2) OR (ABS(in_x2) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_x3 <> in_x3) OR (ABS(in_x3) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (rDtScan_s <> rDtScan_s) OR (rDtScan_s <= 0.0) OR (rDtScan_s > 1.0E9) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_x1 < 291.41) OR (in_x1 > 300.59)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_x2 < 602.1438164172691) OR (in_x2 > 16710.88280775835)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_x3 < 194.6557200393805) OR (in_x3 > 204.2117183626023)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_y := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_y := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_x1_raw := (in_x1 * 1.0) + 0.0;
    si_x2_raw := (in_x2 * 1.0) + 0.0;
    si_x3_raw := (in_x3 * 1.0) + 0.0;

    (* 4. Actualización causal O(1) de anillos circulares FIFO y estados dinámicos ZOH *)
    xPrevInit := xInitialized;
    rPrevState_zoh_x2_lpf := rState_zoh_x2_lpf;
    IF NOT xDomainFault THEN
    IF (NOT xInitialized) OR xReset THEN
        rState_zoh_x2_lpf := si_x2_raw;
        si_dyn_x2_lpf := rState_zoh_x2_lpf;
        xInitialized := TRUE;
    ELSE
        rAlphaZoh := EXP(-rDtScan_s / 84.0);
        rState_zoh_x2_lpf := ((1.0 - rAlphaZoh) * si_x2_raw) + (rAlphaZoh * rState_zoh_x2_lpf);
        si_dyn_x2_lpf := rState_zoh_x2_lpf;
    END_IF;
    END_IF;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_den_1 := si_x3_raw;
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    t_ssa_0 := ((1.0) / g_den_1);
    g_den_2 := si_x1_raw;
    IF (g_den_2 <> g_den_2) OR (ABS(g_den_2) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_2 := 1.0; END_IF;
    g_ex_3 := (((-(((0.0013221198637112476 * t_ssa_0) * si_x2_raw)))) / g_den_2);
    IF (g_ex_3 <> g_ex_3) OR (ABS(g_ex_3) > 80.0) THEN xDomainFault := TRUE; g_ex_3 := 0.0; END_IF;
    y_si_out := ((t_ssa_0 * si_dyn_x2_lpf) + (si_x1_raw * EXP(g_ex_3)));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 738.1043610415882) THEN
            rLastValidOut := rOutCandidate;
            out_y := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            xInitialized := xPrevInit;
            rState_zoh_x2_lpf := rPrevState_zoh_x2_lpf;
            iQualityCode := 3;
            xValid := FALSE;
            out_y := rLastValidOut;
        END_IF;
    ELSE
        xInitialized := xPrevInit;
        rState_zoh_x2_lpf := rPrevState_zoh_x2_lpf;
        iQualityCode := 3;
        xValid := FALSE;
        out_y := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
