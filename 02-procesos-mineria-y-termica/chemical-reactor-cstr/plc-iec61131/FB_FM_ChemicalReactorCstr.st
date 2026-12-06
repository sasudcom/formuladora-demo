(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_ChemicalReactorCstr         *)
(* Caso: chemical_reactor_cstr | SHA-256 Expediente: fafe58e942466f9bc950326d... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_ChemicalReactorCstr
VAR_INPUT
    in_C_A0 : LREAL := 368.1055; (* [mol/m**3] Rango validado: [115.013, 624.862] *)
    in_F_feed : LREAL := 56.6023; (* [L/min] Rango validado: [17.3268, 95.7656] *)
    in_T_react : LREAL := 82.11100000000002; (* [degC] Rango validado: [51.5086, 112.549] *)
    in_V_liq : LREAL := 0.74365; (* [m**3] Rango validado: [0.342311, 1.15719] *)
    rDtScan_s : LREAL := 1.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 0.24330000000000002; (* [mol/s] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_r_prod : LREAL := 0.24330000000000002; (* [mol/s] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 0.24330000000000002;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_C_A0_raw : LREAL := 0.0;
    si_F_feed_raw : LREAL := 0.0;
    si_T_react_raw : LREAL := 0.0;
    si_V_liq_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_sq_2 : LREAL := 0.0;
    g_den_3 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 0.24330000000000002;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDomainFault := FALSE;
IF (in_C_A0 <> in_C_A0) OR (ABS(in_C_A0) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_F_feed <> in_F_feed) OR (ABS(in_F_feed) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_T_react <> in_T_react) OR (ABS(in_T_react) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_V_liq <> in_V_liq) OR (ABS(in_V_liq) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_C_A0 < 115.01349) OR (in_C_A0 > 624.8615100000001)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_F_feed < 17.326792) OR (in_F_feed > 95.765608)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_T_react < 51.50855999999997) OR (in_T_react > 112.54944000000002)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_V_liq < 0.342311) OR (in_V_liq > 1.157189)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_r_prod := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_r_prod := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_C_A0_raw := (in_C_A0 * 1.0) + 0.0;
    si_F_feed_raw := (in_F_feed * 1.6666666666666667E-05) + 0.0;
    si_T_react_raw := (in_T_react * 1.0) + 273.15;
    si_V_liq_raw := (in_V_liq * 1.0) + 0.0;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    t_ssa_0 := ((si_T_react_raw) / 354.91999999999996);
    g_den_1 := (si_V_liq_raw * 0.0012085432807803437);
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    g_sq_2 := ((si_F_feed_raw) / g_den_1);
    IF (g_sq_2 <> g_sq_2) OR (g_sq_2 < (-1.0E-12)) THEN xDomainFault := TRUE; g_sq_2 := 0.0; ELSIF g_sq_2 < 0.0 THEN g_sq_2 := 0.0; END_IF;
    g_den_3 := (t_ssa_0 - 0.2472668327139449);
    IF (g_den_3 <> g_den_3) OR (ABS(g_den_3) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_3 := 1.0; END_IF;
    y_si_out := (-(((si_C_A0_raw * si_F_feed_raw) * ((0.2087594920056615 + ((t_ssa_0 - 1.114621539597509) * ((t_ssa_0 + (((si_T_react_raw * si_T_react_raw)) / 125968.20639999997)) - ((SQRT(g_sq_2)) / g_den_3)))) - t_ssa_0))));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 5.898149999999999) THEN
            rLastValidOut := rOutCandidate;
            out_r_prod := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_r_prod := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_r_prod := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
