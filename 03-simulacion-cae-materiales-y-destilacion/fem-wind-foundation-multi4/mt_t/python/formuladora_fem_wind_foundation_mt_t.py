"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_fem_wind_foundation_mt_t.py
Caso: fem_wind_foundation_mt_t | SHA-256 Expediente: 3212c90a9632a0986585b2c6badcc7abf642813cdd857b2cd052ef38d7faf914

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

DOSSIER_SHA256 = '3212c90a9632a0986585b2c6badcc7abf642813cdd857b2cd052ef38d7faf914'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = -0.55316793955
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'extrapolate_warn'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_Dbot: float, in_H1: float, in_H2: float, in_N: float, in_ecc: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_Dbot = float(in_Dbot)
    if not math.isfinite(in_Dbot):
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
    input_out_of_range = ((in_Dbot < 16.94 or in_Dbot > 23.06) or (in_H1 < 0.792 or in_H1 > 1.608) or (in_H2 < 0.99 or in_H2 > 2.01) or (in_N < 1976.0916532 or in_N > 4414.7430268) or (in_ecc < 0.0 or in_ecc > 26.26))
    si_Dbot_raw = in_Dbot
    si_H1_raw = in_H1
    si_H2_raw = in_H2
    si_N_raw = (in_N * 1000.0)
    si_ecc_raw = in_ecc
    state.initialized = True
    domain_fault = False
    t_ssa_0 = ((si_ecc_raw) / 15.49095)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    t_ssa_1 = ((si_H2_raw) / 1.5)
    if not math.isfinite(t_ssa_1):
        domain_fault = True
    g_lg_1 = ((((t_ssa_1 * si_H1_raw) * (si_Dbot_raw * si_Dbot_raw))) / 480.0)
    if (not math.isfinite(g_lg_1)) or g_lg_1 <= 1e-18:
        domain_fault = True; g_lg_1 = 1.0
    g_sq_2 = t_ssa_0
    if (not math.isfinite(g_sq_2)) or g_sq_2 < (-1e-12):
        domain_fault = True; g_sq_2 = 0.0
    elif g_sq_2 < 0.0:
        g_sq_2 = 0.0
    y_si_out = ((84231.08000109367 + ((529839.9219135108 * ((0.1843431268073787 * t_ssa_1) - (0.13871438511390802 * t_ssa_0))) * math.log(g_lg_1))) - ((((529839.9219135108 * si_N_raw) * ((1.8314773430066393 * t_ssa_0) - (0.7882579493280212 * math.sqrt(g_sq_2))))) / 2000000.0))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000000.0)
    if (not math.isfinite(out_plant)) or out_plant < -3273664.6582 or out_plant > 1201704.1831:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_Dbot: float, in_H1: float, in_H2: float, in_N: float, in_ecc: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_Dbot, in_H1, in_H2, in_N, in_ecc)
