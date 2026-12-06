Attribute VB_Name = "ModFrm_CombinedCyclePlant"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_CombinedCyclePlant) | UDF: Formuladora_CombinedCyclePlant | Caso: combined_cycle_plant | SHA-256: 3fb81f776221713fa23ba218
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

Public Function Formuladora_CombinedCyclePlant(ByVal in_AP As Double, ByVal in_AT As Double, ByVal in_RH As Double, ByVal in_V As Double) As Variant
    On Error GoTo DomainFault
    Dim si_AP_raw As Double
    Dim si_AT_raw As Double
    Dim si_RH_raw As Double
    Dim si_V_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_AP < 992.7081000000001) Or (in_AP > 1033.7019) Then GoTo DomainFault
    If (in_AT < 1.5036000000000023) Or (in_AT > 32.756399999999985) Then GoTo DomainFault
    If (in_RH < 28.096499999999995) Or (in_RH > 100.16) Then GoTo DomainFault
    If (in_V < 24.8111) Or (in_V > 80.7989) Then GoTo DomainFault
    si_AP_raw = (in_AP * 100.0) + 0
    si_AT_raw = (in_AT * 1.0) + 273.15
    si_RH_raw = (in_RH * 0.01) + 0
    si_V_raw = (in_V * 1333.22387415) + 0
    y_si_out = ((((((368174037156.4601) / (si_AT_raw)) + (4050.702392765829 * ((si_AT_raw) ^ 2))) - 1126369573.7102566) - (13418464.859216968 * si_RH_raw)) - (((21600529.779082198 * si_V_raw)) / (si_AP_raw)))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < 0) Or (out_plant > 873.26) Then GoTo DomainFault
    Formuladora_CombinedCyclePlant = out_plant
    Exit Function
DomainFault:
    Formuladora_CombinedCyclePlant = CVErr(2042) ' #N/A
End Function
