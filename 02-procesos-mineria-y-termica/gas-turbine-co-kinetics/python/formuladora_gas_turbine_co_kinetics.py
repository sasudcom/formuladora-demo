"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_gas_turbine_co_kinetics.py
Caso: gas_turbine_co_kinetics | SHA-256 Expediente: d13be89eaca8f30a87e9a0a01f1c3bd0b29ea76e536d75958c6c153f7161b37e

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

DOSSIER_SHA256 = 'd13be89eaca8f30a87e9a0a01f1c3bd0b29ea76e536d75958c6c153f7161b37e'
NOMINAL_DT_S = 3600.0
SAFE_DEFAULT_OUT = 1.5242
IS_STATEFUL = False
OUT_OF_RANGE_POLICY = 'hold'


@dataclass
class FormuladoraState:
    initialized: bool = False
    last_valid_out: float = SAFE_DEFAULT_OUT


def init_state(safe_default: float = SAFE_DEFAULT_OUT) -> FormuladoraState:
    clean_def = float(safe_default) if math.isfinite(float(safe_default)) else SAFE_DEFAULT_OUT
    return FormuladoraState(initialized=False, last_valid_out=clean_def)


def step(state: FormuladoraState, in_AP: float, in_AT: float, in_TAT: float, in_TEY: float, in_TIT: float, dt_scan_s: float = 3600.0, reset: bool = False) -> tuple[float, int]:
    if state is None:
        return SAFE_DEFAULT_OUT, 5
    if not math.isfinite(state.last_valid_out):
        state.last_valid_out = SAFE_DEFAULT_OUT
    in_AP = float(in_AP)
    if not math.isfinite(in_AP):
        return state.last_valid_out, 1
    in_AT = float(in_AT)
    if not math.isfinite(in_AT):
        return state.last_valid_out, 1
    in_TAT = float(in_TAT)
    if not math.isfinite(in_TAT):
        return state.last_valid_out, 1
    in_TEY = float(in_TEY)
    if not math.isfinite(in_TEY):
        return state.last_valid_out, 1
    in_TIT = float(in_TIT)
    if not math.isfinite(in_TIT):
        return state.last_valid_out, 1
    if in_AP < 985.3665 or in_AP > 1034.6835:
        return state.last_valid_out, 2
    if in_AT < -0.05654149999999847 or in_AT > 35.27539149999998:
        return state.last_valid_out, 2
    if in_TAT < 512.0684 or in_TAT > 550.9916000000001:
        return state.last_valid_out, 2
    if in_TEY < 99.4256 or in_TEY > 175.35440000000003:
        return state.last_valid_out, 2
    if in_TIT < 999.7999999999998 or in_TIT > 1101.7999999999997:
        return state.last_valid_out, 2
    si_AP_raw = (in_AP * 100.0)
    si_AT_raw = (in_AT + 273.15)
    si_TAT_raw = (in_TAT + 273.15)
    si_TEY_raw = (in_TEY * 3600000000.0)
    si_TIT_raw = (in_TIT + 273.15)
    state.initialized = True
    domain_fault = False
    g_sq_1 = (si_AP_raw * si_AP_raw)
    g_den_2 = si_TAT_raw
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_sq_3 = (si_AT_raw * si_AT_raw)
    g_sq_4 = (si_TEY_raw * si_TEY_raw)
    g_den_5 = (((((g_sq_3 * g_sq_3) * (si_TAT_raw * si_TAT_raw * si_TAT_raw)) * (g_sq_4 * g_sq_4)) * (si_TIT_raw * si_TIT_raw * si_TIT_raw)) * 1.0521914554515456e+20)
    if (not math.isfinite(g_den_5)) or abs(g_den_5) <= 1e-15:
        domain_fault = True; g_den_5 = 1.0
    y_si_out = ((((((((1.5513896812107383e-05 * (g_sq_1 * g_sq_1)) * 7204048243.867874) * 557523050.4304639) * 5.379907015547487e+46) * 2525735250.1316247) * ((((si_TEY_raw) / 481608000000.0) - 6.674093075771534) - (((823.04 * ((((0.45131926392398086 * (si_TEY_raw * si_TEY_raw * si_TEY_raw))) / 1.1170717711390771e+35) - 6.223291587917766))) / g_den_2)))) / g_den_5)
    if not math.isfinite(y_si_out):
        domain_fault = True
    if domain_fault:
        return state.last_valid_out, 3
    out_plant = (y_si_out / 1e-06)
    if (not math.isfinite(out_plant)) or out_plant < 0.0 or out_plant > 264.61606245:
        return state.last_valid_out, 3
    state.last_valid_out = out_plant
    return out_plant, 0


def evaluate(in_AP: float, in_AT: float, in_TAT: float, in_TEY: float, in_TIT: float, safe_default: float = SAFE_DEFAULT_OUT) -> tuple[float, int]:
    st = init_state(safe_default)
    return step(st, in_AP, in_AT, in_TAT, in_TEY, in_TIT)
