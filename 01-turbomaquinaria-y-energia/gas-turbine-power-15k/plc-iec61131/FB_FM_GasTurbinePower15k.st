(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_GasTurbinePower15k          *)
(* Caso: gas_turbine_power_15k | SHA-256 Expediente: 7f9a3f1bd366ec8e16d76f26... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_GasTurbinePower15k
VAR_INPUT
    in_AP : LREAL := 1012.4; (* [mbar] Rango validado: [985.366, 1034.68] *)
    in_AT : LREAL := 17.738999999999976; (* [degC] Rango validado: [-0.0565415, 35.2754] *)
    in_CDP : LREAL := 12.001; (* [bar] Rango validado: [9.82334, 15.1331] *)
    in_TIT : LREAL := 1088.1; (* [degC] Rango validado: [999.8, 1101.8] *)
    rDtScan_s : LREAL := 3600.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 133.77; (* [MWh] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_TEY : LREAL := 133.77; (* [MWh] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 133.77;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_AP_raw : LREAL := 0.0;
    si_AT_raw : LREAL := 0.0;
    si_CDP_raw : LREAL := 0.0;
    si_TIT_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_sq_2 : LREAL := 0.0;
    g_den_3 : LREAL := 0.0;
    g_ex_4 : LREAL := 0.0;
    g_den_5 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 133.77;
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
IF (in_CDP <> in_CDP) OR (ABS(in_CDP) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_TIT <> in_TIT) OR (ABS(in_TIT) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_AP < 985.3665) OR (in_AP > 1034.6835)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_AT < -0.05654149999999847) OR (in_AT > 35.27539149999998)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_CDP < 9.823344) OR (in_CDP > 15.133056)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_TIT < 999.7999999999998) OR (in_TIT > 1101.7999999999997)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_TEY := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_TEY := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_AP_raw := (in_AP * 100.0) + 0.0;
    si_AT_raw := (in_AT * 1.0) + 273.15;
    si_CDP_raw := (in_CDP * 100000.0) + 0.0;
    si_TIT_raw := (in_TIT * 1.0) + 273.15;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_den_1 := si_AP_raw;
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    t_ssa_0 := ((si_CDP_raw) / g_den_1);
    g_sq_2 := t_ssa_0;
    IF (g_sq_2 <> g_sq_2) OR (g_sq_2 < (-1.0E-12)) THEN xDomainFault := TRUE; g_sq_2 := 0.0; ELSIF g_sq_2 < 0.0 THEN g_sq_2 := 0.0; END_IF;
    g_den_3 := (si_AP_raw * si_AP_raw);
    IF (g_den_3 <> g_den_3) OR (ABS(g_den_3) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_3 := 1.0; END_IF;
    g_ex_4 := (-(t_ssa_0));
    IF (g_ex_4 <> g_ex_4) OR (ABS(g_ex_4) > 80.0) THEN xDomainFault := TRUE; g_ex_4 := 0.0; END_IF;
    g_den_5 := si_TIT_raw;
    IF (g_den_5 <> g_den_5) OR (ABS(g_den_5) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_5 := 1.0; END_IF;
    y_si_out := ((656327.4070229642 * si_CDP_raw) * ((((107.2911723701762 * SQRT(g_sq_2)) - (((14.301023197618314 * (si_CDP_raw * si_CDP_raw))) / g_den_3)) * EXP(g_ex_4)) - ((((1.7654230868851406 * si_AT_raw) - si_TIT_raw)) / g_den_5)));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 3600000000.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 546.8100000000001) THEN
            rLastValidOut := rOutCandidate;
            out_TEY := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_TEY := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_TEY := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
