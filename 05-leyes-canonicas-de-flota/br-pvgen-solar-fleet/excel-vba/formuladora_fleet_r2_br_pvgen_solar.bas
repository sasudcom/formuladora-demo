Attribute VB_Name = "ModFl_R2BrPvgenSolar"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
' Modulo VBA Determinista de Flota (ModFl_R2BrPvgenSolar) | UDF: FormuladoraFl_R2BrPvgenSolar | Caso: r2_br_pvgen_solar | SHA-256: adeacec2bed076e106e05090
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

Public Function FormuladoraFl_R2BrPvgenSolar(ByVal in_G_poa As Double, ByVal in_A_array As Double, ByVal in_P_nom As Double) As Variant
    On Error GoTo DomainFault
    Dim si_G_poa_raw As Double
    Dim si_A_array_raw As Double
    Dim si_P_nom_raw As Double
    Dim t_ssa_0 As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_G_poa < 80.07340467961728) Or (in_G_poa > 1384.4341433835373) Then GoTo DomainFault
    If (in_A_array < 6150.57696) Or (in_A_array > 31040.82432) Then GoTo DomainFault
    If (in_P_nom < 1000000.0) Or (in_P_nom > 5000000.0) Then GoTo DomainFault
    si_G_poa_raw = (in_G_poa * 1.0) + 0
    si_A_array_raw = (in_A_array * 1.0) + 0
    si_P_nom_raw = (in_P_nom * 1.0) + 0
    t_ssa_0 = (((si_A_array_raw * si_G_poa_raw)) / ((1.0 + (((0.19537343559595913 * si_G_poa_raw)) / (615.0619930379346)))))
    y_si_out = (((0.21030892623950137 * t_ssa_0)) / ((((1.0 + (8.329072246947959e-07 * ((((t_ssa_0) / (si_P_nom_raw))) ^ (8.978029322678996))))) ^ (0.11138301781594152))))
    out_plant = (y_si_out - 0) / 1.0
    If (out_plant < 0) Or (out_plant > 28954288.345174454) Then GoTo DomainFault
    FormuladoraFl_R2BrPvgenSolar = out_plant
    Exit Function
DomainFault:
    FormuladoraFl_R2BrPvgenSolar = CVErr(2042) ' #N/A
End Function
