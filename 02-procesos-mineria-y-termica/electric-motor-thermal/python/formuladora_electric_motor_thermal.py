"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_electric_motor_thermal.py
Caso: electric_motor_thermal | SHA-256 Expediente: 640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7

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

DOSSIER_SHA256 = '640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 328.2405129218611
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_G_base: float, in_G_forced: float, in_I: float, in_P_other: float, in_R_amb: float, in_T_amb: float, in_alpha_R: float, in_v_air: float, in_v_rated: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_G_base = float(in_G_base)
    if not math.isfinite(in_G_base):
        return state.last_valid_out, 1
    in_G_forced = float(in_G_forced)
    if not math.isfinite(in_G_forced):
        return state.last_valid_out, 1
    in_I = float(in_I)
    if not math.isfinite(in_I):
        return state.last_valid_out, 1
    in_P_other = float(in_P_other)
    if not math.isfinite(in_P_other):
        return state.last_valid_out, 1
    in_R_amb = float(in_R_amb)
    if not math.isfinite(in_R_amb):
        return state.last_valid_out, 1
    in_T_amb = float(in_T_amb)
    if not math.isfinite(in_T_amb):
        return state.last_valid_out, 1
    in_alpha_R = float(in_alpha_R)
    if not math.isfinite(in_alpha_R):
        return state.last_valid_out, 1
    in_v_air = float(in_v_air)
    if not math.isfinite(in_v_air):
        return state.last_valid_out, 1
    in_v_rated = float(in_v_rated)
    if not math.isfinite(in_v_rated):
        return state.last_valid_out, 1
    if in_G_base < 13.30881152067624 or in_G_base > 30.044996917038:
        return state.last_valid_out, 2
    if in_G_forced < 8.848452194757376 or in_G_forced > 24.05955601171358:
        return state.last_valid_out, 2
    if in_I < 19.06315148535733 or in_I > 107.29233547232698:
        return state.last_valid_out, 2
    if in_P_other < 32.39180208382084 or in_P_other > 284.99951169414066:
        return state.last_valid_out, 2
    if in_R_amb < 0.10057918982051407 or in_R_amb > 0.3434387822325281:
        return state.last_valid_out, 2
    if in_T_amb < 277.15114445122185 or in_T_amb > 316.62744287924494:
        return state.last_valid_out, 2
    if in_alpha_R < 0.003760930764531976 or in_alpha_R > 0.004089731469531424:
        return state.last_valid_out, 2
    if in_v_air < 0.376147988821371 or in_v_air > 6.1230628031716545:
        return state.last_valid_out, 2
    if in_v_rated < 1.9859392952271244 or in_v_rated > 5.099629853816524:
        return state.last_valid_out, 2
    si_G_base_raw = in_G_base
    si_G_forced_raw = in_G_forced
    si_I_raw = in_I
    si_P_other_raw = in_P_other
    si_R_amb_raw = in_R_amb
    si_T_amb_raw = in_T_amb
    si_alpha_R_raw = in_alpha_R
    si_v_air_raw = in_v_air
    si_v_rated_raw = in_v_rated
    state.initialized = True
    domain_fault = False
    t_ssa_0 = (si_R_amb_raw * (si_I_raw * si_I_raw))
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    g_den_1 = si_v_rated_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_rpb_2 = ((si_v_air_raw) / g_den_1)
    if (not math.isfinite(g_rpb_2)) or g_rpb_2 <= 1.0e-18:
        domain_fault = True; g_rpb_2 = 1.0
    if abs((0.7143305079728175) * math.log(g_rpb_2)) > 80.0:
        domain_fault = True; g_rpb_2 = 1.0
    g_den_3 = ((1.1032986092367452 * si_G_base_raw) + ((1.11206932807287 * si_G_forced_raw) * math.pow(g_rpb_2, 0.7143305079728175)))
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    t_ssa_1 = ((1.0) / g_den_3)
    if not math.isfinite(t_ssa_1):
        domain_fault = True
    y_si_out = (si_T_amb_raw + ((t_ssa_1 * (1.0 + (((2.238842774533931 * t_ssa_0) * t_ssa_1) * si_alpha_R_raw))) * (t_ssa_0 + (0.9890919449577233 * si_P_other_raw))))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = y_si_out
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 1161.50160759541:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_G_base: float, in_G_forced: float, in_I: float, in_P_other: float, in_R_amb: float, in_T_amb: float, in_alpha_R: float, in_v_air: float, in_v_rated: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_G_base, in_G_forced, in_I, in_P_other, in_R_amb, in_T_amb, in_alpha_R, in_v_air, in_v_rated)
