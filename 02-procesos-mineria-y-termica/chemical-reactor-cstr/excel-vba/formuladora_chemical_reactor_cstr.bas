Attribute VB_Name = "ModFrm_ChemicalReactorCstr"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_ChemicalReactorCstr) | UDF: Formuladora_ChemicalReactorCstr | Caso: chemical_reactor_cstr | SHA-256: 875825512a55093ef1716d8b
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

Public Function Formuladora_ChemicalReactorCstr(ByVal in_C_A0 As Double, ByVal in_F_feed As Double, ByVal in_T_react As Double, ByVal in_V_liq As Double) As Variant
    On Error GoTo DomainFault
    Dim si_C_A0_raw As Double
    Dim si_F_feed_raw As Double
    Dim si_T_react_raw As Double
    Dim si_V_liq_raw As Double
    Dim t_ssa_0 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_C_A0 < 115.01349) Or (in_C_A0 > 624.8615100000001) Then GoTo DomainFault
    If (in_F_feed < 17.326792) Or (in_F_feed > 95.765608) Then GoTo DomainFault
    If (in_T_react < 51.50855999999997) Or (in_T_react > 112.54944000000002) Then GoTo DomainFault
    If (in_V_liq < 0.342311) Or (in_V_liq > 1.157189) Then GoTo DomainFault
    si_C_A0_raw = (in_C_A0 * 1.0) + 0
    si_F_feed_raw = (in_F_feed * 1.6666666666666667e-05) + 0
    si_T_react_raw = (in_T_react * 1.0) + 273.15
    si_V_liq_raw = (in_V_liq * 1.0) + 0
    t_ssa_0 = ((si_T_react_raw) / (354.91999999999996))
    y_si_out = (-(((si_C_A0_raw * si_F_feed_raw) * ((0.2087594920056615 + ((t_ssa_0 - 1.114621539597509) * ((t_ssa_0 + ((((si_T_react_raw) ^ 2)) / (125968.20639999997))) - ((Sqr(((si_F_feed_raw) / ((si_V_liq_raw * 0.0012085432807803437))))) / ((t_ssa_0 - 0.2472668327139449)))))) - t_ssa_0))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 5.898149999999999) Then GoTo DomainFault
    Formuladora_ChemicalReactorCstr = out_plant
    Exit Function
DomainFault:
    Formuladora_ChemicalReactorCstr = CVErr(2042) ' #N/A
End Function
