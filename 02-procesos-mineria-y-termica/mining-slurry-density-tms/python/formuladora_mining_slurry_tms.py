"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_mining_slurry_tms.py
Caso: mining_slurry_tms | SHA-256 Expediente: e8b00d2e088d86d3349fcb814ae6d5ece46a7f27e2a1f363fef69b8287864c08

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

DOSSIER_SHA256 = 'e8b00d2e088d86d3349fcb814ae6d5ece46a7f27e2a1f363fef69b8287864c08'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 398.32574999999997
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_Q_pulp: float, in_dP_exc: float, in_dP_fric: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_Q_pulp = float(in_Q_pulp)
    if not math.isfinite(in_Q_pulp):
        return state.last_valid_out, 1
    in_dP_exc = float(in_dP_exc)
    if not math.isfinite(in_dP_exc):
        return state.last_valid_out, 1
    in_dP_fric = float(in_dP_fric)
    if not math.isfinite(in_dP_fric):
        return state.last_valid_out, 1
    if in_Q_pulp < 353.00081 or in_Q_pulp > 1127.40419:
        return state.last_valid_out, 2
    if in_dP_exc < 4.5350988 or in_dP_exc > 18.8305212:
        return state.last_valid_out, 2
    if in_dP_fric < 0.564025 or in_dP_fric > 7.556635:
        return state.last_valid_out, 2
    si_Q_pulp_raw = (in_Q_pulp * 0.0002777777777777778)
    si_dP_exc_raw = (in_dP_exc * 1000.0)
    si_dP_fric_raw = (in_dP_fric * 1000.0)
    state.initialized = True
    domain_fault = False
    g_den_1 = si_dP_exc_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    y_si_out = (((0.0649109093420207 * si_Q_pulp_raw) * si_dP_exc_raw) * abs((((si_dP_exc_raw - (0.3383334553898627 * si_dP_fric_raw))) / g_den_1)))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 0.2777777777777778)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 6408.557999999999:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_Q_pulp: float, in_dP_exc: float, in_dP_fric: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_Q_pulp, in_dP_exc, in_dP_fric)
