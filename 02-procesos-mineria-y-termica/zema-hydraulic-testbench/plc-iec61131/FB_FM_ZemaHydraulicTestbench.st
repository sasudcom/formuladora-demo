(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_ZemaHydraulicTestbench      *)
(* Caso: zema_hydraulic_testbench | SHA-256 Expediente: 87321ea68afee7145b5ef9b1... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_ZemaHydraulicTestbench
VAR_INPUT
    in_P_pump : LREAL := 155.87503; (* [bar] Rango validado: [140.978, 192.021] *)
    in_Q_cool : LREAL := 10.15025; (* [L/min] Rango validado: [8.9998, 10.2288] *)
    rDtScan_s : LREAL := 1.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 2477.497; (* [W] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_P_elec : LREAL := 2477.497; (* [W] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 2477.497;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_P_pump_raw : LREAL := 0.0;
    si_Q_cool_raw : LREAL := 0.0;
    g_lg_1 : LREAL := 0.0;
    g_rpb_2 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    t_ssa_1 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 2477.497;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDomainFault := FALSE;
IF (in_P_pump <> in_P_pump) OR (ABS(in_P_pump) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_Q_cool <> in_Q_cool) OR (ABS(in_Q_cool) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_P_pump < 140.9783665) OR (in_P_pump > 192.0205435)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_Q_cool < 8.999801000000001) OR (in_Q_cool > 10.228798999999999)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_P_elec := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_P_elec := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_P_pump_raw := (in_P_pump * 100000.0) + 0.0;
    si_Q_cool_raw := (in_Q_cool * 1.6666666666666667E-05) + 0.0;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    t_ssa_0 := ((si_Q_cool_raw) / 0.00016092808333333336);
    g_lg_1 := t_ssa_0;
    IF (g_lg_1 <> g_lg_1) OR (g_lg_1 <= 1.0E-18) THEN xDomainFault := TRUE; g_lg_1 := 1.0; END_IF;
    t_ssa_1 := LN(g_lg_1);
    g_rpb_2 := ((si_P_pump_raw) / 15349434.0);
    IF (g_rpb_2 <> g_rpb_2) OR (g_rpb_2 <= 1.0E-18) THEN xDomainFault := TRUE; g_rpb_2 := 1.0; END_IF;
    IF (ABS((0.866431913571911) * LN(g_rpb_2)) > 80.0) THEN xDomainFault := TRUE; g_rpb_2 := 1.0; END_IF;
    y_si_out := (((2391.0172102391557 * EXP((0.866431913571911) * LN(g_rpb_2))) + (934.1618581321096 * t_ssa_1)) + ((2391.0172102391557 * t_ssa_0) * (t_ssa_1 * t_ssa_1)));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 6944.414999999999) THEN
            rLastValidOut := rOutCandidate;
            out_P_elec := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_P_elec := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_P_elec := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
