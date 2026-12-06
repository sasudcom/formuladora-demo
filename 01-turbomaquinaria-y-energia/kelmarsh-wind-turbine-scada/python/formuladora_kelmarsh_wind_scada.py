"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_kelmarsh_wind_scada.py
Caso: kelmarsh_wind_scada | SHA-256 Expediente: 31d7b694c6f85a494d6f43dc5facd6dcf11e5ad6c270f1fcbadf708dfa29a05a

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

DOSSIER_SHA256 = '31d7b694c6f85a494d6f43dc5facd6dcf11e5ad6c270f1fcbadf708dfa29a05a'
NOMINAL_DT_S = 600.0
SAFE_DEFAULT_OUT = 494.45598000000007
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_T_amb: float, in_v_wind: float, dt_scan_s: float = 600.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_T_amb = float(in_T_amb)
    if not math.isfinite(in_T_amb):
        return state.last_valid_out, 1
    in_v_wind = float(in_v_wind)
    if not math.isfinite(in_v_wind):
        return state.last_valid_out, 1
    if in_T_amb < 0.9607250000000089 or in_T_amb > 35.82177500000002:
        return state.last_valid_out, 2
    if in_v_wind < 3.4401534000000003 or in_v_wind > 9.5598066:
        return state.last_valid_out, 2
    si_T_amb_raw = (in_T_amb + 273.15)
    si_v_wind_raw = in_v_wind
    state.initialized = True
    domain_fault = False
    g_ex_1 = (((-((4.1336163202509475 * si_v_wind_raw)))) / 6.1655)
    if (not math.isfinite(g_ex_1)) or abs(g_ex_1) > 80.0:
        domain_fault = True; g_ex_1 = 0.0
    g_den_2 = (si_T_amb_raw * (1.0 + (244.864621896756 * math.exp(g_ex_1))))
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    y_si_out = ((659883673.2081804) / g_den_2)
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000.0)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 11012.486869999999:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_T_amb: float, in_v_wind: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_T_amb, in_v_wind)
