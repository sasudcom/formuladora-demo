"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_zema_hydraulic_testbench.py
Caso: zema_hydraulic_testbench | SHA-256 Expediente: 75cc9e58d6bcb861f9babe615e5a9f5669c1f13aed6079af53f70a22e60509fb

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

DOSSIER_SHA256 = '75cc9e58d6bcb861f9babe615e5a9f5669c1f13aed6079af53f70a22e60509fb'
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


def step(state: FormuladoraState, in_P_pump: float, in_T_oil: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_P_pump = float(in_P_pump)
    if not math.isfinite(in_P_pump):
        return state.last_valid_out, 1
    in_T_oil = float(in_T_oil)
    if not math.isfinite(in_T_oil):
        return state.last_valid_out, 1
    if in_P_pump < 140.9783665 or in_P_pump > 192.0205435:
        return state.last_valid_out, 2
    if in_T_oil < 34.90520200000003 or in_T_oil > 56.01899800000001:
        return state.last_valid_out, 2
    si_P_pump_raw = (in_P_pump * 100000.0)
    si_T_oil_raw = (in_T_oil + 273.15)
    state.initialized = True
    domain_fault = False
    g_rpb_1 = ((si_P_pump_raw) / 15349434.0)
    if (not math.isfinite(g_rpb_1)) or g_rpb_1 <= 1.0e-18:
        domain_fault = True; g_rpb_1 = 1.0
    if abs((0.8664402826858086) * math.log(g_rpb_1)) > 80.0:
        domain_fault = True; g_rpb_1 = 1.0
    g_lg_2 = ((si_T_oil_raw) / 318.87239999999997)
    if (not math.isfinite(g_lg_2)) or g_lg_2 <= 1e-18:
        domain_fault = True; g_lg_2 = 1.0
    y_si_out = ((2389.94894432479 * math.pow(g_rpb_1, 0.8664402826858086)) - (1767.3426144900448 * math.log(g_lg_2)))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 6944.414999999999:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_P_pump: float, in_T_oil: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_P_pump, in_T_oil)
