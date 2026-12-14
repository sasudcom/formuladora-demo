"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_fem_wind_foundation_mr_c.py
Caso: fem_wind_foundation_mr_c | SHA-256 Expediente: 6cce0cd49d212710b4f957856704d3eb1ca4f8cc14fcabc27b0456e0da64dfac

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

DOSSIER_SHA256 = '6cce0cd49d212710b4f957856704d3eb1ca4f8cc14fcabc27b0456e0da64dfac'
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


def step(state: FormuladoraState, in_Dbot: float, in_Econc: float, in_Esoil: float, in_H1: float, in_N: float, in_ecc: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_Dbot = float(in_Dbot)
    if not math.isfinite(in_Dbot):
        return state.last_valid_out, 1
    in_Econc = float(in_Econc)
    if not math.isfinite(in_Econc):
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
    input_out_of_range = ((in_Dbot < 16.94 or in_Dbot > 23.06) or (in_Econc < 29930.0 or in_Econc > 37070.0) or (in_Esoil < 24.0644806 or in_Esoil > 119.4874594) or (in_H1 < 0.792 or in_H1 > 1.608) or (in_N < 1976.0916532 or in_N > 4414.7430268) or (in_ecc < 0.0 or in_ecc > 26.26))
    si_Dbot_raw = in_Dbot
    si_Econc_raw = (in_Econc * 1000000.0)
    si_Esoil_raw = (in_Esoil * 1000000.0)
    si_H1_raw = in_H1
    si_N_raw = (in_N * 1000.0)
    si_ecc_raw = in_ecc
    state.initialized = True
    domain_fault = False
    g_den_1 = si_H1_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_rpb_2 = ((si_Dbot_raw) / g_den_1)
    if (not math.isfinite(g_rpb_2)) or g_rpb_2 <= 1.0e-18:
        domain_fault = True; g_rpb_2 = 1.0
    if abs((0.11757524172561329) * math.log(g_rpb_2)) > 80.0:
        domain_fault = True; g_rpb_2 = 1.0
    g_den_3 = si_Esoil_raw
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    g_rpb_4 = ((si_Econc_raw) / g_den_3)
    if (not math.isfinite(g_rpb_4)) or g_rpb_4 <= 1.0e-18:
        domain_fault = True; g_rpb_4 = 1.0
    if abs((0.07092112627413583) * math.log(g_rpb_4)) > 80.0:
        domain_fault = True; g_rpb_4 = 1.0
    y_si_out = (((si_N_raw * math.pow(g_rpb_2, 0.11757524172561329)) * math.pow(g_rpb_4, 0.07092112627413583)) * ((0.020859125773922464 + (0.02076684569380003 * si_ecc_raw)) + (3.922714386486344e-05 * (si_ecc_raw * si_ecc_raw))))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000000.0)
    if (not math.isfinite(out_plant)) or out_plant < -1032343.2268 or out_plant > 7048034.742799999:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_Dbot: float, in_Econc: float, in_Esoil: float, in_H1: float, in_N: float, in_ecc: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_Dbot, in_Econc, in_Esoil, in_H1, in_N, in_ecc)
