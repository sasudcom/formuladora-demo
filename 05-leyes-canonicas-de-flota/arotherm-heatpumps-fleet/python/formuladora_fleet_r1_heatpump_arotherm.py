"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
Módulo Python Autocontenido de Flota: formuladora_fleet_r1_heatpump_arotherm.py
Caso: r1_heatpump_arotherm | SHA-256 Expediente Flota: 36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de
"""
from __future__ import annotations
from dataclasses import dataclass
import math

DOSSIER_SHA256 = "36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de"
SHADOW_LOSS_MODE = "mse"
QUALITY_OK = 0
QUALITY_NAN_OR_INF_HOLD = 1
QUALITY_OUT_OF_RANGE_HOLD = 2
QUALITY_DOMAIN_GUARD_HOLD = 3
QUALITY_PARAM_OUT_OF_RANGE_HOLD = 6
QUALITY_STRUCTURAL_DISCREPANCY_WARN = 7
QUALITY_PARAM_PRIOR_EXTRAP_WARN = 8

@dataclass
class AssetParams:
    c_comp: float = 0.27004734101621497

@dataclass
class FleetModelState:
    last_valid_out: float = 596.1500000000001
    initialized: bool = False
    shadow_ewma_resid_sq_si: float = 0.0
    shadow_ewma_resid_si: float = 0.0
    shadow_n_obs: int = 0

def step(state: FleetModelState, params: AssetParams, in_Q_heat: float, in_T_flow: float, in_T_outside: float, in_P_nom: float, y_meas_plant: float | None = None) -> tuple[float, int, float]:
    if not math.isfinite(in_Q_heat) or not math.isfinite(in_T_flow) or not math.isfinite(in_T_outside) or not math.isfinite(in_P_nom) or not math.isfinite(params.c_comp):
        return state.last_valid_out, QUALITY_NAN_OR_INF_HOLD, 0.0
    param_prior_extrap = False
    input_out_of_range = False
    if (params.c_comp < 0.1835307511264101 or params.c_comp > 0.4003501172390231):
        return state.last_valid_out, QUALITY_PARAM_OUT_OF_RANGE_HOLD, 0.0
    param_prior_extrap = bool((params.c_comp < 0.23100534973243392 or params.c_comp > 0.4003501172390231))
    if (in_Q_heat < 560.9 or in_Q_heat > 7279.0) or (in_T_flow < 17.30000000000001 or in_T_flow > 54.18000000000001) or (in_T_outside < -8.480000000000018 or in_T_outside > 19.180000000000007) or (in_P_nom < 5000.0 or in_P_nom > 10000.0):
        return state.last_valid_out, QUALITY_OUT_OF_RANGE_HOLD, 0.0
    si_Q_heat_raw = in_Q_heat
    si_T_flow_raw = (in_T_flow + 273.15)
    si_T_outside_raw = (in_T_outside + 273.15)
    si_P_nom_raw = in_P_nom
    if not (si_T_flow_raw > si_T_outside_raw):
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    kp_si_c_comp = params.c_comp
    domain_fault = False
    g_den_1 = si_P_nom_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    g_den_2 = si_T_outside_raw
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_rpb_3 = ((si_T_flow_raw) / g_den_2)
    if (not math.isfinite(g_rpb_3)) or g_rpb_3 <= 1.0e-18:
        domain_fault = True; g_rpb_3 = 1.0
    if abs((5.0) * math.log(g_rpb_3)) > 80.0:
        domain_fault = True; g_rpb_3 = 1.0
    y_si_out = (((0.020334989618151385 * si_P_nom_raw) + (((0.07428540840113035 * (si_Q_heat_raw * si_Q_heat_raw))) / g_den_1)) + ((si_Q_heat_raw * kp_si_c_comp) * (math.pow(g_rpb_3, 5.0) - 1.0)))
    if domain_fault or not math.isfinite(y_si_out):
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    y_plant = y_si_out
    if (not math.isfinite(y_plant)) or y_plant < 0.0 or y_plant > 8120.422197271595:
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    state.initialized = True
    state.last_valid_out = y_plant
    q = QUALITY_PARAM_PRIOR_EXTRAP_WARN if param_prior_extrap else (QUALITY_OUT_OF_RANGE_HOLD if input_out_of_range else QUALITY_OK)
    ratio = 0.0
    if y_meas_plant is not None and math.isfinite(y_meas_plant):
        ym_si = y_meas_plant
        r_si = ym_si - y_si_out
        a = 0.05
        if state.shadow_n_obs == 0:
            state.shadow_ewma_resid_sq_si = r_si * r_si
            state.shadow_ewma_resid_si = r_si
        else:
            state.shadow_ewma_resid_sq_si = (1.0 - a) * state.shadow_ewma_resid_sq_si + a * (r_si * r_si)
            state.shadow_ewma_resid_si = (1.0 - a) * state.shadow_ewma_resid_si + a * r_si
        state.shadow_n_obs += 1
        ratio = math.sqrt(state.shadow_ewma_resid_sq_si) / 50.3684300952121
        if state.shadow_n_obs >= 20 and ratio > 2.2:
            q = QUALITY_STRUCTURAL_DISCREPANCY_WARN
    return y_plant, q, ratio
