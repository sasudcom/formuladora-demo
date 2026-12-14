"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_stodola_steam_turbine.py
Caso: stodola_steam_turbine | SHA-256 Expediente: 6bdca9c28dcabed91cc2473fd0a68c3563ac95ab30fd414c8f3b794e04a6e5c2

Códigos de calidad (`quality_code`):
  0 = OK
  1 = NAN_OR_INF_HOLD
  2 = OUT_OF_RANGE_HOLD
  3 = DOMAIN_GUARD_HOLD
  4 = DT_MISMATCH_HOLD
  5 = NULL_STATE_ERR
"""

from __future__ import annotations

from dataclasses import dataclass, field
import math

DOSSIER_SHA256 = '6bdca9c28dcabed91cc2473fd0a68c3563ac95ab30fd414c8f3b794e04a6e5c2'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 3.4436868063676824
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_x1: float, in_x2: float, in_x3: float, in_x4: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_x1 = float(in_x1)
    if not math.isfinite(in_x1):
        return state.last_valid_out, 1
    in_x2 = float(in_x2)
    if not math.isfinite(in_x2):
        return state.last_valid_out, 1
    in_x3 = float(in_x3)
    if not math.isfinite(in_x3):
        return state.last_valid_out, 1
    in_x4 = float(in_x4)
    if not math.isfinite(in_x4):
        return state.last_valid_out, 1
    if in_x1 < 390042.0675817076 or in_x1 > 1604797.5371250636:
        return state.last_valid_out, 2
    if in_x2 < 43859.465990505 or in_x2 > 1265627.980593034:
        return state.last_valid_out, 2
    if in_x3 < 3.4013008931334827 or in_x3 > 14.103126292392597:
        return state.last_valid_out, 2
    if in_x4 < 0.000765892889315865 or in_x4 > 0.004528015847537235:
        return state.last_valid_out, 2
    si_x1_raw = in_x1
    si_x2_raw = in_x2
    si_x3_raw = in_x3
    si_x4_raw = in_x4
    state.initialized = True
    domain_fault = False
    g_sq_1 = si_x1_raw
    if (not math.isfinite(g_sq_1)) or g_sq_1 < (-1e-12):
        domain_fault = True; g_sq_1 = 0.0
    elif g_sq_1 < 0.0:
        g_sq_1 = 0.0
    g_sq_2 = si_x3_raw
    if (not math.isfinite(g_sq_2)) or g_sq_2 < (-1e-12):
        domain_fault = True; g_sq_2 = 0.0
    elif g_sq_2 < 0.0:
        g_sq_2 = 0.0
    g_den_3 = (si_x1_raw * si_x1_raw)
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    g_sq_4 = (0.46188615970594243 - (((0.46192595592167457 * (si_x2_raw * si_x2_raw))) / g_den_3))
    if (not math.isfinite(g_sq_4)) or g_sq_4 < (-1e-12):
        domain_fault = True; g_sq_4 = 0.0
    elif g_sq_4 < 0.0:
        g_sq_4 = 0.0
    y_si_out = (((si_x4_raw * math.sqrt(g_sq_1)) * math.sqrt(g_sq_2)) * math.sqrt(g_sq_4))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 69.86079166515063:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_x1: float, in_x2: float, in_x3: float, in_x4: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_x1, in_x2, in_x3, in_x4)
