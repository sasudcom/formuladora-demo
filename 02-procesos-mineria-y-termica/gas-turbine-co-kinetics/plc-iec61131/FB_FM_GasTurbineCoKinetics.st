(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_GasTurbineCoKinetics        *)
(* Caso: gas_turbine_co_kinetics | SHA-256 Expediente: b88c2575ca5c1c048592a2ca... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_GasTurbineCoKinetics
VAR_INPUT
    in_AH : LREAL := 82.781; (* [percent] Rango validado: [26.777, 100.2] *)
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
    si_AH_raw : LREAL := 0.0;
    si_TIT_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_ex_2 : LREAL := 0.0;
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
IF (in_AH <> in_AH) OR (ABS(in_AH) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_TIT <> in_TIT) OR (ABS(in_TIT) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_AH < 26.777040000000003) OR (in_AH > 100.2)) THEN xOutOfRange := TRUE; END_IF;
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
    si_AH_raw := (in_AH * 0.01) + 0.0;
    si_TIT_raw := (in_TIT * 1.0) + 273.15;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_den_1 := si_TIT_raw;
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    g_ex_2 := ((si_AH_raw + ((60139.7770038617) / g_den_1)) - 0.8226600000000001);
    IF (g_ex_2 <> g_ex_2) OR (ABS(g_ex_2) > 80.0) THEN xDomainFault := TRUE; g_ex_2 := 0.0; END_IF;
    y_si_out := (1.0070613101304819E-25 * EXP(g_ex_2));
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
