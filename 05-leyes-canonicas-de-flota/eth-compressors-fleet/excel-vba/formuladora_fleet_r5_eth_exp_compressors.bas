Attribute VB_Name = "ModFl_R5EthExpCompressors"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
' Modulo VBA Determinista de Flota (ModFl_R5EthExpCompressors) | UDF: FormuladoraFl_R5EthExpCompresso | Caso: r5_eth_exp_compressors | SHA-256: d90cb3bd006fdd8909a80b44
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

Public Function FormuladoraFl_R5EthExpCompresso(ByVal in_p_suc As Double, ByVal in_p_dis As Double, ByVal in_T_suc As Double, ByVal kappa_c_cl As Double) As Variant
    On Error GoTo DomainFault
    Dim si_p_suc_raw As Double
    Dim si_p_dis_raw As Double
    Dim si_T_suc_raw As Double
    Dim kp_si_c_cl As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (kappa_c_cl < 0.017944569442124934) Or (kappa_c_cl > 0.060459182206446145) Then GoTo DomainFault
    If (in_p_suc < 0.4726) Or (in_p_suc > 45.2266) Then GoTo DomainFault
    If (in_p_dis < 2.1003) Or (in_p_dis > 95.1423) Then GoTo DomainFault
    If (in_T_suc < 3.4499999999999886) Or (in_T_suc > 102.09000000000003) Then GoTo DomainFault
    si_p_suc_raw = (in_p_suc * 100000.0) + 0
    si_p_dis_raw = (in_p_dis * 100000.0) + 0
    si_T_suc_raw = (in_T_suc * 1.0) + 273.15
    kp_si_c_cl = kappa_c_cl
    If Not (si_p_dis_raw > si_p_suc_raw) Then GoTo DomainFault
    y_si_out = ((((0.6536106306603113 + (5.0249049856064166e-08 * si_p_suc_raw)) + (((0.30661166984680976 * si_T_suc_raw)) / (332.47999999999996))) - (5.0249049856064166e-08 * si_p_dis_raw)) - ((0.9602223005071211 * kp_si_c_cl) * (((si_p_dis_raw) / (si_p_suc_raw)) - 1.0)))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < -1.4922) Or (out_plant > 2.549) Then GoTo DomainFault
    FormuladoraFl_R5EthExpCompresso = out_plant
    Exit Function
DomainFault:
    FormuladoraFl_R5EthExpCompresso = CVErr(2042) ' #N/A
End Function
