Attribute VB_Name = "ModFrm_ElectricMotorThermal"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_ElectricMotorThermal) | UDF: Formuladora_ElectricMotorThermal | Caso: electric_motor_thermal | SHA-256: 640dfd35b024595149033adc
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

Public Function Formuladora_ElectricMotorThermal(ByVal in_G_base As Double, ByVal in_G_forced As Double, ByVal in_I As Double, ByVal in_P_other As Double, ByVal in_R_amb As Double, ByVal in_T_amb As Double, ByVal in_alpha_R As Double, ByVal in_v_air As Double, ByVal in_v_rated As Double) As Variant
    On Error GoTo DomainFault
    Dim si_G_base_raw As Double
    Dim si_G_forced_raw As Double
    Dim si_I_raw As Double
    Dim si_P_other_raw As Double
    Dim si_R_amb_raw As Double
    Dim si_T_amb_raw As Double
    Dim si_alpha_R_raw As Double
    Dim si_v_air_raw As Double
    Dim si_v_rated_raw As Double
    Dim t_ssa_0 As Double
    Dim t_ssa_1 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_G_base < 13.30881152067624) Or (in_G_base > 30.044996917038) Then GoTo DomainFault
    If (in_G_forced < 8.848452194757376) Or (in_G_forced > 24.05955601171358) Then GoTo DomainFault
    If (in_I < 19.06315148535733) Or (in_I > 107.29233547232698) Then GoTo DomainFault
    If (in_P_other < 32.39180208382084) Or (in_P_other > 284.99951169414066) Then GoTo DomainFault
    If (in_R_amb < 0.10057918982051407) Or (in_R_amb > 0.3434387822325281) Then GoTo DomainFault
    If (in_T_amb < 277.15114445122185) Or (in_T_amb > 316.62744287924494) Then GoTo DomainFault
    If (in_alpha_R < 0.003760930764531976) Or (in_alpha_R > 0.004089731469531424) Then GoTo DomainFault
    If (in_v_air < 0.376147988821371) Or (in_v_air > 6.1230628031716545) Then GoTo DomainFault
    If (in_v_rated < 1.9859392952271244) Or (in_v_rated > 5.099629853816524) Then GoTo DomainFault
    si_G_base_raw = (in_G_base * 1.0) + 0
    si_G_forced_raw = (in_G_forced * 1.0) + 0
    si_I_raw = (in_I * 1.0) + 0
    si_P_other_raw = (in_P_other * 1.0) + 0
    si_R_amb_raw = (in_R_amb * 1.0) + 0
    si_T_amb_raw = (in_T_amb * 1.0) + 0
    si_alpha_R_raw = (in_alpha_R * 1.0) + 0
    si_v_air_raw = (in_v_air * 1.0) + 0
    si_v_rated_raw = (in_v_rated * 1.0) + 0
    t_ssa_0 = (si_R_amb_raw * ((si_I_raw) ^ 2))
    t_ssa_1 = ((1.0) / (((1.1032986092367452 * si_G_base_raw) + ((1.11206932807287 * si_G_forced_raw) * ((((si_v_air_raw) / (si_v_rated_raw))) ^ (0.7143305079728175))))))
    y_si_out = (si_T_amb_raw + ((t_ssa_1 * (1.0 + (((2.238842774533931 * t_ssa_0) * t_ssa_1) * si_alpha_R_raw))) * (t_ssa_0 + (0.9890919449577233 * si_P_other_raw))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 1161.50160759541) Then GoTo DomainFault
    Formuladora_ElectricMotorThermal = out_plant
    Exit Function
DomainFault:
    Formuladora_ElectricMotorThermal = CVErr(2042) ' #N/A
End Function
