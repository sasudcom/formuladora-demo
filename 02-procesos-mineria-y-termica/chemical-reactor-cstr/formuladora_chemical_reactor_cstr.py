"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_chemical_reactor_cstr.py
Caso: chemical_reactor_cstr | SHA-256 Expediente: b6e81126df6940b190313060e2e9840aac19d845aef93c1954647d2497058a59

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

DOSSIER_SHA256 = 'b6e81126df6940b190313060e2e9840aac19d845aef93c1954647d2497058a59'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 0.24330000000000002
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_C_A0: float, in_F_feed: float, in_T_react: float, in_V_liq: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_C_A0 = float(in_C_A0)
    if not math.isfinite(in_C_A0):
        return state.last_valid_out, 1
    in_F_feed = float(in_F_feed)
    if not math.isfinite(in_F_feed):
        return state.last_valid_out, 1
    in_T_react = float(in_T_react)
    if not math.isfinite(in_T_react):
        return state.last_valid_out, 1
    in_V_liq = float(in_V_liq)
    if not math.isfinite(in_V_liq):
        return state.last_valid_out, 1
    if in_C_A0 < 115.01349 or in_C_A0 > 624.8615100000001:
        return state.last_valid_out, 2
    if in_F_feed < 17.326792 or in_F_feed > 95.765608:
        return state.last_valid_out, 2
    if in_T_react < 51.50855999999997 or in_T_react > 112.54944000000002:
        return state.last_valid_out, 2
    if in_V_liq < 0.342311 or in_V_liq > 1.157189:
        return state.last_valid_out, 2
    si_C_A0_raw = in_C_A0
    si_F_feed_raw = (in_F_feed * 1.6666666666666667e-05)
    si_T_react_raw = (in_T_react + 273.15)
    si_V_liq_raw = in_V_liq
    state.initialized = True
    domain_fault = False
    t_ssa_0 = ((si_T_react_raw) / 354.91999999999996)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    g_den_1 = (si_V_liq_raw * 0.0012085432807803437)
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_sq_2 = ((si_F_feed_raw) / g_den_1)
    if (not math.isfinite(g_sq_2)) or g_sq_2 < (-1e-12):
        domain_fault = True; g_sq_2 = 0.0
    elif g_sq_2 < 0.0:
        g_sq_2 = 0.0
    g_den_3 = (t_ssa_0 - 0.2472668327139449)
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    y_si_out = (-(((si_C_A0_raw * si_F_feed_raw) * ((0.2087594920056615 + ((t_ssa_0 - 1.114621539597509) * ((t_ssa_0 + (((si_T_react_raw * si_T_react_raw)) / 125968.20639999997)) - ((math.sqrt(g_sq_2)) / g_den_3)))) - t_ssa_0))))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 5.898149999999999:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_C_A0: float, in_F_feed: float, in_T_react: float, in_V_liq: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_C_A0, in_F_feed, in_T_react, in_V_liq)
