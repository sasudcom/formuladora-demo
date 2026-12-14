"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_gas_turbine_power_15k.py
Caso: gas_turbine_power_15k | SHA-256 Expediente: 7f9a3f1bd366ec8e16d76f2624688a5c25e8244e0226cc7b4cde8564770bc73f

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

DOSSIER_SHA256 = '7f9a3f1bd366ec8e16d76f2624688a5c25e8244e0226cc7b4cde8564770bc73f'
NOMINAL_DT_S = 3600.0
SAFE_DEFAULT_OUT = 133.77
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_AP: float, in_AT: float, in_CDP: float, in_TIT: float, dt_scan_s: float = 3600.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_AP = float(in_AP)
    if not math.isfinite(in_AP):
        return state.last_valid_out, 1
    in_AT = float(in_AT)
    if not math.isfinite(in_AT):
        return state.last_valid_out, 1
    in_CDP = float(in_CDP)
    if not math.isfinite(in_CDP):
        return state.last_valid_out, 1
    in_TIT = float(in_TIT)
    if not math.isfinite(in_TIT):
        return state.last_valid_out, 1
    if in_AP < 985.3665 or in_AP > 1034.6835:
        return state.last_valid_out, 2
    if in_AT < -0.05654149999999847 or in_AT > 35.27539149999998:
        return state.last_valid_out, 2
    if in_CDP < 9.823344 or in_CDP > 15.133056:
        return state.last_valid_out, 2
    if in_TIT < 999.7999999999998 or in_TIT > 1101.7999999999997:
        return state.last_valid_out, 2
    si_AP_raw = (in_AP * 100.0)
    si_AT_raw = (in_AT + 273.15)
    si_CDP_raw = (in_CDP * 100000.0)
    si_TIT_raw = (in_TIT + 273.15)
    state.initialized = True
    domain_fault = False
    g_den_1 = si_AP_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    t_ssa_0 = ((si_CDP_raw) / g_den_1)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    g_sq_2 = t_ssa_0
    if (not math.isfinite(g_sq_2)) or g_sq_2 < (-1e-12):
        domain_fault = True; g_sq_2 = 0.0
    elif g_sq_2 < 0.0:
        g_sq_2 = 0.0
    g_den_3 = (si_AP_raw * si_AP_raw)
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    g_ex_4 = (-(t_ssa_0))
    if (not math.isfinite(g_ex_4)) or abs(g_ex_4) > 80.0:
        domain_fault = True; g_ex_4 = 0.0
    g_den_5 = si_TIT_raw
    if (not math.isfinite(g_den_5)) or abs(g_den_5) <= 1e-15:
        domain_fault = True; g_den_5 = 1.0
    y_si_out = ((656327.4070229642 * si_CDP_raw) * ((((107.2911723701762 * math.sqrt(g_sq_2)) - (((14.301023197618314 * (si_CDP_raw * si_CDP_raw))) / g_den_3)) * math.exp(g_ex_4)) - ((((1.7654230868851406 * si_AT_raw) - si_TIT_raw)) / g_den_5)))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 3600000000.0)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 546.8100000000001:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_AP: float, in_AT: float, in_CDP: float, in_TIT: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_AP, in_AT, in_CDP, in_TIT)
