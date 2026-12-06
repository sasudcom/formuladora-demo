"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_transient_thermal_inertia.py
Caso: transient_thermal_inertia | SHA-256 Expediente: d2a69325204168a5c656be0a4107eb5fb323b38918630eb6ebccbb46fe45796c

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

DOSSIER_SHA256 = 'd2a69325204168a5c656be0a4107eb5fb323b38918630eb6ebccbb46fe45796c'
NOMINAL_DT_S = 5.0
SAFE_DEFAULT_OUT = 331.5784526365835
IS_STATEFUL = True
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT
    state_zoh_x2_lpf: float = 0.0


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_x1: float, in_x2: float, in_x3: float, dt_scan_s: float = 5.0, reset: bool = False) -> tuple[float, int]:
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
    dt_scan_s = float(dt_scan_s)
    if (not math.isfinite(dt_scan_s)) or dt_scan_s <= 0.0 or dt_scan_s > 1.0e9:
        return state.last_valid_out, 1
    if in_x1 < 291.41 or in_x1 > 300.59:
        return state.last_valid_out, 2
    if in_x2 < 602.1438164172691 or in_x2 > 16710.88280775835:
        return state.last_valid_out, 2
    if in_x3 < 194.6557200393805 or in_x3 > 204.2117183626023:
        return state.last_valid_out, 2
    si_x1_raw = in_x1
    si_x2_raw = in_x2
    si_x3_raw = in_x3
    _prev_init = state.initialized
    _prev_st_zoh_x2_lpf = state.state_zoh_x2_lpf
    if (not state.initialized) or reset:
        state.state_zoh_x2_lpf = si_x2_raw
        si_dyn_x2_lpf = state.state_zoh_x2_lpf
        state.initialized = True
    else:
        alpha_zoh_x2_lpf = math.exp(-dt_scan_s / 84.0)
        state.state_zoh_x2_lpf = ((1.0 - alpha_zoh_x2_lpf) * si_x2_raw) + (alpha_zoh_x2_lpf * state.state_zoh_x2_lpf)
        si_dyn_x2_lpf = state.state_zoh_x2_lpf
    domain_fault = False
    g_den_1 = si_x2_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_den_2 = si_x3_raw
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    y_si_out = (si_x1_raw + (((si_dyn_x2_lpf * (0.9978744589385777 + ((((0.00012474022968003988 * si_x1_raw) * si_x3_raw)) / g_den_1)))) / g_den_2))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        state.initialized = _prev_init
        state.state_zoh_x2_lpf = _prev_st_zoh_x2_lpf
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 738.1043610415882:
        state.initialized = _prev_init
        state.state_zoh_x2_lpf = _prev_st_zoh_x2_lpf
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0
