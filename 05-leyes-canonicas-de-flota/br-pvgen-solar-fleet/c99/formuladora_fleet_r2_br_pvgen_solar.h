/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)      */
/* Cabecera ISO C99 Autocontenida: formuladora_fleet_r2_br_pvgen_solar.h */
/* Caso: r2_br_pvgen_solar | SHA-256 Expediente Flota: adeacec2bed076e106e05090... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_H
#define SASUD_FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_DOSSIER_SHA256 "adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d"
#define FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_SIGMA_FLEET_SI 0.25960667554306355
#define FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_LOG_RELATIVE 1
#define FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_EWMA_ALPHA 0.05
#define FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_WARN_RATIO 2.2
#define FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_WARMUP_OBS 20UL

typedef enum {
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_OK = 0,
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_NULL_PTR_ERR = 5,
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_PARAM_OUT_OF_RANGE_HOLD = 6,
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_STRUCTURAL_DISCREPANCY_WARN = 7,
    FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_PARAM_PRIOR_EXTRAP_WARN = 8
} formuladora_fleet_r2_br_pvgen_solar_quality_t;

/* Parámetros latentes sintonizables por activo (kappa_m en SI) */
typedef struct {
    int _homogeneous_fleet_no_local_params; /* Ley homogénea universal (p_s = 0) */
} formuladora_fleet_r2_br_pvgen_solar_asset_params_t;

/* Estado determinista + monitor Shadow Mode (DNV-RP-A204 / ISO 13374) */
typedef struct {
    bool initialized;
    double last_valid_out;
    double shadow_ewma_resid_sq_si;
    double shadow_ewma_resid_si;
    unsigned long shadow_n_obs;
} formuladora_fleet_r2_br_pvgen_solar_state_t;

static inline formuladora_fleet_r2_br_pvgen_solar_asset_params_t formuladora_fleet_r2_br_pvgen_solar_default_params(void) {
    formuladora_fleet_r2_br_pvgen_solar_asset_params_t p;
    p._homogeneous_fleet_no_local_params = 0;
    return p;
}

static inline void formuladora_fleet_r2_br_pvgen_solar_init(formuladora_fleet_r2_br_pvgen_solar_state_t *st, double safe_default) {
    if (st == NULL) { return; }
    st->initialized = false;
    st->last_valid_out = isfinite(safe_default) ? safe_default : 1379505.060416559;
    st->shadow_ewma_resid_sq_si = 0.0;
    st->shadow_ewma_resid_si = 0.0;
    st->shadow_n_obs = 0UL;
}

static inline double formuladora_fleet_r2_br_pvgen_solar_step(formuladora_fleet_r2_br_pvgen_solar_state_t *st, const formuladora_fleet_r2_br_pvgen_solar_asset_params_t *params, double in_G_poa, double in_A_array, double in_P_nom, bool has_y_meas, double y_meas_plant, int *quality_code) {
    if (st == NULL || params == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_NULL_PTR_ERR; }
        return 1379505.060416559;
    }
    if (!isfinite(st->last_valid_out)) {
        st->last_valid_out = 1379505.060416559;
    }
    if (!isfinite(in_G_poa) || !isfinite(in_A_array) || !isfinite(in_P_nom)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_NAN_OR_INF_HOLD; }
        return st->last_valid_out;
    }
    bool input_out_of_range = false;
    bool param_prior_extrap = false;
    (void)params;
    if ((in_G_poa < 80.07340467961728) || (in_G_poa > 1384.4341433835373) || (in_A_array < 6150.57696) || (in_A_array > 31040.82432) || (in_P_nom < 1000000.0) || (in_P_nom > 5000000.0)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_OUT_OF_RANGE_HOLD; }
        return st->last_valid_out;
    }
    const double si_G_poa_raw = in_G_poa;
    const double si_A_array_raw = in_A_array;
    const double si_P_nom_raw = in_P_nom;
    bool domain_fault = false;
    double g_den_1 = (1.0 + (((0.19537343559595913 * si_G_poa_raw)) / 615.0619930379346));
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double t_ssa_0 = (((si_A_array_raw * si_G_poa_raw)) / g_den_1);
    double g_den_2 = si_P_nom_raw;
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_rpb_3 = ((t_ssa_0) / g_den_2);
    if (!isfinite(g_rpb_3) || g_rpb_3 <= 1.0e-18) { domain_fault = true; g_rpb_3 = 1.0; }
    if (fabs((8.978029322678996) * log(g_rpb_3)) > 80.0) { domain_fault = true; g_rpb_3 = 1.0; }
    double g_rpb_4 = (1.0 + (8.329072246947959e-07 * pow(g_rpb_3, 8.978029322678996)));
    if (!isfinite(g_rpb_4) || g_rpb_4 <= 1.0e-18) { domain_fault = true; g_rpb_4 = 1.0; }
    if (fabs((0.11138301781594152) * log(g_rpb_4)) > 80.0) { domain_fault = true; g_rpb_4 = 1.0; }
    double g_den_5 = pow(g_rpb_4, 0.11138301781594152);
    if (!isfinite(g_den_5) || fabs(g_den_5) <= 1e-15) { domain_fault = true; g_den_5 = 1.0; }
    const double y_si_out = (((0.21030892623950137 * t_ssa_0)) / g_den_5);
    if (domain_fault || !isfinite(y_si_out)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    const double y_plant = y_si_out;
    if (!isfinite(y_plant) || y_plant < 0.0 || y_plant > 28954288.345174454) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_DOMAIN_GUARD_HOLD; }
        return st->last_valid_out;
    }
    st->initialized = true;
    st->last_valid_out = y_plant;
    int q_out = param_prior_extrap ? (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_PARAM_PRIOR_EXTRAP_WARN : (input_out_of_range ? (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_OUT_OF_RANGE_HOLD : (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_OK);
    if (has_y_meas && isfinite(y_meas_plant)) {
        const double ym_si = y_meas_plant;
        if (ym_si > 1.0e-12 && y_si_out > 1.0e-12) {
            const double r_si = log(ym_si / y_si_out);
            const double a = FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_EWMA_ALPHA;
            if (st->shadow_n_obs == 0UL) {
                st->shadow_ewma_resid_sq_si = r_si * r_si;
                st->shadow_ewma_resid_si = r_si;
            } else {
                st->shadow_ewma_resid_sq_si = (1.0 - a) * st->shadow_ewma_resid_sq_si + a * (r_si * r_si);
                st->shadow_ewma_resid_si = (1.0 - a) * st->shadow_ewma_resid_si + a * r_si;
            }
            st->shadow_n_obs += 1UL;
            if (st->shadow_n_obs >= FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_WARMUP_OBS && sqrt(st->shadow_ewma_resid_sq_si) > (FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_WARN_RATIO * FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_SIGMA_FLEET_SI)) {
                q_out = (int)FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_QUALITY_STRUCTURAL_DISCREPANCY_WARN;
            }
        }
    }
    if (quality_code != NULL) { *quality_code = q_out; }
    return y_plant;
}

#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_H */
