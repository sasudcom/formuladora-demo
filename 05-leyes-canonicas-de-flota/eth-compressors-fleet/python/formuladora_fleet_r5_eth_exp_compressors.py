"""
SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
Módulo Python Autocontenido de Flota: formuladora_fleet_r5_eth_exp_compressors.py
Caso: r5_eth_exp_compressors | SHA-256 Expediente Flota: d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258
"""
from __future__ import annotations
from dataclasses import dataclass
import math

DOSSIER_SHA256 = "d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258"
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
    c_cl: float = 0.03384376721618049

@dataclass
class FleetModelState:
    last_valid_out: float = 0.774
    initialized: bool = False
    shadow_ewma_resid_sq_si: float = 0.0
    shadow_ewma_resid_si: float = 0.0
    shadow_n_obs: int = 0

def step(state: FleetModelState, params: AssetParams, in_p_suc: float, in_p_dis: float, in_T_suc: float, y_meas_plant: float | None = None) -> tuple[float, int, float]:
    if not math.isfinite(in_p_suc) or not math.isfinite(in_p_dis) or not math.isfinite(in_T_suc) or not math.isfinite(params.c_cl):
        return state.last_valid_out, QUALITY_NAN_OR_INF_HOLD, 0.0
    param_prior_extrap = False
    input_out_of_range = False
    if (params.c_cl < 0.017944569442124934 or params.c_cl > 0.060459182206446145):
        return state.last_valid_out, QUALITY_PARAM_OUT_OF_RANGE_HOLD, 0.0
    param_prior_extrap = bool((params.c_cl < 0.023774686951422055 or params.c_cl > 0.037858225539920444))
    if (in_p_suc < 0.4726 or in_p_suc > 45.2266) or (in_p_dis < 2.1003 or in_p_dis > 95.1423) or (in_T_suc < 3.4499999999999886 or in_T_suc > 102.09000000000003):
        return state.last_valid_out, QUALITY_OUT_OF_RANGE_HOLD, 0.0
    si_p_suc_raw = (in_p_suc * 100000.0)
    si_p_dis_raw = (in_p_dis * 100000.0)
    si_T_suc_raw = (in_T_suc + 273.15)
    if not (si_p_dis_raw > si_p_suc_raw):
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    kp_si_c_cl = params.c_cl
    domain_fault = False
    g_den_1 = si_p_suc_raw
    if (not math.isfinite(g_den_1)) or abs(g_den_1) <= 1e-15:
        domain_fault = True; g_den_1 = 1.0
    y_si_out = ((((0.6536106306603113 + (5.0249049856064166e-08 * si_p_suc_raw)) + (((0.30661166984680976 * si_T_suc_raw)) / 332.47999999999996)) - (5.0249049856064166e-08 * si_p_dis_raw)) - ((0.9602223005071211 * kp_si_c_cl) * (((si_p_dis_raw) / g_den_1) - 1.0)))
    if domain_fault or not math.isfinite(y_si_out):
        return state.last_valid_out, QUALITY_DOMAIN_GUARD_HOLD, 0.0
    y_plant = y_si_out
    if (not math.isfinite(y_plant)) or y_plant < -1.4922 or y_plant > 2.549:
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
        ratio = math.sqrt(state.shadow_ewma_resid_sq_si) / 0.011939763294086555
        if state.shadow_n_obs >= 20 and ratio > 2.2:
            q = QUALITY_STRUCTURAL_DISCREPANCY_WARN
    return y_plant, q, ratio
