"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_gas_turbine_co_kinetics.py
Caso: gas_turbine_co_kinetics | SHA-256 Expediente: b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef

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

DOSSIER_SHA256 = 'b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef'
NOMINAL_DT_S = 3600.0
SAFE_DEFAULT_OUT = 1.5242
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_AH: float, in_TIT: float, dt_scan_s: float = 3600.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_AH = float(in_AH)
    if not math.isfinite(in_AH):
        return state.last_valid_out, 1
    in_TIT = float(in_TIT)
    if not math.isfinite(in_TIT):
        return state.last_valid_out, 1
    if in_AH < 26.777040000000003 or in_AH > 100.2:
        return state.last_valid_out, 2
    if in_TIT < 999.7999999999998 or in_TIT > 1101.7999999999997:
        return state.last_valid_out, 2
    si_AH_raw = (in_AH * 0.01)
    si_TIT_raw = (in_TIT + 273.15)
    state.initialized = True
    domain_fault = False
    g_den_1 = si_TIT_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_ex_2 = ((si_AH_raw + ((60139.7770038617) / g_den_1)) - 0.8226600000000001)
    if (not math.isfinite(g_ex_2)) or abs(g_ex_2) > 80.0:
        domain_fault = True; g_ex_2 = 0.0
    y_si_out = (1.0070613101304819e-25 * math.exp(g_ex_2))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1e-06)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 264.61606245:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_AH: float, in_TIT: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_AH, in_TIT)
