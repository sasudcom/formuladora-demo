"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
Módulo Python Autocontenido de Flota: formuladora_fleet_r4_penmanshiel_full.py
Caso: r4_penmanshiel_full | SHA-256 Expediente Flota: 9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e
"""
from __future__ import annotations
from dataclasses import dataclass
import math

DOSSIER_SHA256 = "9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e"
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
    c_2: float = -0.48176929072114

@dataclass
class FleetModelState:
    last_valid_out: float = 594.59003
    initialized: bool = False
    shadow_ewma_resid_sq_si: float = 0.0
    shadow_ewma_resid_si: float = 0.0
    shadow_n_obs: int = 0

def step(state: FleetModelState, params: AssetParams, in_v_wind: float, in_T_amb: float, y_meas_plant: float | None = None) -> tuple[float, int, float]:
    if not math.isfinite(in_v_wind) or not math.isfinite(in_T_amb) or not math.isfinite(params.c_2):
        return state.last_valid_out, QUALITY_NAN_OR_INF_HOLD, 0.0
    param_prior_extrap = False
    input_out_of_range = False
    if (params.c_2 < -0.5232309119167708 or params.c_2 > -0.4319101146449064):
        return state.last_valid_out, QUALITY_PARAM_OUT_OF_RANGE_HOLD, 0.0
    param_prior_extrap = bool((params.c_2 < -0.49331252579653856 or params.c_2 > -0.4574535636659512))
    if (in_v_wind < 3.5 or in_v_wind > 21.81) or (in_T_amb < -2.990000000000009 or in_T_amb > 28.24000000000001):
        return state.last_valid_out, QUALITY_OUT_OF_RANGE_HOLD, 0.0
    si_v_wind_raw = in_v_wind
    si_T_amb_raw = (in_T_amb + 273.15)
    kp_si_c_2 = params.c_2
    domain_fault = False
    g_lg_1 = ((si_T_amb_raw) / 288.15)
    if (not math.isfinite(g_lg_1)) or g_lg_1 <= 1e-18:
        domain_fault = True; g_lg_1 = 1.0
    g_den_2 = (kp_si_c_2 - math.log(g_lg_1))
    if (not math.isfinite(g_den_2)) or abs(g_den_2) <= 1e-15:
        domain_fault = True; g_den_2 = 1.0
    g_ex_3 = (((0.05276900204021813 + (((1550.7502461911204 * (si_v_wind_raw * si_v_wind_raw * si_v_wind_raw))) / 2049999.9999999998))) / g_den_2)
    if (not math.isfinite(g_ex_3)) or abs(g_ex_3) > 80.0:
        domain_fault = True; g_ex_3 = 0.0
    g_pw_4 = (math.exp(g_ex_3) - 0.999540524718945)
    y_si_out = (2049999.9999999998 * (g_pw_4 * g_pw_4))
    if domain_fault or not math.isfinite(y_si_out):
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    y_plant = (y_si_out / 1000.0)
    if (not math.isfinite(y_plant)) or y_plant < 0.0 or y_plant > 5122.7402999999995:
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    state.initialized = True
    state.last_valid_out = y_plant
    q = QUALITY_PARAM_PRIOR_EXTRAP_WARN if param_prior_extrap else (QUALITY_OUT_OF_RANGE_HOLD if input_out_of_range else QUALITY_OK)
    ratio = 0.0
    if y_meas_plant is not None and math.isfinite(y_meas_plant):
        ym_si = (y_meas_plant * 1000.0)
        r_si = ym_si - y_si_out
        a = 0.05
        if state.shadow_n_obs == 0:
            state.shadow_ewma_resid_sq_si = r_si * r_si
            state.shadow_ewma_resid_si = r_si
        else:
            state.shadow_ewma_resid_sq_si = (1.0 - a) * state.shadow_ewma_resid_sq_si + a * (r_si * r_si)
            state.shadow_ewma_resid_si = (1.0 - a) * state.shadow_ewma_resid_si + a * r_si
        state.shadow_n_obs += 1
        ratio = math.sqrt(state.shadow_ewma_resid_sq_si) / 50613.68795682586
        if state.shadow_n_obs >= 20 and ratio > 2.2:
            q = QUALITY_STRUCTURAL_DISCREPANCY_WARN
    return y_plant, q, ratio
