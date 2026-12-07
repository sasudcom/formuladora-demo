/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mr_c.h      */
/* Caso: fem_wind_foundation_mr_c | SHA-256 Expediente: a6d27baa1d1579e139e0e903... */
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

static inline double formuladora_fem_wind_foundation_mr_c_step(formuladora_fem_wind_foundation_mr_c_state_t *state, double in_Dbot, double in_Esoil, double in_H1, double in_N, double in_ecc, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NULL_STATE_ERR; }
        return 1.5649400434;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1.5649400434;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_Esoil) || !isfinite(in_H1) || !isfinite(in_N) || !isfinite(in_ecc)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_Esoil < 24.0644806) || (in_Esoil > 119.4874594) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26));

    const double si_Dbot_raw = in_Dbot;
    const double si_Esoil_raw = (in_Esoil * 1000000.0);
    const double si_H1_raw = in_H1;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_Dbot_raw) / 20.0);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_ecc_raw) / 15.49095);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    const double g_sq_1 = (si_Dbot_raw * si_Dbot_raw);
    const double g_pw_2 = (t_ssa_0 + (0.1685456674398669 * t_ssa_1));
    const double g_sq_3 = (g_pw_2 * g_pw_2);
    const double t_ssa_2 = ((((g_sq_1 * g_sq_1) * (g_sq_3 * g_sq_3))) / 160000.0);
    if (!isfinite(t_ssa_2)) { domain_fault = true; }
    const double t_ssa_3 = (t_ssa_1 * ((((si_N_raw) / 2000000.0) + (((0.10018521561894422 * (si_N_raw * si_N_raw))) / 4000000000000.0)) - (((0.18765971815816077 * si_Esoil_raw)) / 70386850.0)));
    if (!isfinite(t_ssa_3)) { domain_fault = true; }
    const double t_ssa_4 = (t_ssa_3 + (0.04206567266386643 * t_ssa_2));
    if (!isfinite(t_ssa_4)) { domain_fault = true; }
    double g_lg_4 = t_ssa_0;
    if (!isfinite(g_lg_4) || g_lg_4 <= 1e-18) { domain_fault = true; g_lg_4 = 1.0; }
    double g_lg_5 = ((si_H1_raw) / 1.2);
    if (!isfinite(g_lg_5) || g_lg_5 <= 1e-18) { domain_fault = true; g_lg_5 = 1.0; }
    const double y_si_out = (((1427564.0971400049 * t_ssa_3) + (60051.44401697947 * t_ssa_2)) - ((142071.95046135387 * t_ssa_4) * ((t_ssa_4 * log(g_lg_4)) + log(g_lg_5))));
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

static inline double formuladora_fem_wind_foundation_mr_c_eval(double in_Dbot, double in_Esoil, double in_H1, double in_N, double in_ecc, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mr_c_state_t tmp_state;
    formuladora_fem_wind_foundation_mr_c_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mr_c_step(&tmp_state, in_Dbot, in_Esoil, in_H1, in_N, in_ecc, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_H */
