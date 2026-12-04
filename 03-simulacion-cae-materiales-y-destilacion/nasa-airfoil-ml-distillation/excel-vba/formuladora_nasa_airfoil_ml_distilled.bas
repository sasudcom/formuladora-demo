Attribute VB_Name = "ModFrm_NasaAirfoilMlDistilled"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_NasaAirfoilMlDistilled) | UDF: Formuladora_NasaAirfoilMlDistilled | Caso: nasa_airfoil_ml_distilled | SHA-256: fe2eba06be826bcdbda06760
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

Public Function Formuladora_NasaAirfoilMlDistilled(ByVal in_U_inf As Double, ByVal in_alpha As Double, ByVal in_c As Double, ByVal in_delta_star As Double, ByVal in_f As Double) As Variant
    On Error GoTo DomainFault
    Dim si_U_inf_raw As Double
    Dim si_alpha_raw As Double
    Dim si_c_raw As Double
    Dim si_delta_star_raw As Double
    Dim si_f_raw As Double
    Dim t_ssa_0 As Double
    Dim t_ssa_1 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_U_inf_raw = (in_U_inf * 1.0) + 0
    si_alpha_raw = (in_alpha * 0.017453292519943295) + 0
    si_c_raw = (in_c * 1.0) + 0
    si_delta_star_raw = (in_delta_star * 1.0) + 0
    si_f_raw = (in_f * 1.0) + 0
    t_ssa_0 = ((si_c_raw) / (si_delta_star_raw))
    t_ssa_1 = Log((((si_c_raw * si_f_raw)) / (si_U_inf_raw)))
    y_si_out = ((((Sqr(t_ssa_0) + (((si_alpha_raw - 11.514418101607061)) ^ 2)) - ((t_ssa_1) ^ 2)) - (0.12506807404424666 * t_ssa_0)) - ((6.948060763284881 * si_alpha_raw) * (((t_ssa_1 + (2.135736953878609 * si_alpha_raw))) ^ 2)))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < -104555680.44843525) Or (out_plant > 140467894.4962294) Then GoTo DomainFault
    Formuladora_NasaAirfoilMlDistilled = out_plant
    Exit Function
DomainFault:
    Formuladora_NasaAirfoilMlDistilled = CVErr(2042) ' #N/A
End Function
