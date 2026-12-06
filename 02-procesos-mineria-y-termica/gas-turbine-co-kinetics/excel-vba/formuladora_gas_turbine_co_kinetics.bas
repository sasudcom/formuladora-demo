Attribute VB_Name = "ModFrm_GasTurbineCoKinetics"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_GasTurbineCoKinetics) | UDF: Formuladora_GasTurbineCoKinetics | Caso: gas_turbine_co_kinetics | SHA-256: b88c2575ca5c1c048592a2ca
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

Public Function Formuladora_GasTurbineCoKinetics(ByVal in_AH As Double, ByVal in_TIT As Double) As Variant
    On Error GoTo DomainFault
    Dim si_AH_raw As Double
    Dim si_TIT_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_AH < 26.777040000000003) Or (in_AH > 100.2) Then GoTo DomainFault
    If (in_TIT < 999.7999999999998) Or (in_TIT > 1101.7999999999997) Then GoTo DomainFault
    si_AH_raw = (in_AH * 0.01) + 0
    si_TIT_raw = (in_TIT * 1.0) + 273.15
    y_si_out = (1.0070613101304819e-25 * FrmExpClip(((si_AH_raw + ((60139.7770038617) / (si_TIT_raw))) - 0.8226600000000001)))
    out_plant = (y_si_out - 0) / 1e-06
    If (out_plant < 0) Or (out_plant > 264.61606245) Then GoTo DomainFault
    Formuladora_GasTurbineCoKinetics = out_plant
    Exit Function
DomainFault:
    Formuladora_GasTurbineCoKinetics = CVErr(2042) ' #N/A
End Function
