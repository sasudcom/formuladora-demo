/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)      */
/* Cabecera ISO C99 Autocontenida: formuladora_fleet_r4_penmanshiel_full.h */
/* Caso: r4_penmanshiel_full | SHA-256 Expediente Flota: 9b7de9bf9da3b5c91c96a906... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_H
#define SASUD_FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_DOSSIER_SHA256 "9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e"
#define FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_SIGMA_FLEET_SI 50613.68795682586
#define FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_LOG_RELATIVE 0
#define FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_EWMA_ALPHA 0.05
#define FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_WARN_RATIO 2.2
#define FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_WARMUP_OBS 20UL

typedef enum {
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_OK = 0,
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_NULL_PTR_ERR = 5,
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_PARAM_OUT_OF_RANGE_HOLD = 6,
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_STRUCTURAL_DISCREPANCY_WARN = 7,
    FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_PARAM_PRIOR_EXTRAP_WARN = 8
} formuladora_fleet_r4_penmanshiel_full_quality_t;

/* Parámetros latentes sintonizables por activo (kappa_m en SI) */
typedef struct {
    double c_2; /* SI: 1 | Flota obs: [-0.49331252579653856, -0.4574535636659512] | Prior creible: [-0.5232309119167708, -0.4319101146449064] */
} formuladora_fleet_r4_penmanshiel_full_asset_params_t;

/* Estado determinista + monitor Shadow Mode (DNV-RP-A204 / ISO 13374) */
typedef struct {
    bool initialized;
    double last_valid_out;
    double shadow_ewma_resid_sq_si;
    double shadow_ewma_resid_si;
    unsigned long shadow_n_obs;
} formuladora_fleet_r4_penmanshiel_full_state_t;

static inline formuladora_fleet_r4_penmanshiel_full_asset_params_t formuladora_fleet_r4_penmanshiel_full_default_params(void) {
    formuladora_fleet_r4_penmanshiel_full_asset_params_t p;
    p.c_2 = -0.48176929072114;
    return p;
}

static inline void formuladora_fleet_r4_penmanshiel_full_init(formuladora_fleet_r4_penmanshiel_full_state_t *st, double safe_default) {
    if (st == NULL) { return; }
    st->initialized = false;
    st->last_valid_out = isfinite(safe_default) ? safe_default : 594.59003;
    st->shadow_ewma_resid_sq_si = 0.0;
    st->shadow_ewma_resid_si = 0.0;
    st->shadow_n_obs = 0UL;
}

static inline double formuladora_fleet_r4_penmanshiel_full_step(formuladora_fleet_r4_penmanshiel_full_state_t *st, const formuladora_fleet_r4_penmanshiel_full_asset_params_t *params, double in_v_wind, double in_T_amb, bool has_y_meas, double y_meas_plant, int *quality_code) {
    if (st == NULL || params == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_NULL_PTR_ERR; }
        return 594.59003;
    }
    if (!isfinite(st->last_valid_out)) {
        st->last_valid_out = 594.59003;
    }
    if (!isfinite(in_v_wind) || !isfinite(in_T_amb) || !isfinite(params->c_2)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_NAN_OR_INF_HOLD; }
        return st->last_valid_out;
    }
    bool input_out_of_range = false;
    bool param_prior_extrap = false;
    if ((params->c_2 < -0.5232309119167708) || (params->c_2 > -0.4319101146449064)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_PARAM_OUT_OF_RANGE_HOLD; }
        return st->last_valid_out;
    }
    param_prior_extrap = ((params->c_2 < -0.49331252579653856) || (params->c_2 > -0.4574535636659512));
    if ((in_v_wind < 3.5) || (in_v_wind > 21.81) || (in_T_amb < -2.990000000000009) || (in_T_amb > 28.24000000000001)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_OUT_OF_RANGE_HOLD; }
        return st->last_valid_out;
    }
    const double si_v_wind_raw = in_v_wind;
    const double si_T_amb_raw = (in_T_amb + 273.15);
    const double kp_si_c_2 = params->c_2;
    bool domain_fault = false;
    double g_lg_1 = ((si_T_amb_raw) / 288.15);
    if (!isfinite(g_lg_1) || g_lg_1 <= 1e-18) { domain_fault = true; g_lg_1 = 1.0; }
    double g_den_2 = (kp_si_c_2 - log(g_lg_1));
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_ex_3 = (((0.05276900204021813 + (((1550.7502461911204 * (si_v_wind_raw * si_v_wind_raw * si_v_wind_raw))) / 2049999.9999999998))) / g_den_2);
    if (!isfinite(g_ex_3) || fabs(g_ex_3) > 80.0) { domain_fault = true; g_ex_3 = 0.0; }
    const double g_pw_4 = (exp(g_ex_3) - 0.999540524718945);
    const double y_si_out = (2049999.9999999998 * (g_pw_4 * g_pw_4));
    if (domain_fault || !isfinite(y_si_out)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    const double y_plant = (y_si_out / 1000.0);
    if (!isfinite(y_plant) || y_plant < 0.0 || y_plant > 5122.7402999999995) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    st->initialized = true;
    st->last_valid_out = y_plant;
    int q_out = param_prior_extrap ? (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_PARAM_PRIOR_EXTRAP_WARN : (input_out_of_range ? (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_OUT_OF_RANGE_HOLD : (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_OK);
    if (has_y_meas && isfinite(y_meas_plant)) {
        const double ym_si = (y_meas_plant * 1000.0);
        const double r_si = ym_si - y_si_out;
        const double a = FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_EWMA_ALPHA;
        if (st->shadow_n_obs == 0UL) {
            st->shadow_ewma_resid_sq_si = r_si * r_si;
            st->shadow_ewma_resid_si = r_si;
        } else {
            st->shadow_ewma_resid_sq_si = (1.0 - a) * st->shadow_ewma_resid_sq_si + a * (r_si * r_si);
            st->shadow_ewma_resid_si = (1.0 - a) * st->shadow_ewma_resid_si + a * r_si;
        }
        st->shadow_n_obs += 1UL;
        if (st->shadow_n_obs >= FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_WARMUP_OBS && sqrt(st->shadow_ewma_resid_sq_si) > (FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_WARN_RATIO * FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_SIGMA_FLEET_SI)) {
            q_out = (int)FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_QUALITY_STRUCTURAL_DISCREPANCY_WARN;
        }
    }
    if (quality_code != NULL) { *quality_code = q_out; }
    return y_plant;
}

#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_H */
