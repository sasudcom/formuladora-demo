"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_concrete_strength_uci165.py
Caso: concrete_strength_uci165 | SHA-256 Expediente: aec8bf8755088445bbb8dc8dcc7b12e2004081da32e33db37a1bf5b56789f9c2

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

DOSSIER_SHA256 = 'aec8bf8755088445bbb8dc8dcc7b12e2004081da32e33db37a1bf5b56789f9c2'
NOMINAL_DT_S = 1.0
SAFE_DEFAULT_OUT = 32.96
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'extrapolate_warn'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_Age: float, in_Cement: float, in_Fly_Ash: float, in_Slag: float, in_Water: float, dt_scan_s: float = 1.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_Age = float(in_Age)
    if not math.isfinite(in_Age):
        return state.last_valid_out, 1
    in_Cement = float(in_Cement)
    if not math.isfinite(in_Cement):
        return state.last_valid_out, 1
    in_Fly_Ash = float(in_Fly_Ash)
    if not math.isfinite(in_Fly_Ash):
        return state.last_valid_out, 1
    in_Slag = float(in_Slag)
    if not math.isfinite(in_Slag):
        return state.last_valid_out, 1
    in_Water = float(in_Water)
    if not math.isfinite(in_Water):
        return state.last_valid_out, 1
    input_out_of_range = ((in_Age < 0.0 or in_Age > 368.64) or (in_Cement < 97.74 or in_Cement > 532.26) or (in_Fly_Ash < 0.0 or in_Fly_Ash > 202.101) or (in_Slag < 0.0 or in_Slag > 362.99399999999997) or (in_Water < 120.548 or in_Water > 248.252))
    si_Age_raw = (in_Age * 86400.0)
    si_Cement_raw = in_Cement
    si_Fly_Ash_raw = in_Fly_Ash
    si_Slag_raw = in_Slag
    si_Water_raw = in_Water
    state.initialized = True
    domain_fault = False
    g_sq_1 = ((si_Age_raw) / 2419200.0)
    if (not math.isfinite(g_sq_1)) or g_sq_1 < (-1e-12):
        domain_fault = True; g_sq_1 = 0.0
    elif g_sq_1 < 0.0:
        g_sq_1 = 0.0
    g_ex_2 = (-((1.1579294839941203 * math.sqrt(g_sq_1))))
    if (not math.isfinite(g_ex_2)) or abs(g_ex_2) > 80.0:
        domain_fault = True; g_ex_2 = 0.0
    g_den_3 = ((si_Cement_raw + (0.5852999193875796 * si_Fly_Ash_raw)) + (0.7642292806443151 * si_Slag_raw))
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    g_ex_4 = (((-((2.323077391679051 * si_Water_raw)))) / g_den_3)
    if (not math.isfinite(g_ex_4)) or abs(g_ex_4) > 80.0:
        domain_fault = True; g_ex_4 = 0.0
    y_si_out = ((175803175.88757226 * (1.0 - math.exp(g_ex_2))) * math.exp(g_ex_4))
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1000000.0)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 82750000.0:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, (2 if input_out_of_range else 0)


def evaluate(in_Age: float, in_Cement: float, in_Fly_Ash: float, in_Slag: float, in_Water: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_Age, in_Cement, in_Fly_Ash, in_Slag, in_Water)
