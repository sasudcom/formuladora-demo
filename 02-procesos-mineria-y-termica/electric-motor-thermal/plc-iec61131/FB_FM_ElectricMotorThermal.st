(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_ElectricMotorThermal        *)
(* Caso: electric_motor_thermal | SHA-256 Expediente: 640dfd35b024595149033adc... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_ElectricMotorThermal
VAR_INPUT
    in_G_base : LREAL := 23.04877400818585; (* [W/K] Rango validado: [13.3088, 30.045] *)
    in_G_forced : LREAL := 17.49605347474186; (* [W/K] Rango validado: [8.84845, 24.0596] *)
    in_I : LREAL := 61.48695770379052; (* [A] Rango validado: [19.0632, 107.292] *)
    in_P_other : LREAL := 136.40066741657392; (* [W] Rango validado: [32.3918, 285] *)
    in_R_amb : LREAL := 0.23817393377946755; (* [ohm] Rango validado: [0.100579, 0.343439] *)
    in_T_amb : LREAL := 297.0503645885208; (* [K] Rango validado: [277.151, 316.627] *)
    in_alpha_R : LREAL := 0.0038829618156364; (* [1/K] Rango validado: [0.00376093, 0.00408973] *)
    in_v_air : LREAL := 2.132089612289244; (* [m/s] Rango validado: [0.376148, 6.12306] *)
    in_v_rated : LREAL := 3.3442527380718814; (* [m/s] Rango validado: [1.98594, 5.09963] *)
    rDtScan_s : LREAL := 1.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 328.2405129218611; (* [K] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_T_w : LREAL := 328.2405129218611; (* [K] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 328.2405129218611;
    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    si_G_base_raw : LREAL := 0.0;
    si_G_forced_raw : LREAL := 0.0;
    si_I_raw : LREAL := 0.0;
    si_P_other_raw : LREAL := 0.0;
    si_R_amb_raw : LREAL := 0.0;
    si_T_amb_raw : LREAL := 0.0;
    si_alpha_R_raw : LREAL := 0.0;
    si_v_air_raw : LREAL := 0.0;
    si_v_rated_raw : LREAL := 0.0;
    g_den_1 : LREAL := 0.0;
    g_rpb_2 : LREAL := 0.0;
    g_den_3 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    t_ssa_1 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 328.2405129218611;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDomainFault := FALSE;
IF (in_G_base <> in_G_base) OR (ABS(in_G_base) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_G_forced <> in_G_forced) OR (ABS(in_G_forced) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_I <> in_I) OR (ABS(in_I) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_P_other <> in_P_other) OR (ABS(in_P_other) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_R_amb <> in_R_amb) OR (ABS(in_R_amb) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_T_amb <> in_T_amb) OR (ABS(in_T_amb) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_alpha_R <> in_alpha_R) OR (ABS(in_alpha_R) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_v_air <> in_v_air) OR (ABS(in_v_air) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_v_rated <> in_v_rated) OR (ABS(in_v_rated) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_G_base < 13.30881152067624) OR (in_G_base > 30.044996917038)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_G_forced < 8.848452194757376) OR (in_G_forced > 24.05955601171358)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_I < 19.06315148535733) OR (in_I > 107.29233547232698)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_P_other < 32.39180208382084) OR (in_P_other > 284.99951169414066)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_R_amb < 0.10057918982051407) OR (in_R_amb > 0.3434387822325281)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_T_amb < 277.15114445122185) OR (in_T_amb > 316.62744287924494)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_alpha_R < 0.003760930764531976) OR (in_alpha_R > 0.004089731469531424)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_v_air < 0.376147988821371) OR (in_v_air > 6.1230628031716545)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_v_rated < 1.9859392952271244) OR (in_v_rated > 5.099629853816524)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_T_w := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_T_w := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_G_base_raw := (in_G_base * 1.0) + 0.0;
    si_G_forced_raw := (in_G_forced * 1.0) + 0.0;
    si_I_raw := (in_I * 1.0) + 0.0;
    si_P_other_raw := (in_P_other * 1.0) + 0.0;
    si_R_amb_raw := (in_R_amb * 1.0) + 0.0;
    si_T_amb_raw := (in_T_amb * 1.0) + 0.0;
    si_alpha_R_raw := (in_alpha_R * 1.0) + 0.0;
    si_v_air_raw := (in_v_air * 1.0) + 0.0;
    si_v_rated_raw := (in_v_rated * 1.0) + 0.0;
    xInitialized := TRUE;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    t_ssa_0 := (si_R_amb_raw * (si_I_raw * si_I_raw));
    g_den_1 := si_v_rated_raw;
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    g_rpb_2 := ((si_v_air_raw) / g_den_1);
    IF (g_rpb_2 <> g_rpb_2) OR (g_rpb_2 <= 1.0E-18) THEN xDomainFault := TRUE; g_rpb_2 := 1.0; END_IF;
    IF (ABS((0.7143305079728175) * LN(g_rpb_2)) > 80.0) THEN xDomainFault := TRUE; g_rpb_2 := 1.0; END_IF;
    g_den_3 := ((1.1032986092367452 * si_G_base_raw) + ((1.11206932807287 * si_G_forced_raw) * EXP((0.7143305079728175) * LN(g_rpb_2))));
    IF (g_den_3 <> g_den_3) OR (ABS(g_den_3) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_3 := 1.0; END_IF;
    t_ssa_1 := ((1.0) / g_den_3);
    y_si_out := (si_T_amb_raw + ((t_ssa_1 * (1.0 + (((2.238842774533931 * t_ssa_0) * t_ssa_1) * si_alpha_R_raw))) * (t_ssa_0 + (0.9890919449577233 * si_P_other_raw))));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 1161.50160759541) THEN
            rLastValidOut := rOutCandidate;
            out_T_w := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            iQualityCode := 3;
            xValid := FALSE;
            out_T_w := rLastValidOut;
        END_IF;
    ELSE
        iQualityCode := 3;
        xValid := FALSE;
        out_T_w := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
