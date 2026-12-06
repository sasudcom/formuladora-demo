"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_nasa_airfoil_ml_distilled.py
Caso: nasa_airfoil_ml_distilled | SHA-256 Expediente: bf951bd273ca9ddfc8cc9e94ccb9d42b8c5dc819b9d131fb850631914727c516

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

DOSSIER_SHA256 = 'bf951bd273ca9ddfc8cc9e94ccb9d42b8c5dc819b9d131fb850631914727c516'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 126.37366397344483
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'extrapolate_warn'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_U_inf: float, in_alpha: float, in_c: float, in_delta_star: float, in_f: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_U_inf = float(in_U_inf)
    if not math.isfinite(in_U_inf):
        return state.last_valid_out, 1
    in_alpha = float(in_alpha)
    if not math.isfinite(in_alpha):
        return state.last_valid_out, 1
    in_c = float(in_c)
    if not math.isfinite(in_c):
        return state.last_valid_out, 1
    in_delta_star = float(in_delta_star)
    if not math.isfinite(in_delta_star):
        return state.last_valid_out, 1
    in_f = float(in_f)
    if not math.isfinite(in_f):
        return state.last_valid_out, 1
    input_out_of_range = ((in_U_inf < 31.304 or in_U_inf > 71.696) or (in_alpha < -0.222 or in_alpha > 22.422) or (in_c < 0.023368 or in_c > 0.230632) or (in_delta_star < 0.000200341 or in_delta_star > 0.05899140618) or (in_f < 2.0 or in_f > 20198.0))
    si_U_inf_raw = in_U_inf
    si_alpha_raw = (in_alpha * 0.017453292519943295)
    si_c_raw = in_c
    si_delta_star_raw = in_delta_star
    si_f_raw = in_f
    state.initialized = True
    domain_fault = False
    g_den_1 = si_delta_star_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    t_ssa_0 = ((si_c_raw) / g_den_1)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    g_den_2 = si_U_inf_raw
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_lg_3 = (((si_c_raw * si_f_raw)) / g_den_2)
    if (not math.isfinite(g_lg_3)) or g_lg_3 <= 1e-18:
        domain_fault = True; g_lg_3 = 1.0
    t_ssa_1 = math.log(g_lg_3)
    if not math.isfinite(t_ssa_1):
        domain_fault = True
    g_sq_4 = t_ssa_0
    if (not math.isfinite(g_sq_4)) or g_sq_4 < (-1e-12):
        domain_fault = True; g_sq_4 = 0.0
    elif g_sq_4 < 0.0:
        g_sq_4 = 0.0
    g_pw_5 = (si_alpha_raw - 11.514418101607061)
    g_pw_6 = (t_ssa_1 + (2.135736953878609 * si_alpha_raw))
    y_si_out = ((((math.sqrt(g_sq_4) + (g_pw_5 * g_pw_5)) - (t_ssa_1 * t_ssa_1)) - (0.12506807404424666 * t_ssa_0)) - ((6.948060763284881 * si_alpha_raw) * (g_pw_6 * g_pw_6)))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < -104555680.44843525 or out_plant > 140467894.4962294:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_U_inf: float, in_alpha: float, in_c: float, in_delta_star: float, in_f: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_U_inf, in_alpha, in_c, in_delta_star, in_f)
