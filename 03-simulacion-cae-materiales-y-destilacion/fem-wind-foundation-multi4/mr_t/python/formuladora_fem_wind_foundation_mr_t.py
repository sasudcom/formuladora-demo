"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_fem_wind_foundation_mr_t.py
Caso: fem_wind_foundation_mr_t | SHA-256 Expediente: b48e625b10a9ef2895f2017cdd2a85dbe29ebb4954c090a43034a7c4ae96eda3

Códigos de calidad (`quality_code`):
  0 = OK
  1 = NAN_OR_INF_HOLD
  2 = OUT_OF_RANGE_EXTRAPOLATED (extrapolación evaluada con advertencia)
  3 = DOMAIN_GUARD_HOLD
  4 = DT_MISMATCH_HOLD
  5 = NULL_STATE_ERR
"""

from __future__ import annotations

from dataclasses import dataclass, field
import math

DOSSIER_SHA256 = 'b48e625b10a9ef2895f2017cdd2a85dbe29ebb4954c090a43034a7c4ae96eda3'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = -1.34972951105
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'extrapolate_warn'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_Dbot: float, in_Esoil: float, in_H1: float, in_H2: float, in_N: float, in_ecc: float, in_gammaG: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_Dbot = float(in_Dbot)
    if not math.isfinite(in_Dbot):
        return state.last_valid_out, 1
    in_Esoil = float(in_Esoil)
    if not math.isfinite(in_Esoil):
        return state.last_valid_out, 1
    in_H1 = float(in_H1)
    if not math.isfinite(in_H1):
        return state.last_valid_out, 1
    in_H2 = float(in_H2)
    if not math.isfinite(in_H2):
        return state.last_valid_out, 1
    in_N = float(in_N)
    if not math.isfinite(in_N):
        return state.last_valid_out, 1
    in_ecc = float(in_ecc)
    if not math.isfinite(in_ecc):
        return state.last_valid_out, 1
    in_gammaG = float(in_gammaG)
    if not math.isfinite(in_gammaG):
        return state.last_valid_out, 1
    input_out_of_range = ((in_Dbot < 16.94 or in_Dbot > 23.06) or (in_Esoil < 24.0644806 or in_Esoil > 119.4874594) or (in_H1 < 0.792 or in_H1 > 1.608) or (in_H2 < 0.99 or in_H2 > 2.01) or (in_N < 1976.0916532 or in_N > 4414.7430268) or (in_ecc < 0.0 or in_ecc > 26.26) or (in_gammaG < 0.898 or in_gammaG > 1.102))
    si_Dbot_raw = in_Dbot
    si_Esoil_raw = (in_Esoil * 1000000.0)
    si_H1_raw = in_H1
    si_H2_raw = in_H2
    si_N_raw = (in_N * 1000.0)
    si_ecc_raw = in_ecc
    si_gammaG_raw = in_gammaG
    state.initialized = True
    domain_fault = False
    t_ssa_0 = ((si_Esoil_raw) / 70386850.0)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    t_ssa_1 = ((si_H2_raw) / 1.5)
    if not math.isfinite(t_ssa_1):
        domain_fault = True
    t_ssa_2 = ((si_ecc_raw) / 15.49095)
    if not math.isfinite(t_ssa_2):
        domain_fault = True
    t_ssa_3 = ((si_Dbot_raw) / 20.0)
    if not math.isfinite(t_ssa_3):
        domain_fault = True
    g_lg_1 = ((si_N_raw) / 2000000.0)
    if (not math.isfinite(g_lg_1)) or g_lg_1 <= 1e-18:
        domain_fault = True; g_lg_1 = 1.0
    g_lg_2 = t_ssa_3
    if (not math.isfinite(g_lg_2)) or g_lg_2 <= 1e-18:
        domain_fault = True; g_lg_2 = 1.0
    g_lg_3 = (((si_Dbot_raw * si_Dbot_raw)) / 400.0)
    if (not math.isfinite(g_lg_3)) or g_lg_3 <= 1e-18:
        domain_fault = True; g_lg_3 = 1.0
    y_si_out = (((-(((1212016.6488379186 * t_ssa_3) * (((t_ssa_2 + (0.11928047866730815 * t_ssa_1)) + (t_ssa_2 * math.log(g_lg_1))) - 0.21247180545916233)))) - (((((120795.04995469323 * t_ssa_2) * si_H1_raw) * (t_ssa_0 + t_ssa_1))) / 1.2)) - (((((1212016.6488379186 * t_ssa_2) * (t_ssa_0 - 3.8799453698929636)) * (t_ssa_2 - si_gammaG_raw)) * math.log(g_lg_2)) * math.log(g_lg_3)))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000000.0)
    if (not math.isfinite(out_plant)) or out_plant < -5366151.2957999995 or out_plant > 1251650.7555:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_Dbot: float, in_Esoil: float, in_H1: float, in_H2: float, in_N: float, in_ecc: float, in_gammaG: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_Dbot, in_Esoil, in_H1, in_H2, in_N, in_ecc, in_gammaG)
