Attribute VB_Name = "ModFrm_FemWindFoundationMrT"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_FemWindFoundationMrT) | UDF: Formuladora_FemWindFoundationMrT | Caso: fem_wind_foundation_mr_t | SHA-256: 04cadd92bee01b8d1c23a845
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

Public Function Formuladora_FemWindFoundationMrT(ByVal in_Dbot As Double, ByVal in_Esoil As Double, ByVal in_H1 As Double, ByVal in_H2 As Double, ByVal in_N As Double, ByVal in_ecc As Double, ByVal in_gammaG As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Dbot_raw As Double
    Dim si_Esoil_raw As Double
    Dim si_H1_raw As Double
    Dim si_H2_raw As Double
    Dim si_N_raw As Double
    Dim si_ecc_raw As Double
    Dim si_gammaG_raw As Double
    Dim t_ssa_0 As Double
    Dim t_ssa_1 As Double
    Dim t_ssa_2 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_Dbot_raw = (in_Dbot * 1.0) + 0
    si_Esoil_raw = (in_Esoil * 1000000.0) + 0
    si_H1_raw = (in_H1 * 1.0) + 0
    si_H2_raw = (in_H2 * 1.0) + 0
    si_N_raw = (in_N * 1000.0) + 0
    si_ecc_raw = (in_ecc * 1.0) + 0
    si_gammaG_raw = (in_gammaG * 1.0) + 0
    t_ssa_0 = ((si_H2_raw) / (1.5))
    t_ssa_1 = ((si_ecc_raw) / (15.49095))
    t_ssa_2 = ((si_Dbot_raw) / (20.0))
    y_si_out = ((((((1845553.3944310723 * ((si_ecc_raw) ^ 3)) * ((Log(t_ssa_2)) ^ 2))) / ((((si_gammaG_raw) ^ 3) * 3717.3560202250324))) - ((1205779.3527644344 * t_ssa_2) * (((t_ssa_1 + (0.11633696136062667 * t_ssa_0)) + (t_ssa_1 * Log(((si_N_raw) / (2000000.0))))) - 0.20030613533775823))) - (((105208.24092424658 * t_ssa_1) * si_H1_raw) * (t_ssa_0 + ((si_Esoil_raw) / (70386850.0)))))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < -5366151.2957999995) Or (out_plant > 1251650.7555) Then GoTo DomainFault
    Formuladora_FemWindFoundationMrT = out_plant
    Exit Function
DomainFault:
    Formuladora_FemWindFoundationMrT = CVErr(2042) ' #N/A
End Function
