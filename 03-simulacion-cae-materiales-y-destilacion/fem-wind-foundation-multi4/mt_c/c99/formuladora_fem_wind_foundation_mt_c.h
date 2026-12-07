/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mt_c.h      */
/* Caso: fem_wind_foundation_mt_c | SHA-256 Expediente: 7700d64c39b9f7bf18072a3c... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OK = 0,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NULL_STATE_ERR = 5
} formuladora_fem_wind_foundation_mt_c_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_fem_wind_foundation_mt_c_state_t;

static inline void formuladora_fem_wind_foundation_mt_c_init(formuladora_fem_wind_foundation_mt_c_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 1.1016659173;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_fem_wind_foundation_mt_c_step(formuladora_fem_wind_foundation_mt_c_state_t *state, double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NULL_STATE_ERR; }
        return 1.1016659173;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1.1016659173;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_H1) || !isfinite(in_H2) || !isfinite(in_N) || !isfinite(in_ecc)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_H2 < 0.99) || (in_H2 > 2.01) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26));

    const double si_Dbot_raw = in_Dbot;
    const double si_H1_raw = in_H1;
    const double si_H2_raw = in_H2;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_H2_raw) / 1.5);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_ecc_raw) / 15.49095);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    double g_sq_1 = ((0.3376048087461514 * t_ssa_0) + ((0.020893022344105373 * t_ssa_1) * si_Dbot_raw));
    if (!isfinite(g_sq_1) || g_sq_1 < (-1e-12)) { domain_fault = true; g_sq_1 = 0.0; } else if (g_sq_1 < 0.0) { g_sq_1 = 0.0; }
    double g_sq_2 = t_ssa_1;
    if (!isfinite(g_sq_2) || g_sq_2 < (-1e-12)) { domain_fault = true; g_sq_2 = 0.0; } else if (g_sq_2 < 0.0) { g_sq_2 = 0.0; }
    double g_rpb_3 = ((si_H1_raw) / 1.2);
    if (!isfinite(g_rpb_3) || g_rpb_3 <= 1.0e-18) { domain_fault = true; g_rpb_3 = 1.0; }
    if (fabs((1.6291972277343758) * log(g_rpb_3)) > 80.0) { domain_fault = true; g_rpb_3 = 1.0; }
    const double y_si_out = (((((1094981.3655736682 * si_N_raw) * sqrt(g_sq_1)) * (sqrt(g_sq_2) + ((0.10150440318636818 * t_ssa_0) * pow(g_rpb_3, 1.6291972277343758))))) / 2000000.0);
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < -1020301.5429) || (out_plant > 4312757.6055)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_fem_wind_foundation_mt_c_eval(double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mt_c_state_t tmp_state;
    formuladora_fem_wind_foundation_mt_c_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mt_c_step(&tmp_state, in_Dbot, in_H1, in_H2, in_N, in_ecc, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_H */
