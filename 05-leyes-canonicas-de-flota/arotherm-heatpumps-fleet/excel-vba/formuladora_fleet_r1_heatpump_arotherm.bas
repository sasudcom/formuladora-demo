Attribute VB_Name = "ModFl_R1HeatpumpArotherm"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
' Modulo VBA Determinista de Flota (ModFl_R1HeatpumpArotherm) | UDF: FormuladoraFl_R1HeatpumpArother | Caso: r1_heatpump_arotherm | SHA-256: 36bd1194638bcea389ef70a3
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

Public Function FormuladoraFl_R1HeatpumpArother(ByVal in_Q_heat As Double, ByVal in_T_flow As Double, ByVal in_T_outside As Double, ByVal in_P_nom As Double, ByVal kappa_c_comp As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Q_heat_raw As Double
    Dim si_T_flow_raw As Double
    Dim si_T_outside_raw As Double
    Dim si_P_nom_raw As Double
    Dim kp_si_c_comp As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (kappa_c_comp < 0.1835307511264101) Or (kappa_c_comp > 0.4003501172390231) Then GoTo DomainFault
    If (in_Q_heat < 560.9) Or (in_Q_heat > 7279.0) Then GoTo DomainFault
    If (in_T_flow < 17.30000000000001) Or (in_T_flow > 54.18000000000001) Then GoTo DomainFault
    If (in_T_outside < -8.480000000000018) Or (in_T_outside > 19.180000000000007) Then GoTo DomainFault
    If (in_P_nom < 5000.0) Or (in_P_nom > 10000.0) Then GoTo DomainFault
    si_Q_heat_raw = (in_Q_heat * 1.0) + 0
    si_T_flow_raw = (in_T_flow * 1.0) + 273.15
    si_T_outside_raw = (in_T_outside * 1.0) + 273.15
    si_P_nom_raw = (in_P_nom * 1.0) + 0
    kp_si_c_comp = kappa_c_comp
    If Not (si_T_flow_raw > si_T_outside_raw) Then GoTo DomainFault
    y_si_out = (((0.020334989618151385 * si_P_nom_raw) + (((0.07428540840113035 * ((si_Q_heat_raw) ^ 2))) / (si_P_nom_raw))) + ((si_Q_heat_raw * kp_si_c_comp) * (((((si_T_flow_raw) / (si_T_outside_raw))) ^ (5.0)) - 1.0)))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 8120.422197271595) Then GoTo DomainFault
    FormuladoraFl_R1HeatpumpArother = out_plant
    Exit Function
DomainFault:
    FormuladoraFl_R1HeatpumpArother = CVErr(2042) ' #N/A
End Function
