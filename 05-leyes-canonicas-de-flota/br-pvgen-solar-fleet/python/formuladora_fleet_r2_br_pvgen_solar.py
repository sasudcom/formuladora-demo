"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
Módulo Python Autocontenido de Flota: formuladora_fleet_r2_br_pvgen_solar.py
Caso: r2_br_pvgen_solar | SHA-256 Expediente Flota: adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d
"""
from __future__ import annotations
from dataclasses import dataclass
import math

DOSSIER_SHA256 = "adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d"
SHADOW_LOSS_MODE = "log_relative"
QUALITY_OK = 0
QUALITY_NAN_OR_INF_HOLD = 1
QUALITY_OUT_OF_RANGE_HOLD = 2
QUALITY_DOMAIN_GUARD_HOLD = 3
QUALITY_PARAM_OUT_OF_RANGE_HOLD = 6
QUALITY_STRUCTURAL_DISCREPANCY_WARN = 7
QUALITY_PARAM_PRIOR_EXTRAP_WARN = 8

@dataclass
class AssetParams:
    pass

@dataclass
class FleetModelState:
    last_valid_out: float = 1379505.060416559
    initialized: bool = False
    shadow_ewma_resid_sq_si: float = 0.0
    shadow_ewma_resid_si: float = 0.0
    shadow_n_obs: int = 0

def step(state: FleetModelState, params: AssetParams, in_G_poa: float, in_A_array: float, in_P_nom: float, y_meas_plant: float | None = None) -> tuple[float, int, float]:
    if not math.isfinite(in_G_poa) or not math.isfinite(in_A_array) or not math.isfinite(in_P_nom):
        return state.last_valid_out, QUALITY_NAN_OR_INF_HOLD, 0.0
    param_prior_extrap = False
    input_out_of_range = False
    if (in_G_poa < 80.07340467961728 or in_G_poa > 1384.4341433835373) or (in_A_array < 6150.57696 or in_A_array > 31040.82432) or (in_P_nom < 1000000.0 or in_P_nom > 5000000.0):
        return state.last_valid_out, QUALITY_OUT_OF_RANGE_HOLD, 0.0
    si_G_poa_raw = in_G_poa
    si_A_array_raw = in_A_array
    si_P_nom_raw = in_P_nom
    domain_fault = False
    g_den_1 = (1.0 + (((0.19537343559595913 * si_G_poa_raw)) / 615.0619930379346))
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    t_ssa_0 = (((si_A_array_raw * si_G_poa_raw)) / g_den_1)
    g_den_2 = si_P_nom_raw
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_rpb_3 = ((t_ssa_0) / g_den_2)
    if (not math.isfinite(g_rpb_3)) or g_rpb_3 <= 1.0e-18:
        domain_fault = True; g_rpb_3 = 1.0
    if abs((8.978029322678996) * math.log(g_rpb_3)) > 80.0:
        domain_fault = True; g_rpb_3 = 1.0
    g_rpb_4 = (1.0 + (8.329072246947959e-07 * math.pow(g_rpb_3, 8.978029322678996)))
    if (not math.isfinite(g_rpb_4)) or g_rpb_4 <= 1.0e-18:
        domain_fault = True; g_rpb_4 = 1.0
    if abs((0.11138301781594152) * math.log(g_rpb_4)) > 80.0:
        domain_fault = True; g_rpb_4 = 1.0
    g_den_5 = math.pow(g_rpb_4, 0.11138301781594152)
    if (not math.isfinite(g_den_5)) or abs(g_den_5) <= 1e-15:
        domain_fault = True; g_den_5 = 1.0
    y_si_out = (((0.21030892623950137 * t_ssa_0)) / g_den_5)
    if domain_fault or not math.isfinite(y_si_out):
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    y_plant = y_si_out
    if (not math.isfinite(y_plant)) or y_plant < 0.0 or y_plant > 28954288.345174454:
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    state.initialized = True
    state.last_valid_out = y_plant
    q = QUALITY_PARAM_PRIOR_EXTRAP_WARN if param_prior_extrap else (QUALITY_OUT_OF_RANGE_HOLD if input_out_of_range else QUALITY_OK)
    ratio = 0.0
    if y_meas_plant is not None and math.isfinite(y_meas_plant):
        ym_si = y_meas_plant
        if ym_si > 1.0e-12 and y_si_out > 1.0e-12:
            r_si = math.log(ym_si / y_si_out)
            a = 0.05
            if state.shadow_n_obs == 0:
                state.shadow_ewma_resid_sq_si = r_si * r_si
                state.shadow_ewma_resid_si = r_si
            else:
                state.shadow_ewma_resid_sq_si = (1.0 - a) * state.shadow_ewma_resid_sq_si + a * (r_si * r_si)
                state.shadow_ewma_resid_si = (1.0 - a) * state.shadow_ewma_resid_si + a * r_si
            state.shadow_n_obs += 1
            ratio = math.sqrt(state.shadow_ewma_resid_sq_si) / 0.25960667554306355
            if state.shadow_n_obs >= 20 and ratio > 2.2:
                q = QUALITY_STRUCTURAL_DISCREPANCY_WARN
    return y_plant, q, ratio
