"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_zema_hydraulic_testbench.py
Caso: zema_hydraulic_testbench | SHA-256 Expediente: 980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80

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

DOSSIER_SHA256 = '980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 2477.497
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_P_pump: float, in_Q_work: float, in_T_oil: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_P_pump = float(in_P_pump)
    if not math.isfinite(in_P_pump):
        return state.last_valid_out, 1
    in_Q_work = float(in_Q_work)
    if not math.isfinite(in_Q_work):
        return state.last_valid_out, 1
    in_T_oil = float(in_T_oil)
    if not math.isfinite(in_T_oil):
        return state.last_valid_out, 1
    if in_P_pump < 140.9783665 or in_P_pump > 192.0205435:
        return state.last_valid_out, 2
    if in_Q_work < 0.0 or in_Q_work > 8.030658500000001:
        return state.last_valid_out, 2
    if in_T_oil < 34.90520200000003 or in_T_oil > 56.01899800000001:
        return state.last_valid_out, 2
    si_P_pump_raw = (in_P_pump * 100000.0)
    si_Q_work_raw = (in_Q_work * 1.6666666666666667e-05)
    si_T_oil_raw = (in_T_oil + 273.15)
    state.initialized = True
    domain_fault = False
    g_den_1 = si_T_oil_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    y_si_out = (((((549382.7445676683) / g_den_1) + (0.0001364739826446614 * si_P_pump_raw)) + ((0.007460023017667985 * si_P_pump_raw) * si_Q_work_raw)) - 1442.344596276958)
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 6944.414999999999:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_P_pump: float, in_Q_work: float, in_T_oil: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_P_pump, in_Q_work, in_T_oil)
