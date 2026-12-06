Attribute VB_Name = "ModFrm_GasTurbineCoKinetics"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_GasTurbineCoKinetics) | UDF: Formuladora_GasTurbineCoKinetics | Caso: gas_turbine_co_kinetics | SHA-256: 160f60ef9d91d1a9c7eb36d3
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

Public Function Formuladora_GasTurbineCoKinetics(ByVal in_AP As Double, ByVal in_AT As Double, ByVal in_TAT As Double, ByVal in_TEY As Double, ByVal in_TIT As Double) As Variant
    On Error GoTo DomainFault
    Dim si_AP_raw As Double
    Dim si_AT_raw As Double
    Dim si_TAT_raw As Double
    Dim si_TEY_raw As Double
    Dim si_TIT_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_AP < 985.3665) Or (in_AP > 1034.6835) Then GoTo DomainFault
    If (in_AT < -0.05654149999999847) Or (in_AT > 35.27539149999998) Then GoTo DomainFault
    If (in_TAT < 512.0684) Or (in_TAT > 550.9916000000001) Then GoTo DomainFault
    If (in_TEY < 99.4256) Or (in_TEY > 175.35440000000003) Then GoTo DomainFault
    If (in_TIT < 999.7999999999998) Or (in_TIT > 1101.7999999999997) Then GoTo DomainFault
    si_AP_raw = (in_AP * 100.0) + 0
    si_AT_raw = (in_AT * 1.0) + 273.15
    si_TAT_raw = (in_TAT * 1.0) + 273.15
    si_TEY_raw = (in_TEY * 3600000000.0) + 0
    si_TIT_raw = (in_TIT * 1.0) + 273.15
    y_si_out = (((-(((((((1.551389681211228e-05 * ((si_AP_raw) ^ 4)) * 7204048243.867874) * 557523050.4304639) * 5.379907015547487e+46) * 2525735250.1316247) * ((6.6740930757696155 + (((823.04 * ((((0.45131926392394656 * ((si_TEY_raw) ^ 3))) / (1.1170717711390771e+35)) - 6.2232915879157735))) / (si_TAT_raw))) - ((si_TEY_raw) / (481608000000.0))))))) / (((((((si_AT_raw) ^ 4) * ((si_TAT_raw) ^ 3)) * ((si_TEY_raw) ^ 4)) * ((si_TIT_raw) ^ 3)) * 1.0521914554515456e+20)))
    out_plant = (y_si_out - 0) / 1e-06
    If (out_plant < 0) Or (out_plant > 264.61606245) Then GoTo DomainFault
    Formuladora_GasTurbineCoKinetics = out_plant
    Exit Function
DomainFault:
    Formuladora_GasTurbineCoKinetics = CVErr(2042) ' #N/A
End Function
