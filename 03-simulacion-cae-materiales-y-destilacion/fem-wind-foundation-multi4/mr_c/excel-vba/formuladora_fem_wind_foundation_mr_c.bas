Attribute VB_Name = "ModFrm_FemWindFoundationMrC"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_FemWindFoundationMrC) | UDF: Formuladora_FemWindFoundationMrC | Caso: fem_wind_foundation_mr_c | SHA-256: 6cce0cd49d212710b4f95785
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

Public Function Formuladora_FemWindFoundationMrC(ByVal in_Dbot As Double, ByVal in_Econc As Double, ByVal in_Esoil As Double, ByVal in_H1 As Double, ByVal in_N As Double, ByVal in_ecc As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Dbot_raw As Double
    Dim si_Econc_raw As Double
    Dim si_Esoil_raw As Double
    Dim si_H1_raw As Double
    Dim si_N_raw As Double
    Dim si_ecc_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_Dbot_raw = (in_Dbot * 1.0) + 0
    si_Econc_raw = (in_Econc * 1000000.0) + 0
    si_Esoil_raw = (in_Esoil * 1000000.0) + 0
    si_H1_raw = (in_H1 * 1.0) + 0
    si_N_raw = (in_N * 1000.0) + 0
    si_ecc_raw = (in_ecc * 1.0) + 0
    y_si_out = (((si_N_raw * ((((si_Dbot_raw) / (si_H1_raw))) ^ (0.11757524172561329))) * ((((si_Econc_raw) / (si_Esoil_raw))) ^ (0.07092112627413583))) * ((0.020859125773922464 + (0.02076684569380003 * si_ecc_raw)) + (3.922714386486344e-05 * ((si_ecc_raw) ^ 2))))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < -1032343.2268) Or (out_plant > 7048034.742799999) Then GoTo DomainFault
    Formuladora_FemWindFoundationMrC = out_plant
    Exit Function
DomainFault:
    Formuladora_FemWindFoundationMrC = CVErr(2042) ' #N/A
End Function
