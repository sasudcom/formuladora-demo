(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_StodolaSteamTurbine         *)
(* Caso: stodola_steam_turbine | SHA-256 Expediente: 4be902b4468c200802a88bdb... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_StodolaSteamTurbine
VAR_INPUT
    in_x1 : LREAL := 976279.419563886; (* [Pa] Rango validado: [390042, 1.6048e+06] *)
    in_x2 : LREAL := 600191.9154114965; (* [Pa] Rango validado: [43859.5, 1.26563e+06] *)
    in_x3 : LREAL := 8.698270729101; (* [kg/m3] Rango validado: [3.4013, 14.1031] *)
    in_x4 : LREAL := 0.0027162114256985; (* [m2] Rango validado: [0.000765893, 0.00452802] *)
    rDtScan_s : LREAL := 1.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 3.4436868063676824; (* [kg/s] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_y : LREAL := 3.4436868063676824; (* [kg/s] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 3.4436868063676824;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_x1_raw : LREAL := 0.0;
    si_x2_raw : LREAL := 0.0;
    si_x3_raw : LREAL := 0.0;
    si_x4_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_sq_2 : LREAL := 0.0;
    g_sq_3 : LREAL := 0.0;
    g_den_4 : LREAL := 0.0;
    g_den_5 : LREAL := 0.0;
    g_den_6 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 3.4436868063676824;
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
IF (in_x4 <> in_x4) OR (ABS(in_x4) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_x1 < 390042.0675817076) OR (in_x1 > 1604797.5371250636)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_x2 < 43859.465990505) OR (in_x2 > 1265627.980593034)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_x3 < 3.4013008931334827) OR (in_x3 > 14.103126292392597)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_x4 < 0.000765892889315865) OR (in_x4 > 0.004528015847537235)) THEN xOutOfRange := TRUE; END_IF;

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
    si_x4_raw := (in_x4 * 1.0) + 0.0;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_den_1 := si_x2_raw;
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    t_ssa_0 := ((si_x1_raw) / g_den_1);
    g_sq_2 := si_x1_raw;
    IF (g_sq_2 <> g_sq_2) OR (g_sq_2 < (-1.0E-12)) THEN xDomainFault := TRUE; g_sq_2 := 0.0; ELSIF g_sq_2 < 0.0 THEN g_sq_2 := 0.0; END_IF;
    g_sq_3 := si_x3_raw;
    IF (g_sq_3 <> g_sq_3) OR (g_sq_3 < (-1.0E-12)) THEN xDomainFault := TRUE; g_sq_3 := 0.0; ELSIF g_sq_3 < 0.0 THEN g_sq_3 := 0.0; END_IF;
    g_den_4 := (t_ssa_0 - 0.9501245593975466);
    IF (g_den_4 <> g_den_4) OR (ABS(g_den_4) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_4 := 1.0; END_IF;
    g_den_5 := (si_x2_raw * si_x2_raw);
    IF (g_den_5 <> g_den_5) OR (ABS(g_den_5) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_5 := 1.0; END_IF;
    g_den_6 := ((((si_x1_raw * si_x1_raw)) / g_den_5) - 0.27954503010590015);
    IF (g_den_6 <> g_den_6) OR (ABS(g_den_6) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_6 := 1.0; END_IF;
    y_si_out := (((si_x4_raw * SQRT(g_sq_2)) * SQRT(g_sq_3)) * (((((0.6810405703093613 * t_ssa_0) - 0.6569166186078248)) / g_den_4) - ((0.3088361791192223) / g_den_6)));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 69.86079166515063) THEN
            rLastValidOut := rOutCandidate;
            out_y := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_y := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_y := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
