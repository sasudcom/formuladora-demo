Attribute VB_Name = "ModFrm_KelmarshWindScada"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_KelmarshWindScada) | UDF: Formuladora_KelmarshWindScada | Caso: kelmarsh_wind_scada | SHA-256: 68e7b435dfe88bb8773f58e1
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

Public Function Formuladora_KelmarshWindScada(ByVal in_T_amb As Double, ByVal in_v_wind As Double) As Variant
    On Error GoTo DomainFault
    Dim si_T_amb_raw As Double
    Dim si_v_wind_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_T_amb < 0.9607250000000089) Or (in_T_amb > 35.82177500000002) Then GoTo DomainFault
    If (in_v_wind < 3.4401534000000003) Or (in_v_wind > 9.5598066) Then GoTo DomainFault
    si_T_amb_raw = (in_T_amb * 1.0) + 273.15
    si_v_wind_raw = (in_v_wind * 1.0) + 0
    y_si_out = ((3112891.7683530645 * FrmTanh40((((48.081555401696 * ((si_v_wind_raw) ^ 3))) / ((si_T_amb_raw * 234.37155758637496))))) - 35750.38624651086)
    out_plant = (y_si_out - 0) / 1000.0
    If (out_plant < 0) Or (out_plant > 11012.486869999999) Then GoTo DomainFault
    Formuladora_KelmarshWindScada = out_plant
    Exit Function
DomainFault:
    Formuladora_KelmarshWindScada = CVErr(2042) ' #N/A
End Function
