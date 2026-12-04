Attribute VB_Name = "ModFrm_MiningSlurryTms"
' SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
' Modulo VBA Determinista (ModFrm_MiningSlurryTms) | UDF: Formuladora_MiningSlurryTms | Caso: mining_slurry_tms | SHA-256: 3ba4c68b6d68f9282c748c43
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

Public Function Formuladora_MiningSlurryTms(ByVal in_Q_pulp As Double, ByVal in_dP_exc As Double, ByVal in_dP_fric As Double) As Variant
    On Error GoTo DomainFault
    Dim si_Q_pulp_raw As Double
    Dim si_dP_exc_raw As Double
    Dim si_dP_fric_raw As Double
    Dim y_si_out As Double
    Dim out_plant As Double

    If (in_Q_pulp < 353.00081) Or (in_Q_pulp > 1127.40419) Then GoTo DomainFault
    If (in_dP_exc < 4.5350988) Or (in_dP_exc > 18.8305212) Then GoTo DomainFault
    If (in_dP_fric < 0.564025) Or (in_dP_fric > 7.556635) Then GoTo DomainFault
    si_Q_pulp_raw = (in_Q_pulp * 0.0002777777777777778) + 0
    si_dP_exc_raw = (in_dP_exc * 1000.0) + 0
    si_dP_fric_raw = (in_dP_fric * 1000.0) + 0
    y_si_out = ((((12.349413300147415 * si_Q_pulp_raw) * ((((10.74047781636118 * si_dP_exc_raw)) / (9990.805)) - ((si_dP_fric_raw) / (2749.36))))) / (0.20452749999999997))
    out_plant = (y_si_out - 0) / 0.2777777777777778
    If (out_plant < 0) Or (out_plant > 6408.557999999999) Then GoTo DomainFault
    Formuladora_MiningSlurryTms = out_plant
    Exit Function
DomainFault:
    Formuladora_MiningSlurryTms = CVErr(2042) ' #N/A
End Function
