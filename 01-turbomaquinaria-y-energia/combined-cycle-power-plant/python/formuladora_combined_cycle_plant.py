"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_combined_cycle_plant.py
Caso: combined_cycle_plant | SHA-256 Expediente: deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9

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

DOSSIER_SHA256 = 'deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 455.6
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_AP: float, in_AT: float, in_RH: float, in_V: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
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
    in_RH = float(in_RH)
    if not math.isfinite(in_RH):
        return state.last_valid_out, 1
    in_V = float(in_V)
    if not math.isfinite(in_V):
        return state.last_valid_out, 1
    if in_AP < 992.7081000000001 or in_AP > 1033.7019:
        return state.last_valid_out, 2
    if in_AT < 1.5036000000000023 or in_AT > 32.756399999999985:
        return state.last_valid_out, 2
    if in_RH < 28.096499999999995 or in_RH > 100.16:
        return state.last_valid_out, 2
    if in_V < 24.8111 or in_V > 80.7989:
        return state.last_valid_out, 2
    si_AP_raw = (in_AP * 100.0)
    si_AT_raw = (in_AT + 273.15)
    si_RH_raw = (in_RH * 0.01)
    si_V_raw = (in_V * 1333.22387415)
    state.initialized = True
    domain_fault = False
    t_ssa_0 = ((si_V_raw) / 65221.311923418005)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    t_ssa_1 = ((si_AP_raw) / 101344.0)
    if not math.isfinite(t_ssa_1):
        domain_fault = True
    g_den_1 = (si_AP_raw * si_AP_raw)
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_den_2 = si_AT_raw
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_lg_3 = t_ssa_1
    if (not math.isfinite(g_lg_3)) or g_lg_3 <= 1e-18:
        domain_fault = True; g_lg_3 = 1.0
    g_den_4 = (0.15835622241564534 + t_ssa_0)
    if (not math.isfinite(g_den_4)) or abs(g_den_4) <= 1e-15:
        domain_fault = True; g_den_4 = 1.0
    g_ex_5 = (((-(math.log(g_lg_3)))) / g_den_4)
    if (not math.isfinite(g_ex_5)) or abs(g_ex_5) > 80.0:
        domain_fault = True; g_ex_5 = 0.0
    y_si_out = (-((((2757249532.446358 * t_ssa_1) * ((((1.0 + (0.004451263053334224 * si_RH_raw)) + ((((0.005032775261013302 * t_ssa_0) * 10270606336.0)) / g_den_1)) - ((200.81275728849522) / g_den_2)) - (0.0016643840887087624 * si_AT_raw))) * math.exp(g_ex_5))))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000000.0)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 873.26:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_AP: float, in_AT: float, in_RH: float, in_V: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_AP, in_AT, in_RH, in_V)
