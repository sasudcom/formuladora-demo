Attribute VB_Name = "ModFrm_GasTurbineCoKinetics"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_GasTurbineCoKinetics) | UDF: Formuladora_GasTurbineCoKinetics | Caso: gas_turbine_co_kinetics | SHA-256: 7ddfbb2fc5925baae3ab92bf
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

Public Function Formuladora_GasTurbineCoKinetics(ByVal in_TIT As Double) As Variant
    On Error GoTo DomainFault
    Dim si_TIT_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_TIT < 999.7999999999998) Or (in_TIT > 1101.7999999999997) Then GoTo DomainFault
    si_TIT_raw = (in_TIT * 1.0) + 273.15
    y_si_out = (5.488884283210417e-26 * FrmExpClip(((60980.40284843698) / (si_TIT_raw))))
    out_plant = (y_si_out - 0) / 1e-06
    If (out_plant < 0) Or (out_plant > 264.61606245) Then GoTo DomainFault
    Formuladora_GasTurbineCoKinetics = out_plant
    Exit Function
DomainFault:
    Formuladora_GasTurbineCoKinetics = CVErr(2042) ' #N/A
End Function
