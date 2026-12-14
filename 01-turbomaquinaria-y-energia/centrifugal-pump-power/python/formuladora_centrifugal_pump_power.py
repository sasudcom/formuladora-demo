"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_centrifugal_pump_power.py
Caso: centrifugal_pump_power | SHA-256 Expediente: 90caf6e0839ff60778e0e6c386d72edb1363dfde7af22b1b69c40e17abcfe15a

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

DOSSIER_SHA256 = '90caf6e0839ff60778e0e6c386d72edb1363dfde7af22b1b69c40e17abcfe15a'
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


def step(state: FormuladoraState, in_D: float, in_Q: float, in_delta_p: float, in_mu: float, in_n: float, in_rho: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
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
    in_mu = float(in_mu)
    if not math.isfinite(in_mu):
        return state.last_valid_out, 1
    in_n = float(in_n)
    if not math.isfinite(in_n):
        return state.last_valid_out, 1
    in_rho = float(in_rho)
    if not math.isfinite(in_rho):
        return state.last_valid_out, 1
    input_out_of_range = ((in_D < 0.22744901227713013 or in_D > 0.4803827465598631) or (in_Q < 0.0042927227674676655 or in_Q > 0.709233564318794) or (in_delta_p < 8062.969747860198 or in_delta_p > 583180.9166566945) or (in_mu < 0.00048626454507695604 or in_mu > 0.0077551260430908445) or (in_n < 19.614271962919574 or in_n > 58.36533601810979) or (in_rho < 846.5396935614529 or in_rho > 1083.8319846615668))
    si_D_raw = in_D
    si_Q_raw = in_Q
    si_delta_p_raw = in_delta_p
    si_mu_raw = in_mu
    si_n_raw = in_n
    si_rho_raw = in_rho
    state.initialized = True
    domain_fault = False
    g_den_1 = si_n_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    t_ssa_0 = ((1.0) / g_den_1)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    g_den_2 = ((si_D_raw * si_D_raw) * si_rho_raw)
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_rpb_3 = (((t_ssa_0 * si_mu_raw)) / g_den_2)
    if (not math.isfinite(g_rpb_3)) or g_rpb_3 <= 1.0e-18:
        domain_fault = True; g_rpb_3 = 1.0
    if abs((1.191615511045588) * math.log(g_rpb_3)) > 80.0:
        domain_fault = True; g_rpb_3 = 1.0
    g_den_4 = (si_D_raw * si_D_raw * si_D_raw)
    if (not math.isfinite(g_den_4)) or abs(g_den_4) <= 1e-15:
        domain_fault = True; g_den_4 = 1.0
    g_pw_5 = (0.07183270806178202 - (((t_ssa_0 * si_Q_raw)) / g_den_4))
    y_si_out = (((si_Q_raw * si_delta_p_raw) * ((1.1855663260548381 + (144476.30101797986 * math.pow(g_rpb_3, 1.191615511045588))) + (112.28930465079809 * (g_pw_5 * g_pw_5)))) + (((0.0025144405710794417 * si_rho_raw) * (si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw)) * (si_n_raw * si_n_raw * si_n_raw)))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 460541791745.7853:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_D: float, in_Q: float, in_delta_p: float, in_mu: float, in_n: float, in_rho: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_D, in_Q, in_delta_p, in_mu, in_n, in_rho)
