Attribute VB_Name = "ModFrm_FemWindFoundationMtT"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_FemWindFoundationMtT) | UDF: Formuladora_FemWindFoundationMtT | Caso: fem_wind_foundation_mt_t | SHA-256: 8f0b4d627c45a0d9328e3757
Option Explicit

Private Function FrmTanh40(ByVal z As Double) As Double
    Dim zc As Double
    If z > 40# Then
        zc = 40#
    ElseIf z < -40# Then
        zc = -40#
    Else
        zc = z
    End If
    FrmTanh40 = (Exp(2# * zc) - 1#) / (Exp(2# * zc) + 1#)
End Function

Private Function FrmExpClip(ByVal z As Double) As Double
    If z > 80# Then
        FrmExpClip = Exp(80#)
    ElseIf z < -80# Then
        FrmExpClip = Exp(-80#)
    Else
        FrmExpClip = Exp(z)
    End If
End Function

Public Function Formuladora_FemWindFoundationMtT(ByVal in_Dbot As Double, ByVal in_H1 As Double, ByVal in_H2 As Double, ByVal in_H3 As Double, ByVal in_N As Double, ByVal in_ecc As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Dbot_raw As Double
    Dim si_H1_raw As Double
    Dim si_H2_raw As Double
    Dim si_H3_raw As Double
    Dim si_N_raw As Double
    Dim si_ecc_raw As Double
    Dim t_ssa_0 As Double
    Dim t_ssa_1 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_Dbot_raw = (in_Dbot * 1.0) + 0
    si_H1_raw = (in_H1 * 1.0) + 0
    si_H2_raw = (in_H2 * 1.0) + 0
    si_H3_raw = (in_H3 * 1.0) + 0
    si_N_raw = (in_N * 1000.0) + 0
    si_ecc_raw = (in_ecc * 1.0) + 0
    t_ssa_0 = ((si_H2_raw) / (1.5))
    t_ssa_1 = ((si_ecc_raw) / (15.49095))
    y_si_out = (-(((80006.44905903235 * (1.0 + ((0.04300904590492849 * t_ssa_0) * ((si_H3_raw) ^ 2)))) * (((((si_N_raw * ((11.330905479045143 * t_ssa_1) - (4.84035172892411 * Sqr(t_ssa_1))))) / (2000000.0)) - 1.0) - (((1.090041314837985 * t_ssa_0) - (0.6857947647117145 * t_ssa_1)) * Log(((((t_ssa_0 * si_H1_raw) * ((si_Dbot_raw) ^ 2))) / (480.0))))))))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < -3273664.6582) Or (out_plant > 1201704.1831) Then GoTo DomainFault
    Formuladora_FemWindFoundationMtT = out_plant
    Exit Function
DomainFault:
    Formuladora_FemWindFoundationMtT = CVErr(2042) ' #N/A
End Function
