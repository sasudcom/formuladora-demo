/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mr_t.h      */
/* Caso: fem_wind_foundation_mr_t | SHA-256 Expediente: 335643135ebafc7740783934... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OK = 0,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NULL_STATE_ERR = 5
} formuladora_fem_wind_foundation_mr_t_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_fem_wind_foundation_mr_t_state_t;

static inline void formuladora_fem_wind_foundation_mr_t_init(formuladora_fem_wind_foundation_mr_t_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : -1.34972951105;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_fem_wind_foundation_mr_t_step(formuladora_fem_wind_foundation_mr_t_state_t *state, double in_Dbot, double in_Esoil, double in_H1, double in_H2, double in_N, double in_ecc, double in_gammaG, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NULL_STATE_ERR; }
        return -1.34972951105;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = -1.34972951105;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_Esoil) || !isfinite(in_H1) || !isfinite(in_H2) || !isfinite(in_N) || !isfinite(in_ecc) || !isfinite(in_gammaG)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_Esoil < 24.0644806) || (in_Esoil > 119.4874594) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_H2 < 0.99) || (in_H2 > 2.01) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26) || (in_gammaG < 0.898) || (in_gammaG > 1.102));

    const double si_Dbot_raw = in_Dbot;
    const double si_Esoil_raw = (in_Esoil * 1000000.0);
    const double si_H1_raw = in_H1;
    const double si_H2_raw = in_H2;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    const double si_gammaG_raw = in_gammaG;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_Esoil_raw) / 70386850.0);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_H2_raw) / 1.5);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    const double t_ssa_2 = ((si_ecc_raw) / 15.49095);
    if (!isfinite(t_ssa_2)) { domain_fault = true; }
    const double t_ssa_3 = ((si_Dbot_raw) / 20.0);
    if (!isfinite(t_ssa_3)) { domain_fault = true; }
    double g_lg_1 = ((si_N_raw) / 2000000.0);
    if (!isfinite(g_lg_1) || g_lg_1 <= 1e-18) { domain_fault = true; g_lg_1 = 1.0; }
    double g_lg_2 = t_ssa_3;
    if (!isfinite(g_lg_2) || g_lg_2 <= 1e-18) { domain_fault = true; g_lg_2 = 1.0; }
    double g_lg_3 = (((si_Dbot_raw * si_Dbot_raw)) / 400.0);
    if (!isfinite(g_lg_3) || g_lg_3 <= 1e-18) { domain_fault = true; g_lg_3 = 1.0; }
    const double y_si_out = (((-(((1212016.6488379186 * t_ssa_3) * (((t_ssa_2 + (0.11928047866730815 * t_ssa_1)) + (t_ssa_2 * log(g_lg_1))) - 0.21247180545916233)))) - (((((120795.04995469323 * t_ssa_2) * si_H1_raw) * (t_ssa_0 + t_ssa_1))) / 1.2)) - (((((1212016.6488379186 * t_ssa_2) * (t_ssa_0 - 3.8799453698929636)) * (t_ssa_2 - si_gammaG_raw)) * log(g_lg_2)) * log(g_lg_3)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < -5366151.2957999995) || (out_plant > 1251650.7555)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_fem_wind_foundation_mr_t_eval(double in_Dbot, double in_Esoil, double in_H1, double in_H2, double in_N, double in_ecc, double in_gammaG, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mr_t_state_t tmp_state;
    formuladora_fem_wind_foundation_mr_t_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mr_t_step(&tmp_state, in_Dbot, in_Esoil, in_H1, in_H2, in_N, in_ecc, in_gammaG, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_H */
