/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_concrete_strength_uci165.h      */
/* Caso: concrete_strength_uci165 | SHA-256 Expediente: aec8bf8755088445bbb8dc8d... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_CONCRETE_STRENGTH_UCI165_H
#define SASUD_FORMULADORA_CONCRETE_STRENGTH_UCI165_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_OK = 0,
    FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_NULL_STATE_ERR = 5
} formuladora_concrete_strength_uci165_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_concrete_strength_uci165_state_t;

static inline void formuladora_concrete_strength_uci165_init(formuladora_concrete_strength_uci165_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 32.96;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_concrete_strength_uci165_step(formuladora_concrete_strength_uci165_state_t *state, double in_Age, double in_Cement, double in_Fly_Ash, double in_Slag, double in_Water, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_NULL_STATE_ERR; }
        return 32.96;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 32.96;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Age) || !isfinite(in_Cement) || !isfinite(in_Fly_Ash) || !isfinite(in_Slag) || !isfinite(in_Water)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Age < 0.0) || (in_Age > 368.64) || (in_Cement < 97.74) || (in_Cement > 532.26) || (in_Fly_Ash < 0.0) || (in_Fly_Ash > 202.101) || (in_Slag < 0.0) || (in_Slag > 362.99399999999997) || (in_Water < 120.548) || (in_Water > 248.252));

    const double si_Age_raw = (in_Age * 86400.0);
    const double si_Cement_raw = in_Cement;
    const double si_Fly_Ash_raw = in_Fly_Ash;
    const double si_Slag_raw = in_Slag;
    const double si_Water_raw = in_Water;
    state->initialized = true;

    bool domain_fault = false;
    double g_sq_1 = ((si_Age_raw) / 2419200.0);
    if (!isfinite(g_sq_1) || g_sq_1 < (-1e-12)) { domain_fault = true; g_sq_1 = 0.0; } else if (g_sq_1 < 0.0) { g_sq_1 = 0.0; }
    double g_ex_2 = (-((1.1579294839941203 * sqrt(g_sq_1))));
    if (!isfinite(g_ex_2) || fabs(g_ex_2) > 80.0) { domain_fault = true; g_ex_2 = 0.0; }
    double g_den_3 = ((si_Cement_raw + (0.5852999193875796 * si_Fly_Ash_raw)) + (0.7642292806443151 * si_Slag_raw));
    if (!isfinite(g_den_3) || fabs(g_den_3) <= 1e-15) { domain_fault = true; g_den_3 = 1.0; }
    double g_ex_4 = (((-((2.323077391679051 * si_Water_raw)))) / g_den_3);
    if (!isfinite(g_ex_4) || fabs(g_ex_4) > 80.0) { domain_fault = true; g_ex_4 = 0.0; }
    const double y_si_out = ((175803175.88757226 * (1.0 - exp(g_ex_2))) * exp(g_ex_4));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 82750000.0)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_CONCRETE_STRENGTH_UCI165_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_concrete_strength_uci165_eval(double in_Age, double in_Cement, double in_Fly_Ash, double in_Slag, double in_Water, double safe_default, int *quality_code) {
    formuladora_concrete_strength_uci165_state_t tmp_state;
    formuladora_concrete_strength_uci165_init(&tmp_state, safe_default);
    return formuladora_concrete_strength_uci165_step(&tmp_state, in_Age, in_Cement, in_Fly_Ash, in_Slag, in_Water, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_CONCRETE_STRENGTH_UCI165_H */
