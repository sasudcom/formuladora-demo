"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_fem_wind_foundation_mr_t.py
Caso: fem_wind_foundation_mr_t | SHA-256 Expediente: b471c382eb3182c8216de0d62509c8f34985042001cbe9e4b1a4e93279d7e52c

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

DOSSIER_SHA256 = 'b471c382eb3182c8216de0d62509c8f34985042001cbe9e4b1a4e93279d7e52c'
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


def step(state: FormuladoraState, in_Dbot: float, in_H1: float, in_H2: float, in_N: float, in_ecc: float, in_gammaG: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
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
    in_gammaG = float(in_gammaG)
    if not math.isfinite(in_gammaG):
        return state.last_valid_out, 1
    input_out_of_range = ((in_Dbot < 16.94 or in_Dbot > 23.06) or (in_H1 < 0.792 or in_H1 > 1.608) or (in_H2 < 0.99 or in_H2 > 2.01) or (in_N < 1976.0916532 or in_N > 4414.7430268) or (in_ecc < 0.0 or in_ecc > 26.26) or (in_gammaG < 0.898 or in_gammaG > 1.102))
    si_Dbot_raw = in_Dbot
    si_H1_raw = in_H1
    si_H2_raw = in_H2
    si_N_raw = (in_N * 1000.0)
    si_ecc_raw = in_ecc
    si_gammaG_raw = in_gammaG
    state.initialized = True
    domain_fault = False
    g_den_1 = si_gammaG_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    y_si_out = (-((((0.0020903565637828934 * si_N_raw) * (si_ecc_raw - 0.863584635045016)) * ((si_Dbot_raw + ((2.038472257099 * si_H1_raw) * si_H2_raw)) - (((1.426561236921289e-06 * si_N_raw)) / g_den_1)))))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000000.0)
    if (not math.isfinite(out_plant)) or out_plant < -5366151.2957999995 or out_plant > 1251650.7555:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_Dbot: float, in_H1: float, in_H2: float, in_N: float, in_ecc: float, in_gammaG: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_Dbot, in_H1, in_H2, in_N, in_ecc, in_gammaG)
