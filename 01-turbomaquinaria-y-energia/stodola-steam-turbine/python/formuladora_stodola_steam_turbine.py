"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_stodola_steam_turbine.py
Caso: stodola_steam_turbine | SHA-256 Expediente: 4be902b4468c200802a88bdb610b11fec580952d475dc2cd0e0c107a5e02c6dc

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

DOSSIER_SHA256 = '4be902b4468c200802a88bdb610b11fec580952d475dc2cd0e0c107a5e02c6dc'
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
    g_den_1 = si_x2_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    t_ssa_0 = ((si_x1_raw) / g_den_1)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    g_sq_2 = si_x1_raw
    if (not math.isfinite(g_sq_2)) or g_sq_2 < (-1e-12):
        domain_fault = True; g_sq_2 = 0.0
    elif g_sq_2 < 0.0:
        g_sq_2 = 0.0
    g_sq_3 = si_x3_raw
    if (not math.isfinite(g_sq_3)) or g_sq_3 < (-1e-12):
        domain_fault = True; g_sq_3 = 0.0
    elif g_sq_3 < 0.0:
        g_sq_3 = 0.0
    g_den_4 = (t_ssa_0 - 0.9501245593975466)
    if (not math.isfinite(g_den_4)) or abs(g_den_4) <= 1e-15:
        domain_fault = True; g_den_4 = 1.0
    g_den_5 = (si_x2_raw * si_x2_raw)
    if (not math.isfinite(g_den_5)) or abs(g_den_5) <= 1e-15:
        domain_fault = True; g_den_5 = 1.0
    g_den_6 = ((((si_x1_raw * si_x1_raw)) / g_den_5) - 0.27954503010590015)
    if (not math.isfinite(g_den_6)) or abs(g_den_6) <= 1e-15:
        domain_fault = True; g_den_6 = 1.0
    y_si_out = (((si_x4_raw * math.sqrt(g_sq_2)) * math.sqrt(g_sq_3)) * (((((0.6810405703093613 * t_ssa_0) - 0.6569166186078248)) / g_den_4) - ((0.3088361791192223) / g_den_6)))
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
