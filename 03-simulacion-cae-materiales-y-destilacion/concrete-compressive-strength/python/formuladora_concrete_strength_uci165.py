"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
Módulo Python Determinista Autocontenido: formuladora_concrete_strength_uci165.py
Caso: concrete_strength_uci165 | SHA-256 Expediente: 07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03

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

DOSSIER_SHA256 = '07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03'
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
    input_out_of_range = ((in_Age < 0.5 or in_Age > 368.64) or (in_Cement < 97.74 or in_Cement > 532.26) or (in_Fly_Ash < 0.0 or in_Fly_Ash > 202.101) or (in_Slag < 0.0 or in_Slag > 362.99399999999997) or (in_Water < 120.548 or in_Water > 248.252))
    si_Age_raw = (in_Age * 86400.0)
    si_Cement_raw = in_Cement
    si_Fly_Ash_raw = in_Fly_Ash
    si_Slag_raw = in_Slag
    si_Water_raw = in_Water
    state.initialized = True
    domain_fault = False
    t_ssa_0 = ((si_Cement_raw + (0.576753060641148 * si_Fly_Ash_raw)) + (0.7457829282053078 * si_Slag_raw))
    if not math.isfinite(t_ssa_0):
        domain_fault = True
    g_den_1 = (t_ssa_0 + si_Water_raw)
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_rpb_2 = ((t_ssa_0) / g_den_1)
    if (not math.isfinite(g_rpb_2)) or g_rpb_2 <= 1.0e-18:
        domain_fault = True; g_rpb_2 = 1.0
    if abs((3.463700502537962) * math.log(g_rpb_2)) > 80.0:
        domain_fault = True; g_rpb_2 = 1.0
    g_den_3 = si_Age_raw
    if (not math.isfinite(g_den_3)) or abs(g_den_3) <= 1e-15:
        domain_fault = True; g_den_3 = 1.0
    g_sq_4 = ((2419200.0) / g_den_3)
    if (not math.isfinite(g_sq_4)) or g_sq_4 < (-1e-12):
        domain_fault = True; g_sq_4 = 0.0
    elif g_sq_4 < 0.0:
        g_sq_4 = 0.0
    g_ex_5 = (-((0.4487741833779071 * math.sqrt(g_sq_4))))
    if (not math.isfinite(g_ex_5)) or abs(g_ex_5) > 80.0:
        domain_fault = True; g_ex_5 = 0.0
    y_si_out = ((244417947.31569383 * math.pow(g_rpb_2, 3.463700502537962)) * math.exp(g_ex_5))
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
