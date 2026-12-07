"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_fem_wind_foundation_mr_c.py
Caso: fem_wind_foundation_mr_c | SHA-256 Expediente: a6d27baa1d1579e139e0e903e8b785151f04d8ae5ed9695923b8a5f21b517526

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

DOSSIER_SHA256 = 'a6d27baa1d1579e139e0e903e8b785151f04d8ae5ed9695923b8a5f21b517526'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 1.5649400434
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'extrapolate_warn'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_Dbot: float, in_Esoil: float, in_H1: float, in_N: float, in_ecc: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_Dbot = float(in_Dbot)
    if not math.isfinite(in_Dbot):
        return state.last_valid_out, 1
    in_Esoil = float(in_Esoil)
    if not math.isfinite(in_Esoil):
        return state.last_valid_out, 1
    in_H1 = float(in_H1)
    if not math.isfinite(in_H1):
        return state.last_valid_out, 1
    in_N = float(in_N)
    if not math.isfinite(in_N):
        return state.last_valid_out, 1
    in_ecc = float(in_ecc)
    if not math.isfinite(in_ecc):
        return state.last_valid_out, 1
    input_out_of_range = ((in_Dbot < 16.94 or in_Dbot > 23.06) or (in_Esoil < 24.0644806 or in_Esoil > 119.4874594) or (in_H1 < 0.792 or in_H1 > 1.608) or (in_N < 1976.0916532 or in_N > 4414.7430268) or (in_ecc < 0.0 or in_ecc > 26.26))
    si_Dbot_raw = in_Dbot
    si_Esoil_raw = (in_Esoil * 1000000.0)
    si_H1_raw = in_H1
    si_N_raw = (in_N * 1000.0)
    si_ecc_raw = in_ecc
    state.initialized = True
    domain_fault = False
    t_ssa_0 = ((si_Dbot_raw) / 20.0)
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    t_ssa_1 = ((si_ecc_raw) / 15.49095)
    if not math.isfinite(t_ssa_1):
        domain_fault = True
    g_sq_1 = (si_Dbot_raw * si_Dbot_raw)
    g_pw_2 = (t_ssa_0 + (0.1685456674398669 * t_ssa_1))
    g_sq_3 = (g_pw_2 * g_pw_2)
    t_ssa_2 = ((((g_sq_1 * g_sq_1) * (g_sq_3 * g_sq_3))) / 160000.0)
    if not math.isfinite(t_ssa_2):
        domain_fault = True
    t_ssa_3 = (t_ssa_1 * ((((si_N_raw) / 2000000.0) + (((0.10018521561894422 * (si_N_raw * si_N_raw))) / 4000000000000.0)) - (((0.18765971815816077 * si_Esoil_raw)) / 70386850.0)))
    if not math.isfinite(t_ssa_3):
        domain_fault = True
    t_ssa_4 = (t_ssa_3 + (0.04206567266386643 * t_ssa_2))
    if not math.isfinite(t_ssa_4):
        domain_fault = True
    g_lg_4 = t_ssa_0
    if (not math.isfinite(g_lg_4)) or g_lg_4 <= 1e-18:
        domain_fault = True; g_lg_4 = 1.0
    g_lg_5 = ((si_H1_raw) / 1.2)
    if (not math.isfinite(g_lg_5)) or g_lg_5 <= 1e-18:
        domain_fault = True; g_lg_5 = 1.0
    y_si_out = (((1427564.0971400049 * t_ssa_3) + (60051.44401697947 * t_ssa_2)) - ((142071.95046135387 * t_ssa_4) * ((t_ssa_4 * math.log(g_lg_4)) + math.log(g_lg_5))))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000000.0)
    if (not math.isfinite(out_plant)) or out_plant < -1032343.2268 or out_plant > 7048034.742799999:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_Dbot: float, in_Esoil: float, in_H1: float, in_N: float, in_ecc: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_Dbot, in_Esoil, in_H1, in_N, in_ecc)
