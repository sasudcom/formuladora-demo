(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_CombinedCyclePlant          *)
(* Caso: combined_cycle_plant | SHA-256 Expediente: deba3fcec88a9625eee071f4... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_CombinedCyclePlant
VAR_INPUT
    in_AP : LREAL := 1013.45; (* [mbar] Rango validado: [992.708, 1033.7] *)
    in_AT : LREAL := 18.680000000000007; (* [degC] Rango validado: [1.5036, 32.7564] *)
    in_RH : LREAL := 76.95; (* [percent] Rango validado: [28.0965, 100.16] *)
    in_V : LREAL := 48.78; (* [cmHg] Rango validado: [24.8111, 80.7989] *)
    rDtScan_s : LREAL := 1.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 455.6; (* [MW] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_PE : LREAL := 455.6; (* [MW] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 455.6;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_AP_raw : LREAL := 0.0;
    si_AT_raw : LREAL := 0.0;
    si_RH_raw : LREAL := 0.0;
    si_V_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_den_2 : LREAL := 0.0;
    g_lg_3 : LREAL := 0.0;
    g_den_4 : LREAL := 0.0;
    g_ex_5 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    t_ssa_1 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 455.6;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDomainFault := FALSE;
IF (in_AP <> in_AP) OR (ABS(in_AP) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_AT <> in_AT) OR (ABS(in_AT) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_RH <> in_RH) OR (ABS(in_RH) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_V <> in_V) OR (ABS(in_V) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_AP < 992.7081000000001) OR (in_AP > 1033.7019)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_AT < 1.5036000000000023) OR (in_AT > 32.756399999999985)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_RH < 28.096499999999995) OR (in_RH > 100.16)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_V < 24.8111) OR (in_V > 80.7989)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_PE := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_PE := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_AP_raw := (in_AP * 100.0) + 0.0;
    si_AT_raw := (in_AT * 1.0) + 273.15;
    si_RH_raw := (in_RH * 0.01) + 0.0;
    si_V_raw := (in_V * 1333.22387415) + 0.0;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    t_ssa_0 := ((si_V_raw) / 65221.311923418005);
    t_ssa_1 := ((si_AP_raw) / 101344.0);
    g_den_1 := (si_AP_raw * si_AP_raw);
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    g_den_2 := si_AT_raw;
    IF (g_den_2 <> g_den_2) OR (ABS(g_den_2) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_2 := 1.0; END_IF;
    g_lg_3 := t_ssa_1;
    IF (g_lg_3 <> g_lg_3) OR (g_lg_3 <= 1.0E-18) THEN xDomainFault := TRUE; g_lg_3 := 1.0; END_IF;
    g_den_4 := (0.15835622241564534 + t_ssa_0);
    IF (g_den_4 <> g_den_4) OR (ABS(g_den_4) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_4 := 1.0; END_IF;
    g_ex_5 := (((-(LN(g_lg_3)))) / g_den_4);
    IF (g_ex_5 <> g_ex_5) OR (ABS(g_ex_5) > 80.0) THEN xDomainFault := TRUE; g_ex_5 := 0.0; END_IF;
    y_si_out := (-((((2757249532.446358 * t_ssa_1) * ((((1.0 + (0.004451263053334224 * si_RH_raw)) + ((((0.005032775261013302 * t_ssa_0) * 10270606336.0)) / g_den_1)) - ((200.81275728849522) / g_den_2)) - (0.0016643840887087624 * si_AT_raw))) * EXP(g_ex_5))));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1000000.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 873.26) THEN
            rLastValidOut := rOutCandidate;
            out_PE := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_PE := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_PE := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
