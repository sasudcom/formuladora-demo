Attribute VB_Name = "ModFrm_CentrifugalPumpPower"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_CentrifugalPumpPower) | UDF: Formuladora_CentrifugalPumpPower | Caso: centrifugal_pump_power | SHA-256: d0408d6dd1bfb7719aae2a43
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

Public Function Formuladora_CentrifugalPumpPower(ByVal in_D As Double, ByVal in_Q As Double, ByVal in_delta_p As Double, ByVal in_n As Double) As Variant
    On Error GoTo DomainFault
    Dim si_D_raw As Double
    Dim si_Q_raw As Double
    Dim si_delta_p_raw As Double
    Dim si_n_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_D_raw = (in_D * 1.0) + 0
    si_Q_raw = (in_Q * 1.0) + 0
    si_delta_p_raw = (in_delta_p * 1.0) + 0
    si_n_raw = (in_n * 1.0) + 0
    y_si_out = ((si_Q_raw * si_delta_p_raw) * (1.5310710834108923 - (((((si_Q_raw) ^ 3) * (((17.74543587775192 - (((118.33316719148597 * si_Q_raw)) / ((((si_D_raw) ^ 3) * si_n_raw))))) ^ 3))) / ((((si_D_raw) ^ 9) * ((si_n_raw) ^ 3))))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 460541791745.7853) Then GoTo DomainFault
    Formuladora_CentrifugalPumpPower = out_plant
    Exit Function
DomainFault:
    Formuladora_CentrifugalPumpPower = CVErr(2042) ' #N/A
End Function
