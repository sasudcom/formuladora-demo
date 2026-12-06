(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_GasTurbineCoKinetics        *)
(* Caso: gas_turbine_co_kinetics | SHA-256 Expediente: 160f60ef9d91d1a9c7eb36d3... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_GasTurbineCoKinetics
VAR_INPUT
    in_AP : LREAL := 1012.4; (* [mbar] Rango validado: [985.366, 1034.68] *)
    in_AT : LREAL := 17.738999999999976; (* [degC] Rango validado: [-0.0565415, 35.2754] *)
    in_TAT : LREAL := 549.9; (* [degC] Rango validado: [512.068, 550.992] *)
    in_TEY : LREAL := 133.77; (* [MWh] Rango validado: [99.4256, 175.354] *)
    in_TIT : LREAL := 1088.1; (* [degC] Rango validado: [999.8, 1101.8] *)
    rDtScan_s : LREAL := 3600.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 1.5242; (* [mg/m3] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_CO : LREAL := 1.5242; (* [mg/m3] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 1.5242;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_AP_raw : LREAL := 0.0;
    si_AT_raw : LREAL := 0.0;
    si_TAT_raw : LREAL := 0.0;
    si_TEY_raw : LREAL := 0.0;
    si_TIT_raw : LREAL := 0.0;
    g_sq_1 : LREAL := 0.0;
    g_den_2 : LREAL := 0.0;
    g_sq_3 : LREAL := 0.0;
    g_sq_4 : LREAL := 0.0;
    g_den_5 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 1.5242;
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
IF (in_TAT <> in_TAT) OR (ABS(in_TAT) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_TEY <> in_TEY) OR (ABS(in_TEY) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_TIT <> in_TIT) OR (ABS(in_TIT) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_AP < 985.3665) OR (in_AP > 1034.6835)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_AT < -0.05654149999999847) OR (in_AT > 35.27539149999998)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_TAT < 512.0684) OR (in_TAT > 550.9916000000001)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_TEY < 99.4256) OR (in_TEY > 175.35440000000003)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_TIT < 999.7999999999998) OR (in_TIT > 1101.7999999999997)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_CO := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_CO := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_AP_raw := (in_AP * 100.0) + 0.0;
    si_AT_raw := (in_AT * 1.0) + 273.15;
    si_TAT_raw := (in_TAT * 1.0) + 273.15;
    si_TEY_raw := (in_TEY * 3600000000.0) + 0.0;
    si_TIT_raw := (in_TIT * 1.0) + 273.15;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_sq_1 := (si_AP_raw * si_AP_raw);
    g_den_2 := si_TAT_raw;
    IF (g_den_2 <> g_den_2) OR (ABS(g_den_2) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_2 := 1.0; END_IF;
    g_sq_3 := (si_AT_raw * si_AT_raw);
    g_sq_4 := (si_TEY_raw * si_TEY_raw);
    g_den_5 := (((((g_sq_3 * g_sq_3) * (si_TAT_raw * si_TAT_raw * si_TAT_raw)) * (g_sq_4 * g_sq_4)) * (si_TIT_raw * si_TIT_raw * si_TIT_raw)) * 1.0521914554515456E+20);
    IF (g_den_5 <> g_den_5) OR (ABS(g_den_5) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_5 := 1.0; END_IF;
    y_si_out := (((-(((((((1.551389681211228E-05 * (g_sq_1 * g_sq_1)) * 7204048243.867874) * 557523050.4304639) * 5.379907015547487E+46) * 2525735250.1316247) * ((6.6740930757696155 + (((823.04 * ((((0.45131926392394656 * (si_TEY_raw * si_TEY_raw * si_TEY_raw))) / 1.1170717711390771E+35) - 6.2232915879157735))) / g_den_2)) - ((si_TEY_raw) / 481608000000.0)))))) / g_den_5);
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1.0E-06;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 264.61606245) THEN
            rLastValidOut := rOutCandidate;
            out_CO := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_CO := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_CO := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
