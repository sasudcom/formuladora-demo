Attribute VB_Name = "ModFrm_FemWindFoundationMrC"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_FemWindFoundationMrC) | UDF: Formuladora_FemWindFoundationMrC | Caso: fem_wind_foundation_mr_c | SHA-256: a6d27baa1d1579e139e0e903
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

Public Function Formuladora_FemWindFoundationMrC(ByVal in_Dbot As Double, ByVal in_Esoil As Double, ByVal in_H1 As Double, ByVal in_N As Double, ByVal in_ecc As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Dbot_raw As Double
    Dim si_Esoil_raw As Double
    Dim si_H1_raw As Double
    Dim si_N_raw As Double
    Dim si_ecc_raw As Double
    Dim t_ssa_0 As Double
    Dim t_ssa_1 As Double
    Dim t_ssa_2 As Double
    Dim t_ssa_3 As Double
    Dim t_ssa_4 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_Dbot_raw = (in_Dbot * 1.0) + 0
    si_Esoil_raw = (in_Esoil * 1000000.0) + 0
    si_H1_raw = (in_H1 * 1.0) + 0
    si_N_raw = (in_N * 1000.0) + 0
    si_ecc_raw = (in_ecc * 1.0) + 0
    t_ssa_0 = ((si_Dbot_raw) / (20.0))
    t_ssa_1 = ((si_ecc_raw) / (15.49095))
    t_ssa_2 = (((((si_Dbot_raw) ^ 4) * (((t_ssa_0 + (0.1685456674398669 * t_ssa_1))) ^ 4))) / (160000.0))
    t_ssa_3 = (t_ssa_1 * ((((si_N_raw) / (2000000.0)) + (((0.10018521561894422 * ((si_N_raw) ^ 2))) / (4000000000000.0))) - (((0.18765971815816077 * si_Esoil_raw)) / (70386850.0))))
    t_ssa_4 = (t_ssa_3 + (0.04206567266386643 * t_ssa_2))
    y_si_out = (((1427564.0971400049 * t_ssa_3) + (60051.44401697947 * t_ssa_2)) - ((142071.95046135387 * t_ssa_4) * ((t_ssa_4 * Log(t_ssa_0)) + Log(((si_H1_raw) / (1.2))))))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < -1032343.2268) Or (out_plant > 7048034.742799999) Then GoTo DomainFault
    Formuladora_FemWindFoundationMrC = out_plant
    Exit Function
DomainFault:
    Formuladora_FemWindFoundationMrC = CVErr(2042) ' #N/A
End Function
