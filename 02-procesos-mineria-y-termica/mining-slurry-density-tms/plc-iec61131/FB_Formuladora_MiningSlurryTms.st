(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_Formuladora_MiningSlurryTms    *)
(* Caso: mining_slurry_tms | SHA-256 Expediente: e8b00d2e088d86d3349fcb81... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_Formuladora_MiningSlurryTms
VAR_INPUT
    in_Q_pulp : LREAL := 737.1815; (* [m3/h] Rango validado: [353.001, 1127.4] *)
    in_dP_exc : LREAL := 9.972145; (* [kPa] Rango validado: [4.5351, 18.8305] *)
    in_dP_fric : LREAL := 2.7605500000000003; (* [kPa] Rango validado: [0.564025, 7.55663] *)
    rDtScan_s : LREAL := 1.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 398.32574999999997; (* [t/h] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_TMS : LREAL := 398.32574999999997; (* [t/h] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 398.32574999999997;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_Q_pulp_raw : LREAL := 0.0;
    si_dP_exc_raw : LREAL := 0.0;
    si_dP_fric_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 398.32574999999997;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDomainFault := FALSE;
IF (in_Q_pulp <> in_Q_pulp) OR (ABS(in_Q_pulp) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_dP_exc <> in_dP_exc) OR (ABS(in_dP_exc) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_dP_fric <> in_dP_fric) OR (ABS(in_dP_fric) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_Q_pulp < 353.00081) OR (in_Q_pulp > 1127.40419)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_dP_exc < 4.5350988) OR (in_dP_exc > 18.8305212)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_dP_fric < 0.564025) OR (in_dP_fric > 7.556635)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_TMS := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_TMS := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_Q_pulp_raw := (in_Q_pulp * 0.0002777777777777778) + 0.0;
    si_dP_exc_raw := (in_dP_exc * 1000.0) + 0.0;
    si_dP_fric_raw := (in_dP_fric * 1000.0) + 0.0;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_den_1 := si_dP_exc_raw;
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    y_si_out := (((0.0649109093420207 * si_Q_pulp_raw) * si_dP_exc_raw) * ABS((((si_dP_exc_raw - (0.3383334553898627 * si_dP_fric_raw))) / g_den_1)));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 0.2777777777777778;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 6408.557999999999) THEN
            rLastValidOut := rOutCandidate;
            out_TMS := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_TMS := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_TMS := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
