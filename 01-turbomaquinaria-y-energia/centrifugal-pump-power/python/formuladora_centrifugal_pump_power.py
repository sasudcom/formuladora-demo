"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_centrifugal_pump_power.py
Caso: centrifugal_pump_power | SHA-256 Expediente: d0408d6dd1bfb7719aae2a439dfb003c8b249f1f575acf0ff6b80dbacc842640

Códigos de calidad (`quality_code`):
  0 = OK
  1 = NAN_OR_INF_HOLD
  2 = OUT_OF_RANGE_EXTRAPOLATED (extrapolación evaluada con advertencia)
  3 = DOMAIN_GUARD_HOLD
  4 = DT_MISMATCH_HOLD
  5 = NULL_STATE_ERR
"""

from __future__ import annotations

from dataclasses import dataclass, field
import math

DOSSIER_SHA256 = 'd0408d6dd1bfb7719aae2a439dfb003c8b249f1f575acf0ff6b80dbacc842640'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 16724.667415888507
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'extrapolate_warn'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_D: float, in_Q: float, in_delta_p: float, in_n: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_D = float(in_D)
    if not math.isfinite(in_D):
        return state.last_valid_out, 1
    in_Q = float(in_Q)
    if not math.isfinite(in_Q):
        return state.last_valid_out, 1
    in_delta_p = float(in_delta_p)
    if not math.isfinite(in_delta_p):
        return state.last_valid_out, 1
    in_n = float(in_n)
    if not math.isfinite(in_n):
        return state.last_valid_out, 1
    input_out_of_range = ((in_D < 0.22744901227713013 or in_D > 0.4803827465598631) or (in_Q < 0.0042927227674676655 or in_Q > 0.709233564318794) or (in_delta_p < 8062.969747860198 or in_delta_p > 583180.9166566945) or (in_n < 19.614271962919574 or in_n > 58.36533601810979))
    si_D_raw = in_D
    si_Q_raw = in_Q
    si_delta_p_raw = in_delta_p
    si_n_raw = in_n
    state.initialized = True
    domain_fault = False
    g_den_1 = ((si_D_raw * si_D_raw * si_D_raw) * si_n_raw)
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_pw_2 = (17.74543587775192 - (((118.33316719148597 * si_Q_raw)) / g_den_1))
    g_den_3 = ((si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw) * (si_n_raw * si_n_raw * si_n_raw))
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    y_si_out = ((si_Q_raw * si_delta_p_raw) * (1.5310710834108923 - ((((si_Q_raw * si_Q_raw * si_Q_raw) * (g_pw_2 * g_pw_2 * g_pw_2))) / g_den_3)))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 460541791745.7853:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_D: float, in_Q: float, in_delta_p: float, in_n: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_D, in_Q, in_delta_p, in_n)
