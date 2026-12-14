Attribute VB_Name = "ModFrm_ConcreteStrengthUci165"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_ConcreteStrengthUci165) | UDF: Formuladora_ConcreteStrengthUci165 | Caso: concrete_strength_uci165 | SHA-256: aec8bf8755088445bbb8dc8d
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

Public Function Formuladora_ConcreteStrengthUci165(ByVal in_Age As Double, ByVal in_Cement As Double, ByVal in_Fly_Ash As Double, ByVal in_Slag As Double, ByVal in_Water As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Age_raw As Double
    Dim si_Cement_raw As Double
    Dim si_Fly_Ash_raw As Double
    Dim si_Slag_raw As Double
    Dim si_Water_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_Age_raw = (in_Age * 86400.0) + 0
    si_Cement_raw = (in_Cement * 1.0) + 0
    si_Fly_Ash_raw = (in_Fly_Ash * 1.0) + 0
    si_Slag_raw = (in_Slag * 1.0) + 0
    si_Water_raw = (in_Water * 1.0) + 0
    y_si_out = ((175803175.88757226 * (1.0 - FrmExpClip((-((1.1579294839941203 * Sqr(((si_Age_raw) / (2419200.0))))))))) * FrmExpClip((((-((2.323077391679051 * si_Water_raw)))) / (((si_Cement_raw + (0.5852999193875796 * si_Fly_Ash_raw)) + (0.7642292806443151 * si_Slag_raw))))))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < 0) Or (out_plant > 82750000.0) Then GoTo DomainFault
    Formuladora_ConcreteStrengthUci165 = out_plant
    Exit Function
DomainFault:
    Formuladora_ConcreteStrengthUci165 = CVErr(2042) ' #N/A
End Function
