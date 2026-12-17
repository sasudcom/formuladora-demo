Attribute VB_Name = "ModFl_R4PenmanshielFull"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
' Modulo VBA Determinista de Flota (ModFl_R4PenmanshielFull) | UDF: FormuladoraFl_R4PenmanshielFull | Caso: r4_penmanshiel_full | SHA-256: 9b7de9bf9da3b5c91c96a906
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

Public Function FormuladoraFl_R4PenmanshielFull(ByVal in_v_wind As Double, ByVal in_T_amb As Double, ByVal kappa_c_2 As Double) As Variant
    On Error GoTo DomainFault
    Dim si_v_wind_raw As Double
    Dim si_T_amb_raw As Double
    Dim kp_si_c_2 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (kappa_c_2 < -0.5232309119167708) Or (kappa_c_2 > -0.4319101146449064) Then GoTo DomainFault
    If (in_v_wind < 3.5) Or (in_v_wind > 21.81) Then GoTo DomainFault
    If (in_T_amb < -2.990000000000009) Or (in_T_amb > 28.24000000000001) Then GoTo DomainFault
    si_v_wind_raw = (in_v_wind * 1.0) + 0
    si_T_amb_raw = (in_T_amb * 1.0) + 273.15
    kp_si_c_2 = kappa_c_2
    y_si_out = (2049999.9999999998 * (((FrmExpClip((((0.05276900204021813 + (((1550.7502461911204 * ((si_v_wind_raw) ^ 3))) / (2049999.9999999998)))) / ((kp_si_c_2 - Log(((si_T_amb_raw) / (288.15))))))) - 0.999540524718945)) ^ 2))
    out_plant = (y_si_out - 0) / 1000.0
    If (out_plant < 0) Or (out_plant > 5122.7402999999995) Then GoTo DomainFault
    FormuladoraFl_R4PenmanshielFull = out_plant
    Exit Function
DomainFault:
    FormuladoraFl_R4PenmanshielFull = CVErr(2042) ' #N/A
End Function
