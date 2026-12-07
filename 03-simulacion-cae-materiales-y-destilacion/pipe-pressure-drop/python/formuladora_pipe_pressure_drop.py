"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_pipe_pressure_drop.py
Caso: pipe_pressure_drop | SHA-256 Expediente: e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4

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

DOSSIER_SHA256 = 'e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 36191.179062585805
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'extrapolate_warn'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_D: float, in_L: float, in_Q: float, in_epsilon: float, in_mu: float, in_rho: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_D = float(in_D)
    if not math.isfinite(in_D):
        return state.last_valid_out, 1
    in_L = float(in_L)
    if not math.isfinite(in_L):
        return state.last_valid_out, 1
    in_Q = float(in_Q)
    if not math.isfinite(in_Q):
        return state.last_valid_out, 1
    in_epsilon = float(in_epsilon)
    if not math.isfinite(in_epsilon):
        return state.last_valid_out, 1
    in_mu = float(in_mu)
    if not math.isfinite(in_mu):
        return state.last_valid_out, 1
    in_rho = float(in_rho)
    if not math.isfinite(in_rho):
        return state.last_valid_out, 1
    input_out_of_range = ((in_D < 0.08209265177519705 or in_D > 0.19931871516034605) or (in_L < 59.883095170606936 or in_L > 236.8069262961379) or (in_Q < 0.002360670473285864 or in_Q > 0.12406423807453913) or (in_epsilon < 4.9634636555953295e-06 or in_epsilon > 0.0004016147304611585) or (in_mu < 0.000526163018492251 or in_mu > 0.005362109186285448) or (in_rho < 876.771217020281 or in_rho > 1065.906550807288))
    si_D_raw = in_D
    si_L_raw = in_L
    si_Q_raw = in_Q
    si_epsilon_raw = in_epsilon
    si_mu_raw = in_mu
    si_rho_raw = in_rho
    state.initialized = True
    domain_fault = False
    g_den_1 = (si_Q_raw * si_rho_raw)
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_rpb_2 = (((si_D_raw * si_mu_raw)) / g_den_1)
    if (not math.isfinite(g_rpb_2)) or g_rpb_2 <= 1.0e-18:
        domain_fault = True; g_rpb_2 = 1.0
    if abs((0.9824140205184129) * math.log(g_rpb_2)) > 80.0:
        domain_fault = True; g_rpb_2 = 1.0
    g_den_3 = si_D_raw
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    g_rpb_4 = ((si_epsilon_raw) / g_den_3)
    if (not math.isfinite(g_rpb_4)) or g_rpb_4 <= 1.0e-18:
        domain_fault = True; g_rpb_4 = 1.0
    if abs((1.0978774702409912) * math.log(g_rpb_4)) > 80.0:
        domain_fault = True; g_rpb_4 = 1.0
    g_lg_5 = ((4.4001078547774295 * math.pow(g_rpb_2, 0.9824140205184129)) + (0.19854280883643977 * math.pow(g_rpb_4, 1.0978774702409912)))
    if (not math.isfinite(g_lg_5)) or g_lg_5 <= 1e-18:
        domain_fault = True; g_lg_5 = 1.0
    g_pw_6 = math.log(g_lg_5)
    g_den_7 = ((si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw) * (g_pw_6 * g_pw_6))
    if (not math.isfinite(g_den_7)) or abs(g_den_7) <= 1e-15:
        domain_fault = True; g_den_7 = 1.0
    y_si_out = (((((1.3578468268803285 * si_L_raw) * si_rho_raw) * (si_Q_raw * si_Q_raw))) / g_den_7)
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 338374191757.7281:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_D: float, in_L: float, in_Q: float, in_epsilon: float, in_mu: float, in_rho: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_D, in_L, in_Q, in_epsilon, in_mu, in_rho)
