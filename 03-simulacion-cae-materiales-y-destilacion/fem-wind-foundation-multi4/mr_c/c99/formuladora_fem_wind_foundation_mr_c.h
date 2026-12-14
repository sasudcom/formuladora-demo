/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mr_c.h      */
/* Caso: fem_wind_foundation_mr_c | SHA-256 Expediente: 6cce0cd49d212710b4f95785... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OK = 0,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NULL_STATE_ERR = 5
} formuladora_fem_wind_foundation_mr_c_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_fem_wind_foundation_mr_c_state_t;

static inline void formuladora_fem_wind_foundation_mr_c_init(formuladora_fem_wind_foundation_mr_c_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 1.5649400434;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_fem_wind_foundation_mr_c_step(formuladora_fem_wind_foundation_mr_c_state_t *state, double in_Dbot, double in_Econc, double in_Esoil, double in_H1, double in_N, double in_ecc, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NULL_STATE_ERR; }
        return 1.5649400434;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1.5649400434;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_Econc) || !isfinite(in_Esoil) || !isfinite(in_H1) || !isfinite(in_N) || !isfinite(in_ecc)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_Econc < 29930.0) || (in_Econc > 37070.0) || (in_Esoil < 24.0644806) || (in_Esoil > 119.4874594) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26));

    const double si_Dbot_raw = in_Dbot;
    const double si_Econc_raw = (in_Econc * 1000000.0);
    const double si_Esoil_raw = (in_Esoil * 1000000.0);
    const double si_H1_raw = in_H1;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_H1_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    double g_rpb_2 = ((si_Dbot_raw) / g_den_1);
    if (!isfinite(g_rpb_2) || g_rpb_2 <= 1.0e-18) { domain_fault = true; g_rpb_2 = 1.0; }
    if (fabs((0.11757524172561329) * log(g_rpb_2)) > 80.0) { domain_fault = true; g_rpb_2 = 1.0; }
    double g_den_3 = si_Esoil_raw;
    if (!isfinite(g_den_3) || fabs(g_den_3) <= 1e-15) { domain_fault = true; g_den_3 = 1.0; }
    double g_rpb_4 = ((si_Econc_raw) / g_den_3);
    if (!isfinite(g_rpb_4) || g_rpb_4 <= 1.0e-18) { domain_fault = true; g_rpb_4 = 1.0; }
    if (fabs((0.07092112627413583) * log(g_rpb_4)) > 80.0) { domain_fault = true; g_rpb_4 = 1.0; }
    const double y_si_out = (((si_N_raw * pow(g_rpb_2, 0.11757524172561329)) * pow(g_rpb_4, 0.07092112627413583)) * ((0.020859125773922464 + (0.02076684569380003 * si_ecc_raw)) + (3.922714386486344e-05 * (si_ecc_raw * si_ecc_raw))));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < -1032343.2268) || (out_plant > 7048034.742799999)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_fem_wind_foundation_mr_c_eval(double in_Dbot, double in_Econc, double in_Esoil, double in_H1, double in_N, double in_ecc, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mr_c_state_t tmp_state;
    formuladora_fem_wind_foundation_mr_c_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mr_c_step(&tmp_state, in_Dbot, in_Econc, in_Esoil, in_H1, in_N, in_ecc, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_H */
