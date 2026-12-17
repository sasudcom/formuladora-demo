/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)      */
/* Cabecera ISO C99 Autocontenida: formuladora_fleet_r1_heatpump_arotherm.h */
/* Caso: r1_heatpump_arotherm | SHA-256 Expediente Flota: 36bd1194638bcea389ef70a3... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_H
#define SASUD_FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_DOSSIER_SHA256 "36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de"
#define FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_SIGMA_FLEET_SI 50.3684300952121
#define FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_LOG_RELATIVE 0
#define FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_EWMA_ALPHA 0.05
#define FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_WARN_RATIO 2.2
#define FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_WARMUP_OBS 20UL

typedef enum {
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_OK = 0,
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_NULL_PTR_ERR = 5,
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_PARAM_OUT_OF_RANGE_HOLD = 6,
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_STRUCTURAL_DISCREPANCY_WARN = 7,
    FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_PARAM_PRIOR_EXTRAP_WARN = 8
} formuladora_fleet_r1_heatpump_arotherm_quality_t;

/* Parámetros latentes sintonizables por activo (kappa_m en SI) */
typedef struct {
    double c_comp; /* SI: 1 | Flota obs: [0.23100534973243392, 0.4003501172390231] | Prior creible: [0.1835307511264101, 0.4003501172390231] */
} formuladora_fleet_r1_heatpump_arotherm_asset_params_t;

/* Estado determinista + monitor Shadow Mode (DNV-RP-A204 / ISO 13374) */
typedef struct {
    bool initialized;
    double last_valid_out;
    double shadow_ewma_resid_sq_si;
    double shadow_ewma_resid_si;
    unsigned long shadow_n_obs;
} formuladora_fleet_r1_heatpump_arotherm_state_t;

static inline formuladora_fleet_r1_heatpump_arotherm_asset_params_t formuladora_fleet_r1_heatpump_arotherm_default_params(void) {
    formuladora_fleet_r1_heatpump_arotherm_asset_params_t p;
    p.c_comp = 0.27004734101621497;
    return p;
}

static inline void formuladora_fleet_r1_heatpump_arotherm_init(formuladora_fleet_r1_heatpump_arotherm_state_t *st, double safe_default) {
    if (st == NULL) { return; }
    st->initialized = false;
    st->last_valid_out = isfinite(safe_default) ? safe_default : 596.1500000000001;
    st->shadow_ewma_resid_sq_si = 0.0;
    st->shadow_ewma_resid_si = 0.0;
    st->shadow_n_obs = 0UL;
}

static inline double formuladora_fleet_r1_heatpump_arotherm_step(formuladora_fleet_r1_heatpump_arotherm_state_t *st, const formuladora_fleet_r1_heatpump_arotherm_asset_params_t *params, double in_Q_heat, double in_T_flow, double in_T_outside, double in_P_nom, bool has_y_meas, double y_meas_plant, int *quality_code) {
    if (st == NULL || params == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_NULL_PTR_ERR; }
        return 596.1500000000001;
    }
    if (!isfinite(st->last_valid_out)) {
        st->last_valid_out = 596.1500000000001;
    }
    if (!isfinite(in_Q_heat) || !isfinite(in_T_flow) || !isfinite(in_T_outside) || !isfinite(in_P_nom) || !isfinite(params->c_comp)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_NAN_OR_INF_HOLD; }
        return st->last_valid_out;
    }
    bool input_out_of_range = false;
    bool param_prior_extrap = false;
    if ((params->c_comp < 0.1835307511264101) || (params->c_comp > 0.4003501172390231)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_PARAM_OUT_OF_RANGE_HOLD; }
        return st->last_valid_out;
    }
    param_prior_extrap = ((params->c_comp < 0.23100534973243392) || (params->c_comp > 0.4003501172390231));
    if ((in_Q_heat < 560.9) || (in_Q_heat > 7279.0) || (in_T_flow < 17.30000000000001) || (in_T_flow > 54.18000000000001) || (in_T_outside < -8.480000000000018) || (in_T_outside > 19.180000000000007) || (in_P_nom < 5000.0) || (in_P_nom > 10000.0)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_OUT_OF_RANGE_HOLD; }
        return st->last_valid_out;
    }
    const double si_Q_heat_raw = in_Q_heat;
    const double si_T_flow_raw = (in_T_flow + 273.15);
    const double si_T_outside_raw = (in_T_outside + 273.15);
    const double si_P_nom_raw = in_P_nom;
    if (!(si_T_flow_raw > si_T_outside_raw)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    const double kp_si_c_comp = params->c_comp;
    bool domain_fault = false;
    double g_den_1 = si_P_nom_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    double g_den_2 = si_T_outside_raw;
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_rpb_3 = ((si_T_flow_raw) / g_den_2);
    if (!isfinite(g_rpb_3) || g_rpb_3 <= 1.0e-18) { domain_fault = true; g_rpb_3 = 1.0; }
    if (fabs((5.0) * log(g_rpb_3)) > 80.0) { domain_fault = true; g_rpb_3 = 1.0; }
    const double y_si_out = (((0.020334989618151385 * si_P_nom_raw) + (((0.07428540840113035 * (si_Q_heat_raw * si_Q_heat_raw))) / g_den_1)) + ((si_Q_heat_raw * kp_si_c_comp) * (pow(g_rpb_3, 5.0) - 1.0)));
    if (domain_fault || !isfinite(y_si_out)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    const double y_plant = y_si_out;
    if (!isfinite(y_plant) || y_plant < 0.0 || y_plant > 8120.422197271595) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    st->initialized = true;
    st->last_valid_out = y_plant;
    int q_out = param_prior_extrap ? (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_PARAM_PRIOR_EXTRAP_WARN : (input_out_of_range ? (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_OUT_OF_RANGE_HOLD : (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_OK);
    if (has_y_meas && isfinite(y_meas_plant)) {
        const double ym_si = y_meas_plant;
        const double r_si = ym_si - y_si_out;
        const double a = FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_EWMA_ALPHA;
        if (st->shadow_n_obs == 0UL) {
            st->shadow_ewma_resid_sq_si = r_si * r_si;
            st->shadow_ewma_resid_si = r_si;
        } else {
            st->shadow_ewma_resid_sq_si = (1.0 - a) * st->shadow_ewma_resid_sq_si + a * (r_si * r_si);
            st->shadow_ewma_resid_si = (1.0 - a) * st->shadow_ewma_resid_si + a * r_si;
        }
        st->shadow_n_obs += 1UL;
        if (st->shadow_n_obs >= FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_WARMUP_OBS && sqrt(st->shadow_ewma_resid_sq_si) > (FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_WARN_RATIO * FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_SIGMA_FLEET_SI)) {
            q_out = (int)FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_QUALITY_STRUCTURAL_DISCREPANCY_WARN;
        }
    }
    if (quality_code != NULL) { *quality_code = q_out; }
    return y_plant;
}

#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_H */
