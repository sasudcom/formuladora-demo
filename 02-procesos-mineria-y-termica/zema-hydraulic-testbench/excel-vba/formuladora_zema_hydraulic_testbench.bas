Attribute VB_Name = "ModFrm_ZemaHydraulicTestbench"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_ZemaHydraulicTestbench) | UDF: Formuladora_ZemaHydraulicTestbench | Caso: zema_hydraulic_testbench | SHA-256: 75cc9e58d6bcb861f9babe61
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

Public Function Formuladora_ZemaHydraulicTestbench(ByVal in_P_pump As Double, ByVal in_T_oil As Double) As Variant
    On Error GoTo DomainFault
    Dim si_P_pump_raw As Double
    Dim si_T_oil_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_P_pump < 140.9783665) Or (in_P_pump > 192.0205435) Then GoTo DomainFault
    If (in_T_oil < 34.90520200000003) Or (in_T_oil > 56.01899800000001) Then GoTo DomainFault
    si_P_pump_raw = (in_P_pump * 100000.0) + 0
    si_T_oil_raw = (in_T_oil * 1.0) + 273.15
    y_si_out = ((2389.94894432479 * ((((si_P_pump_raw) / (15349434.0))) ^ (0.8664402826858086))) - (1767.3426144900448 * Log(((si_T_oil_raw) / (318.87239999999997)))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 6944.414999999999) Then GoTo DomainFault
    Formuladora_ZemaHydraulicTestbench = out_plant
    Exit Function
DomainFault:
    Formuladora_ZemaHydraulicTestbench = CVErr(2042) ' #N/A
End Function
