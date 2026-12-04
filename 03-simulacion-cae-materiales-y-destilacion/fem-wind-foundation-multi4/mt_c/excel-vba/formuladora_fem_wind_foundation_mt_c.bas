Attribute VB_Name = "ModFrm_FemWindFoundationMtC"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_FemWindFoundationMtC) | UDF: Formuladora_FemWindFoundationMtC | Caso: fem_wind_foundation_mt_c | SHA-256: aa3dbeef963d17b25991d7a3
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

Public Function Formuladora_FemWindFoundationMtC(ByVal in_Dbot As Double, ByVal in_H1 As Double, ByVal in_H2 As Double, ByVal in_N As Double, ByVal in_ecc As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Dbot_raw As Double
    Dim si_H1_raw As Double
    Dim si_H2_raw As Double
    Dim si_N_raw As Double
    Dim si_ecc_raw As Double
    Dim t_ssa_0 As Double
    Dim t_ssa_1 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_Dbot_raw = (in_Dbot * 1.0) + 0
    si_H1_raw = (in_H1 * 1.0) + 0
    si_H2_raw = (in_H2 * 1.0) + 0
    si_N_raw = (in_N * 1000.0) + 0
    si_ecc_raw = (in_ecc * 1.0) + 0
    t_ssa_0 = ((si_H2_raw) / (1.5))
    t_ssa_1 = ((si_ecc_raw) / (15.49095))
    y_si_out = (((((683776.6348025294 * si_N_raw) * Sqr((t_ssa_0 + (((t_ssa_1 * si_Dbot_raw)) / (20.0))))) * (Sqr(t_ssa_1) + ((((0.08974422292576782 * Sqr(t_ssa_0)) * ((si_H1_raw) ^ 2))) / (1.44))))) / (2000000.0))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < -1020301.5429) Or (out_plant > 4312757.6055) Then GoTo DomainFault
    Formuladora_FemWindFoundationMtC = out_plant
    Exit Function
DomainFault:
    Formuladora_FemWindFoundationMtC = CVErr(2042) ' #N/A
End Function
