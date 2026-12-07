/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_combined_cycle_plant.h          */
/* Caso: combined_cycle_plant | SHA-256 Expediente: deba3fcec88a9625eee071f4... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_H
#define SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_OK = 0,
    FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_NULL_STATE_ERR = 5
} formuladora_combined_cycle_plant_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_combined_cycle_plant_state_t;

static inline void formuladora_combined_cycle_plant_init(formuladora_combined_cycle_plant_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 455.6;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_combined_cycle_plant_step(formuladora_combined_cycle_plant_state_t *state, double in_AP, double in_AT, double in_RH, double in_V, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_NULL_STATE_ERR; }
        return 455.6;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 455.6;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_AP) || !isfinite(in_AT) || !isfinite(in_RH) || !isfinite(in_V)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_AP < 992.7081000000001) || (in_AP > 1033.7019) || (in_AT < 1.5036000000000023) || (in_AT > 32.756399999999985) || (in_RH < 28.096499999999995) || (in_RH > 100.16) || (in_V < 24.8111) || (in_V > 80.7989)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_AP_raw = (in_AP * 100.0);
    const double si_AT_raw = (in_AT + 273.15);
    const double si_RH_raw = (in_RH * 0.01);
    const double si_V_raw = (in_V * 1333.22387415);
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_V_raw) / 65221.311923418005);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_AP_raw) / 101344.0);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    double g_den_1 = (si_AP_raw * si_AP_raw);
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    double g_den_2 = si_AT_raw;
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_lg_3 = t_ssa_1;
    if (!isfinite(g_lg_3) || g_lg_3 <= 1e-18) { domain_fault = true; g_lg_3 = 1.0; }
    double g_den_4 = (0.15835622241564534 + t_ssa_0);
    if (!isfinite(g_den_4) || fabs(g_den_4) <= 1e-15) { domain_fault = true; g_den_4 = 1.0; }
    double g_ex_5 = (((-(log(g_lg_3)))) / g_den_4);
    if (!isfinite(g_ex_5) || fabs(g_ex_5) > 80.0) { domain_fault = true; g_ex_5 = 0.0; }
    const double y_si_out = (-((((2757249532.446358 * t_ssa_1) * ((((1.0 + (0.004451263053334224 * si_RH_raw)) + ((((0.005032775261013302 * t_ssa_0) * 10270606336.0)) / g_den_1)) - ((200.81275728849522) / g_den_2)) - (0.0016643840887087624 * si_AT_raw))) * exp(g_ex_5))));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 873.26)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_COMBINED_CYCLE_PLANT_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_combined_cycle_plant_eval(double in_AP, double in_AT, double in_RH, double in_V, double safe_default, int *quality_code) {
    formuladora_combined_cycle_plant_state_t tmp_state;
    formuladora_combined_cycle_plant_init(&tmp_state, safe_default);
    return formuladora_combined_cycle_plant_step(&tmp_state, in_AP, in_AT, in_RH, in_V, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_COMBINED_CYCLE_PLANT_H */
