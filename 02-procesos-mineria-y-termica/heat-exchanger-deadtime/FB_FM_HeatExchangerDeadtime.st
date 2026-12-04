(* ============================================================================ *)
(* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              *)
(* Bloque Funcional Determinista IEC 61131-3: FB_FM_HeatExchangerDeadtime       *)
(* Caso: heat_exchanger_deadtime | SHA-256 Expediente: a706eefe0a02cc7ad6cd9e7f... *)
(* Códigos de calidad (iQualityCode):                                           *)
(*   0 = OK                  1 = NAN_OR_INF_HOLD     2 = OUT_OF_RANGE_HOLD      *)
(*   3 = DOMAIN_GUARD_HOLD   4 = DT_MISMATCH_HOLD                               *)
(* ============================================================================ *)
FUNCTION_BLOCK FB_FM_HeatExchangerDeadtime
VAR_INPUT
    in_T_cold_in : LREAL := 24.657700000000006; (* [degC] Rango validado: [20.1187, 27.9085] *)
    in_T_hot_in : LREAL := 138.88285; (* [degC] Rango validado: [116.846, 158.879] *)
    in_m_dot_cold : LREAL := 6.7405349999999995; (* [kg/s] Rango validado: [5.17085, 8.43991] *)
    in_m_dot_hot : LREAL := 4.0609850000000005; (* [kg/s] Rango validado: [1.87058, 6.62816] *)
    rDtScan_s : LREAL := 10.0; (* [s] Periodo de ciclo de ejecucion *)
    xReset : BOOL := FALSE; (* Reinicio explícito de estados e historial *)
    rSafeDefault : LREAL := 1577.43065; (* [kW] Valor seguro de arranque *)
END_VAR
VAR_OUTPUT
    out_Q_duty : LREAL := 1577.43065; (* [kW] Salida estimada *)
    iQualityCode : INT := 0;
    xValid : BOOL := FALSE;
END_VAR
VAR
    xInitialized : BOOL := FALSE;
    rLastValidOut : LREAL := 1577.43065;
    aBuf_fifo_T_hot_in : ARRAY[0..7] OF LREAL;
    iHead_fifo_T_hot_in : INT := 0;
    iFillIdx : INT := 0;
    aBuf_fifo_m_dot_hot : ARRAY[0..6] OF LREAL;
    iHead_fifo_m_dot_hot : INT := 0;

    xInputNanInf : BOOL := FALSE;
    xOutOfRange : BOOL := FALSE;
    xDtMismatch : BOOL := FALSE;
    xDomainFault : BOOL := FALSE;
    iReadIdx : INT := 0;
    si_T_cold_in_raw : LREAL := 0.0;
    si_T_hot_in_raw : LREAL := 0.0;
    si_m_dot_cold_raw : LREAL := 0.0;
    si_m_dot_hot_raw : LREAL := 0.0;
    xPrevInit : BOOL := FALSE;
    si_T_hot_in : LREAL := 0.0;
    aPrevBuf_fifo_T_hot_in : ARRAY[0..7] OF LREAL;
    iPrevHead_fifo_T_hot_in : INT := 0;
    si_m_dot_hot : LREAL := 0.0;
    aPrevBuf_fifo_m_dot_hot : ARRAY[0..6] OF LREAL;
    iPrevHead_fifo_m_dot_hot : INT := 0;
    g_den_1 : LREAL := 0.0;
    g_den_2 : LREAL := 0.0;
    g_pw_3 : LREAL := 0.0;
    g_rpb_4 : LREAL := 0.0;
    g_lg_5 : LREAL := 0.0;
    g_pw_6 : LREAL := 0.0;
    g_den_7 : LREAL := 0.0;
    t_ssa_0 : LREAL := 0.0;
    t_ssa_1 : LREAL := 0.0;
    y_si_out : LREAL := 0.0;
    rOutCandidate : LREAL := 0.0;
END_VAR

(* 1. Saneamiento de valor seguro por defecto e inicialización / reset *)
IF (rSafeDefault <> rSafeDefault) OR (ABS(rSafeDefault) > 1.0E300) THEN
    rSafeDefault := 1577.43065;
END_IF;
IF (NOT xInitialized) OR xReset THEN
    rLastValidOut := rSafeDefault;
END_IF;

(* 2. Verificación IEEE-754 de finitud en entradas y rDtScan_s *)
xInputNanInf := FALSE;
xOutOfRange := FALSE;
xDtMismatch := FALSE;
xDomainFault := FALSE;
IF (in_T_cold_in <> in_T_cold_in) OR (ABS(in_T_cold_in) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_T_hot_in <> in_T_hot_in) OR (ABS(in_T_hot_in) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_m_dot_cold <> in_m_dot_cold) OR (ABS(in_m_dot_cold) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (in_m_dot_hot <> in_m_dot_hot) OR (ABS(in_m_dot_hot) > 1.0E300) THEN xInputNanInf := TRUE; END_IF;
IF (rDtScan_s <> rDtScan_s) OR (rDtScan_s <= 0.0) OR (rDtScan_s > 1.0E9) THEN xInputNanInf := TRUE; END_IF;
IF (NOT xInputNanInf) AND (ABS(rDtScan_s - 10.0) > 0.5) THEN xDtMismatch := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_T_cold_in < 20.118730000000024) OR (in_T_cold_in > 27.908470000000026)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_T_hot_in < 116.84590699999998) OR (in_T_hot_in > 158.87939300000002)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_m_dot_cold < 5.1708504) OR (in_m_dot_cold > 8.4399096)) THEN xOutOfRange := TRUE; END_IF;
IF (NOT xInputNanInf) AND ((in_m_dot_hot < 1.870577) OR (in_m_dot_hot > 6.628163000000001)) THEN xOutOfRange := TRUE; END_IF;

IF xInputNanInf THEN
    iQualityCode := 1;
    xValid := FALSE;
    out_Q_duty := rLastValidOut;
ELSIF xDtMismatch THEN
    iQualityCode := 4;
    xValid := FALSE;
    out_Q_duty := rLastValidOut;
ELSIF xOutOfRange THEN
    iQualityCode := 2;
    xValid := FALSE;
    out_Q_duty := rLastValidOut;
ELSE
    (* 3. Conversión exacta a unidades base del Sistema Internacional (SI) *)
    si_T_cold_in_raw := (in_T_cold_in * 1.0) + 273.15;
    si_T_hot_in_raw := (in_T_hot_in * 1.0) + 273.15;
    si_m_dot_cold_raw := (in_m_dot_cold * 1.0) + 0.0;
    si_m_dot_hot_raw := (in_m_dot_hot * 1.0) + 0.0;

    (* 4. Actualización causal O(1) de anillos circulares FIFO y estados dinámicos ZOH *)
    xPrevInit := xInitialized;
    aPrevBuf_fifo_T_hot_in := aBuf_fifo_T_hot_in;
    iPrevHead_fifo_T_hot_in := iHead_fifo_T_hot_in;
    aPrevBuf_fifo_m_dot_hot := aBuf_fifo_m_dot_hot;
    iPrevHead_fifo_m_dot_hot := iHead_fifo_m_dot_hot;
    IF NOT xDomainFault THEN
    IF (NOT xInitialized) OR xReset THEN
        FOR iFillIdx := 0 TO 7 DO
            aBuf_fifo_T_hot_in[iFillIdx] := si_T_hot_in_raw;
        END_FOR;
        iHead_fifo_T_hot_in := 0;
        si_T_hot_in := si_T_hot_in_raw;
        FOR iFillIdx := 0 TO 6 DO
            aBuf_fifo_m_dot_hot[iFillIdx] := si_m_dot_hot_raw;
        END_FOR;
        iHead_fifo_m_dot_hot := 0;
        si_m_dot_hot := si_m_dot_hot_raw;
        xInitialized := TRUE;
    ELSE
        iHead_fifo_T_hot_in := (iHead_fifo_T_hot_in + 1) MOD 8;
        aBuf_fifo_T_hot_in[iHead_fifo_T_hot_in] := si_T_hot_in_raw;
        iReadIdx := (iHead_fifo_T_hot_in + 1) MOD 8;
        si_T_hot_in := aBuf_fifo_T_hot_in[iReadIdx];
        iHead_fifo_m_dot_hot := (iHead_fifo_m_dot_hot + 1) MOD 7;
        aBuf_fifo_m_dot_hot[iHead_fifo_m_dot_hot] := si_m_dot_hot_raw;
        iReadIdx := (iHead_fifo_m_dot_hot + 1) MOD 7;
        si_m_dot_hot := aBuf_fifo_m_dot_hot[iReadIdx];
    END_IF;
    END_IF;

    (* 5. Evaluación SSA con guardas de dominio matemático *)
    g_den_1 := si_T_cold_in_raw;
    IF (g_den_1 <> g_den_1) OR (ABS(g_den_1) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_1 := 1.0; END_IF;
    t_ssa_0 := ((si_T_hot_in) / g_den_1);
    g_den_2 := si_m_dot_cold_raw;
    IF (g_den_2 <> g_den_2) OR (ABS(g_den_2) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_2 := 1.0; END_IF;
    g_pw_3 := ((((0.11147205913580488 * si_m_dot_hot)) / g_den_2) - t_ssa_0);
    t_ssa_1 := (g_pw_3 * g_pw_3 * g_pw_3);
    g_rpb_4 := (-(t_ssa_1));
    IF (g_rpb_4 <> g_rpb_4) OR (g_rpb_4 <= 1.0E-18) THEN xDomainFault := TRUE; g_rpb_4 := 1.0; END_IF;
    IF (ABS((3.499232943007683) * LN(g_rpb_4)) > 80.0) THEN xDomainFault := TRUE; g_rpb_4 := 1.0; END_IF;
    g_lg_5 := (0.6996030236036497 * t_ssa_0);
    IF (g_lg_5 <> g_lg_5) OR (g_lg_5 <= 1.0E-18) THEN xDomainFault := TRUE; g_lg_5 := 1.0; END_IF;
    g_pw_6 := LN(g_lg_5);
    g_den_7 := (si_T_cold_in_raw * si_T_cold_in_raw);
    IF (g_den_7 <> g_den_7) OR (ABS(g_den_7) <= 1.0E-15) THEN xDomainFault := TRUE; g_den_7 := 1.0; END_IF;
    y_si_out := (-(((169914.84463113788 * si_m_dot_hot) * (t_ssa_1 + (((((0.5813757458196381 * (si_T_hot_in * si_T_hot_in)) * EXP((3.499232943007683) * LN(g_rpb_4))) * (g_pw_6 * g_pw_6))) / g_den_7)))));
    IF (NOT xDomainFault) AND (y_si_out = y_si_out) AND (ABS(y_si_out) < 1.0E300) THEN
        rOutCandidate := (y_si_out - 0.0) / 1000.0;
        IF (rOutCandidate = rOutCandidate) AND (ABS(rOutCandidate) < 1.0E300) AND (rOutCandidate >= 0.0) AND (rOutCandidate <= 12120.2175) THEN
            rLastValidOut := rOutCandidate;
            out_Q_duty := rOutCandidate;
            iQualityCode := 0;
            xValid := TRUE;
        ELSE
            xInitialized := xPrevInit;
            aBuf_fifo_T_hot_in := aPrevBuf_fifo_T_hot_in;
            iHead_fifo_T_hot_in := iPrevHead_fifo_T_hot_in;
            aBuf_fifo_m_dot_hot := aPrevBuf_fifo_m_dot_hot;
            iHead_fifo_m_dot_hot := iPrevHead_fifo_m_dot_hot;
            iQualityCode := 3;
            xValid := FALSE;
            out_Q_duty := rLastValidOut;
        END_IF;
    ELSE
        xInitialized := xPrevInit;
        aBuf_fifo_T_hot_in := aPrevBuf_fifo_T_hot_in;
        iHead_fifo_T_hot_in := iPrevHead_fifo_T_hot_in;
        aBuf_fifo_m_dot_hot := aPrevBuf_fifo_m_dot_hot;
        iHead_fifo_m_dot_hot := iPrevHead_fifo_m_dot_hot;
        iQualityCode := 3;
        xValid := FALSE;
        out_Q_duty := rLastValidOut;
    END_IF;
END_IF;
END_FUNCTION_BLOCK
