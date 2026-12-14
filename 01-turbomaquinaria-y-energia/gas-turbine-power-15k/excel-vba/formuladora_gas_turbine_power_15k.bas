Attribute VB_Name = "ModFrm_GasTurbinePower15k"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_GasTurbinePower15k) | UDF: Formuladora_GasTurbinePower15k | Caso: gas_turbine_power_15k | SHA-256: 7f9a3f1bd366ec8e16d76f26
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

Public Function Formuladora_GasTurbinePower15k(ByVal in_AP As Double, ByVal in_AT As Double, ByVal in_CDP As Double, ByVal in_TIT As Double) As Variant
    On Error GoTo DomainFault
    Dim si_AP_raw As Double
    Dim si_AT_raw As Double
    Dim si_CDP_raw As Double
    Dim si_TIT_raw As Double
    Dim t_ssa_0 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_AP < 985.3665) Or (in_AP > 1034.6835) Then GoTo DomainFault
    If (in_AT < -0.05654149999999847) Or (in_AT > 35.27539149999998) Then GoTo DomainFault
    If (in_CDP < 9.823344) Or (in_CDP > 15.133056) Then GoTo DomainFault
    If (in_TIT < 999.7999999999998) Or (in_TIT > 1101.7999999999997) Then GoTo DomainFault
    si_AP_raw = (in_AP * 100.0) + 0
    si_AT_raw = (in_AT * 1.0) + 273.15
    si_CDP_raw = (in_CDP * 100000.0) + 0
    si_TIT_raw = (in_TIT * 1.0) + 273.15
    t_ssa_0 = ((si_CDP_raw) / (si_AP_raw))
    y_si_out = ((656327.4070229642 * si_CDP_raw) * ((((107.2911723701762 * Sqr(t_ssa_0)) - (((14.301023197618314 * ((si_CDP_raw) ^ 2))) / (((si_AP_raw) ^ 2)))) * FrmExpClip((-(t_ssa_0)))) - ((((1.7654230868851406 * si_AT_raw) - si_TIT_raw)) / (si_TIT_raw))))
    out_plant = (y_si_out - 0) / 3600000000.0
    If (out_plant < 0) Or (out_plant > 546.8100000000001) Then GoTo DomainFault
    Formuladora_GasTurbinePower15k = out_plant
    Exit Function
DomainFault:
    Formuladora_GasTurbinePower15k = CVErr(2042) ' #N/A
End Function
