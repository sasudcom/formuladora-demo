Attribute VB_Name = "ModFrm_PipePressureDrop"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_PipePressureDrop) | UDF: Formuladora_PipePressureDrop | Caso: pipe_pressure_drop | SHA-256: db9f7970e351a0a4efe779fa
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

Public Function Formuladora_PipePressureDrop(ByVal in_D As Double, ByVal in_L As Double, ByVal in_Q As Double, ByVal in_epsilon As Double, ByVal in_mu As Double, ByVal in_rho As Double) As Variant
    On Error GoTo DomainFault
    Dim si_D_raw As Double
    Dim si_L_raw As Double
    Dim si_Q_raw As Double
    Dim si_epsilon_raw As Double
    Dim si_mu_raw As Double
    Dim si_rho_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_D < 0.08209265177519705) Or (in_D > 0.19931871516034605) Then GoTo DomainFault
    If (in_L < 59.883095170606936) Or (in_L > 236.8069262961379) Then GoTo DomainFault
    If (in_Q < 0.002360670473285864) Or (in_Q > 0.12406423807453913) Then GoTo DomainFault
    If (in_epsilon < 4.9634636555953295e-06) Or (in_epsilon > 0.0004016147304611585) Then GoTo DomainFault
    If (in_mu < 0.000526163018492251) Or (in_mu > 0.005362109186285448) Then GoTo DomainFault
    If (in_rho < 876.771217020281) Or (in_rho > 1065.906550807288) Then GoTo DomainFault
    si_D_raw = (in_D * 1.0) + 0
    si_L_raw = (in_L * 1.0) + 0
    si_Q_raw = (in_Q * 1.0) + 0
    si_epsilon_raw = (in_epsilon * 1.0) + 0
    si_mu_raw = (in_mu * 1.0) + 0
    si_rho_raw = (in_rho * 1.0) + 0
    y_si_out = (((-(((((38039.54416588743 * si_L_raw) * si_rho_raw) * ((si_Q_raw) ^ 2)) * 6.410297288664966e-05)))) / (((((((si_D_raw) ^ 5) * 148.35545264180564) * 0.0011934203675649105) * 969.19477147571) * ((((((0.03631118110850306 * si_epsilon_raw)) / (3.7035592937273e-05)) + (((0.03631118110850306 * si_mu_raw)) / (0.0017210391905492))) - 1.0) - (((0.03631118110850306 * si_Q_raw)) / (0.0345459168001793))))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 2022833.1232544922) Then GoTo DomainFault
    Formuladora_PipePressureDrop = out_plant
    Exit Function
DomainFault:
    Formuladora_PipePressureDrop = CVErr(2042) ' #N/A
End Function
