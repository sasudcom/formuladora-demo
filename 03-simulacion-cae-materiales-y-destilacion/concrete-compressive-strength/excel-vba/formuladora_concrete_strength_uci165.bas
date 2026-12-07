Attribute VB_Name = "ModFrm_ConcreteStrengthUci165"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_ConcreteStrengthUci165) | UDF: Formuladora_ConcreteStrengthUci165 | Caso: concrete_strength_uci165 | SHA-256: 07636db6bfcdbf6e5728422d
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
    Dim t_ssa_0 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    si_Age_raw = (in_Age * 86400.0) + 0
    si_Cement_raw = (in_Cement * 1.0) + 0
    si_Fly_Ash_raw = (in_Fly_Ash * 1.0) + 0
    si_Slag_raw = (in_Slag * 1.0) + 0
    si_Water_raw = (in_Water * 1.0) + 0
    t_ssa_0 = ((si_Cement_raw + (0.576753060641148 * si_Fly_Ash_raw)) + (0.7457829282053078 * si_Slag_raw))
    y_si_out = ((244417947.31569383 * ((((t_ssa_0) / ((t_ssa_0 + si_Water_raw)))) ^ (3.463700502537962))) * FrmExpClip((-((0.4487741833779071 * Sqr(((2419200.0) / (si_Age_raw))))))))
    out_plant = (y_si_out - 0) / 1000000.0
    If (out_plant < 0) Or (out_plant > 82750000.0) Then GoTo DomainFault
    Formuladora_ConcreteStrengthUci165 = out_plant
    Exit Function
DomainFault:
    Formuladora_ConcreteStrengthUci165 = CVErr(2042) ' #N/A
End Function
