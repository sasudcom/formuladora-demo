/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)      */
/* Cabecera ISO C99 Autocontenida: formuladora_fleet_r5_eth_exp_compressors.h */
/* Caso: r5_eth_exp_compressors | SHA-256 Expediente Flota: d90cb3bd006fdd8909a80b44... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_H
#define SASUD_FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_DOSSIER_SHA256 "d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258"
#define FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_SIGMA_FLEET_SI 0.011939763294086555
#define FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_LOG_RELATIVE 0
#define FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_EWMA_ALPHA 0.05
#define FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_WARN_RATIO 2.2
#define FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_WARMUP_OBS 20UL

typedef enum {
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_OK = 0,
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_NULL_PTR_ERR = 5,
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_PARAM_OUT_OF_RANGE_HOLD = 6,
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_STRUCTURAL_DISCREPANCY_WARN = 7,
    FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_PARAM_PRIOR_EXTRAP_WARN = 8
} formuladora_fleet_r5_eth_exp_compressors_quality_t;

/* Parámetros latentes sintonizables por activo (kappa_m en SI) */
typedef struct {
    double c_cl; /* SI: 1 | Flota obs: [0.023774686951422055, 0.037858225539920444] | Prior creible: [0.017944569442124934, 0.060459182206446145] */
} formuladora_fleet_r5_eth_exp_compressors_asset_params_t;

/* Estado determinista + monitor Shadow Mode (DNV-RP-A204 / ISO 13374) */
typedef struct {
    bool initialized;
    double last_valid_out;
    double shadow_ewma_resid_sq_si;
    double shadow_ewma_resid_si;
    unsigned long shadow_n_obs;
} formuladora_fleet_r5_eth_exp_compressors_state_t;

static inline formuladora_fleet_r5_eth_exp_compressors_asset_params_t formuladora_fleet_r5_eth_exp_compressors_default_params(void) {
    formuladora_fleet_r5_eth_exp_compressors_asset_params_t p;
    p.c_cl = 0.03384376721618049;
    return p;
}

static inline void formuladora_fleet_r5_eth_exp_compressors_init(formuladora_fleet_r5_eth_exp_compressors_state_t *st, double safe_default) {
    if (st == NULL) { return; }
    st->initialized = false;
    st->last_valid_out = isfinite(safe_default) ? safe_default : 0.774;
    st->shadow_ewma_resid_sq_si = 0.0;
    st->shadow_ewma_resid_si = 0.0;
    st->shadow_n_obs = 0UL;
}

static inline double formuladora_fleet_r5_eth_exp_compressors_step(formuladora_fleet_r5_eth_exp_compressors_state_t *st, const formuladora_fleet_r5_eth_exp_compressors_asset_params_t *params, double in_p_suc, double in_p_dis, double in_T_suc, bool has_y_meas, double y_meas_plant, int *quality_code) {
    if (st == NULL || params == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_NULL_PTR_ERR; }
        return 0.774;
    }
    if (!isfinite(st->last_valid_out)) {
        st->last_valid_out = 0.774;
    }
    if (!isfinite(in_p_suc) || !isfinite(in_p_dis) || !isfinite(in_T_suc) || !isfinite(params->c_cl)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_NAN_OR_INF_HOLD; }
        return st->last_valid_out;
    }
    bool input_out_of_range = false;
    bool param_prior_extrap = false;
    if ((params->c_cl < 0.017944569442124934) || (params->c_cl > 0.060459182206446145)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_PARAM_OUT_OF_RANGE_HOLD; }
        return st->last_valid_out;
    }
    param_prior_extrap = ((params->c_cl < 0.023774686951422055) || (params->c_cl > 0.037858225539920444));
    if ((in_p_suc < 0.4726) || (in_p_suc > 45.2266) || (in_p_dis < 2.1003) || (in_p_dis > 95.1423) || (in_T_suc < 3.4499999999999886) || (in_T_suc > 102.09000000000003)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_OUT_OF_RANGE_HOLD; }
        return st->last_valid_out;
    }
    const double si_p_suc_raw = (in_p_suc * 100000.0);
    const double si_p_dis_raw = (in_p_dis * 100000.0);
    const double si_T_suc_raw = (in_T_suc + 273.15);
    if (!(si_p_dis_raw > si_p_suc_raw)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    const double kp_si_c_cl = params->c_cl;
    bool domain_fault = false;
    double g_den_1 = si_p_suc_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double y_si_out = ((((0.6536106306603113 + (5.0249049856064166e-08 * si_p_suc_raw)) + (((0.30661166984680976 * si_T_suc_raw)) / 332.47999999999996)) - (5.0249049856064166e-08 * si_p_dis_raw)) - ((0.9602223005071211 * kp_si_c_cl) * (((si_p_dis_raw) / g_den_1) - 1.0)));
    if (domain_fault || !isfinite(y_si_out)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    const double y_plant = y_si_out;
    if (!isfinite(y_plant) || y_plant < -1.4922 || y_plant > 2.549) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    st->initialized = true;
    st->last_valid_out = y_plant;
    int q_out = param_prior_extrap ? (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_PARAM_PRIOR_EXTRAP_WARN : (input_out_of_range ? (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_OUT_OF_RANGE_HOLD : (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_OK);
    if (has_y_meas && isfinite(y_meas_plant)) {
        const double ym_si = y_meas_plant;
        const double r_si = ym_si - y_si_out;
        const double a = FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_EWMA_ALPHA;
        if (st->shadow_n_obs == 0UL) {
            st->shadow_ewma_resid_sq_si = r_si * r_si;
            st->shadow_ewma_resid_si = r_si;
        } else {
            st->shadow_ewma_resid_sq_si = (1.0 - a) * st->shadow_ewma_resid_sq_si + a * (r_si * r_si);
            st->shadow_ewma_resid_si = (1.0 - a) * st->shadow_ewma_resid_si + a * r_si;
        }
        st->shadow_n_obs += 1UL;
        if (st->shadow_n_obs >= FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_WARMUP_OBS && sqrt(st->shadow_ewma_resid_sq_si) > (FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_WARN_RATIO * FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_SIGMA_FLEET_SI)) {
            q_out = (int)FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_QUALITY_STRUCTURAL_DISCREPANCY_WARN;
        }
    }
    if (quality_code != NULL) { *quality_code = q_out; }
    return y_plant;
}

#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_H */
