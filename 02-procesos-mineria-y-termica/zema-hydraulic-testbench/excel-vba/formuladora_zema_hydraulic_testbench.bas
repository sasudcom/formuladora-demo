Attribute VB_Name = "ModFrm_ZemaHydraulicTestbench"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_ZemaHydraulicTestbench) | UDF: Formuladora_ZemaHydraulicTestbench | Caso: zema_hydraulic_testbench | SHA-256: e5d2b68d10e4d9cdb589d1b7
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

Public Function Formuladora_ZemaHydraulicTestbench(ByVal in_P_pump As Double, ByVal in_Q_cool As Double) As Variant
    On Error GoTo DomainFault
    Dim si_P_pump_raw As Double
    Dim si_Q_cool_raw As Double
    Dim t_ssa_0 As Double
    Dim t_ssa_1 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_P_pump < 140.9783665) Or (in_P_pump > 192.0205435) Then GoTo DomainFault
    If (in_Q_cool < 8.999801000000001) Or (in_Q_cool > 10.228798999999999) Then GoTo DomainFault
    si_P_pump_raw = (in_P_pump * 100000.0) + 0
    si_Q_cool_raw = (in_Q_cool * 1.6666666666666667e-05) + 0
    t_ssa_0 = ((si_Q_cool_raw) / (0.00016092808333333336))
    t_ssa_1 = Log(t_ssa_0)
    y_si_out = (((2391.0172102391557 * ((((si_P_pump_raw) / (15349434.0))) ^ (0.866431913571911))) + (934.1618581321096 * t_ssa_1)) + ((2391.0172102391557 * t_ssa_0) * ((t_ssa_1) ^ 2)))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 6944.414999999999) Then GoTo DomainFault
    Formuladora_ZemaHydraulicTestbench = out_plant
    Exit Function
DomainFault:
    Formuladora_ZemaHydraulicTestbench = CVErr(2042) ' #N/A
End Function
