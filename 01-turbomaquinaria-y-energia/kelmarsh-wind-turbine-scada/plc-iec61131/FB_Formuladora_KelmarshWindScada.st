(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_Formuladora_KelmarshWindScada  *)
(* Caso: kelmarsh_wind_scada | SHA-256 Expediente: 68e7b435dfe88bb8773f58e1... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_Formuladora_KelmarshWindScada
VAR_INPUT
    in_T_amb : LREAL := 12.632499999999993; (* [degC] Rango validado: [0.960725, 35.8218] *)
    in_v_wind : LREAL := 6.23305; (* [m/s] Rango validado: [3.44015, 9.55981] *)
    rDtScan_s : LREAL := 600.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 494.45598000000007; (* [kW] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_P_act : LREAL := 494.45598000000007; (* [kW] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 494.45598000000007;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_T_amb_raw : LREAL := 0.0;
    si_v_wind_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_th_2 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 494.45598000000007;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDomainFault := FALSE;
IF (in_T_amb <> in_T_amb) OR (ABS(in_T_amb) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_v_wind <> in_v_wind) OR (ABS(in_v_wind) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_T_amb < 0.9607250000000089) OR (in_T_amb > 35.82177500000002)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_v_wind < 3.4401534000000003) OR (in_v_wind > 9.5598066)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_P_act := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_P_act := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_T_amb_raw := (in_T_amb * 1.0) + 273.15;
    si_v_wind_raw := (in_v_wind * 1.0) + 0.0;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_den_1 := (si_T_amb_raw * 234.37155758637496);
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    g_th_2 := (((48.081555401696 * (si_v_wind_raw * si_v_wind_raw * si_v_wind_raw))) / g_den_1);
    IF (g_th_2 <> g_th_2) THEN xDomainFault := TRUE; g_th_2 := 0.0; ELSIF g_th_2 > 40.0 THEN g_th_2 := 40.0; ELSIF g_th_2 < -40.0 THEN g_th_2 := -40.0; END_IF;
    y_si_out := ((3112891.7683530645 * ((EXP(2.0 * g_th_2) - 1.0) / (EXP(2.0 * g_th_2) + 1.0))) - 35750.38624651086);
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1000.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 11012.486869999999) THEN
            rLastValidOut := rOutCandidate;
            out_P_act := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_P_act := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_P_act := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
