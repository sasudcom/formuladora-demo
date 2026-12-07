Attribute VB_Name = "ModFrm_StodolaSteamTurbine"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_StodolaSteamTurbine) | UDF: Formuladora_StodolaSteamTurbine | Caso: stodola_steam_turbine | SHA-256: 4be902b4468c200802a88bdb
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

Public Function Formuladora_StodolaSteamTurbine(ByVal in_x1 As Double, ByVal in_x2 As Double, ByVal in_x3 As Double, ByVal in_x4 As Double) As Variant
    On Error GoTo DomainFault
    Dim si_x1_raw As Double
    Dim si_x2_raw As Double
    Dim si_x3_raw As Double
    Dim si_x4_raw As Double
    Dim t_ssa_0 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_x1 < 390042.0675817076) Or (in_x1 > 1604797.5371250636) Then GoTo DomainFault
    If (in_x2 < 43859.465990505) Or (in_x2 > 1265627.980593034) Then GoTo DomainFault
    If (in_x3 < 3.4013008931334827) Or (in_x3 > 14.103126292392597) Then GoTo DomainFault
    If (in_x4 < 0.000765892889315865) Or (in_x4 > 0.004528015847537235) Then GoTo DomainFault
    si_x1_raw = (in_x1 * 1.0) + 0
    si_x2_raw = (in_x2 * 1.0) + 0
    si_x3_raw = (in_x3 * 1.0) + 0
    si_x4_raw = (in_x4 * 1.0) + 0
    t_ssa_0 = ((si_x1_raw) / (si_x2_raw))
    y_si_out = (((si_x4_raw * Sqr(si_x1_raw)) * Sqr(si_x3_raw)) * (((((0.6810405703093613 * t_ssa_0) - 0.6569166186078248)) / ((t_ssa_0 - 0.9501245593975466))) - ((0.3088361791192223) / ((((((si_x1_raw) ^ 2)) / (((si_x2_raw) ^ 2))) - 0.27954503010590015)))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 69.86079166515063) Then GoTo DomainFault
    Formuladora_StodolaSteamTurbine = out_plant
    Exit Function
DomainFault:
    Formuladora_StodolaSteamTurbine = CVErr(2042) ' #N/A
End Function
