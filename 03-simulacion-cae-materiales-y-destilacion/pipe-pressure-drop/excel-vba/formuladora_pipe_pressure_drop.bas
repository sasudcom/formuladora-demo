Attribute VB_Name = "ModFrm_PipePressureDrop"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_PipePressureDrop) | UDF: Formuladora_PipePressureDrop | Caso: pipe_pressure_drop | SHA-256: e0ca27a7c428cfb89ccce786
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

    si_D_raw = (in_D * 1.0) + 0
    si_L_raw = (in_L * 1.0) + 0
    si_Q_raw = (in_Q * 1.0) + 0
    si_epsilon_raw = (in_epsilon * 1.0) + 0
    si_mu_raw = (in_mu * 1.0) + 0
    si_rho_raw = (in_rho * 1.0) + 0
    y_si_out = (((((1.3578468268803285 * si_L_raw) * si_rho_raw) * ((si_Q_raw) ^ 2))) / ((((si_D_raw) ^ 5) * ((Log(((4.4001078547774295 * (((((si_D_raw * si_mu_raw)) / ((si_Q_raw * si_rho_raw)))) ^ (0.9824140205184129))) + (0.19854280883643977 * ((((si_epsilon_raw) / (si_D_raw))) ^ (1.0978774702409912)))))) ^ 2))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 338374191757.7281) Then GoTo DomainFault
    Formuladora_PipePressureDrop = out_plant
    Exit Function
DomainFault:
    Formuladora_PipePressureDrop = CVErr(2042) ' #N/A
End Function
