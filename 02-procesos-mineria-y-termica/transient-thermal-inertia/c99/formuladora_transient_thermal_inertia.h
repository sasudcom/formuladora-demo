/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_transient_thermal_inertia.h     */
/* Caso: transient_thermal_inertia | SHA-256 Expediente: 0867f18cabab5f20a4140721... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_TRANSIENT_THERMAL_INERTIA_H
#define SASUD_FORMULADORA_TRANSIENT_THERMAL_INERTIA_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_OK = 0,
    FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_NULL_STATE_ERR = 5
} formuladora_transient_thermal_inertia_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
    double state_zoh_x2_lpf;
} formuladora_transient_thermal_inertia_state_t;

static inline void formuladora_transient_thermal_inertia_init(formuladora_transient_thermal_inertia_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 331.5784526365835;
    state->initialized = false;
    state->last_valid_out = clean_default;
    state->state_zoh_x2_lpf = 0.0;
}

static inline double formuladora_transient_thermal_inertia_step(formuladora_transient_thermal_inertia_state_t *state, double in_x1, double in_x2, double in_x3, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_NULL_STATE_ERR; }
        return 331.5784526365835;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 331.5784526365835;
    }
    if (!isfinite(in_x1) || !isfinite(in_x2) || !isfinite(in_x3) || !isfinite(dt_scan_s) || (dt_scan_s <= 0.0) || (dt_scan_s > 1.0e9)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_x1 < 291.41) || (in_x1 > 300.59) || (in_x2 < 602.1438164172691) || (in_x2 > 16710.88280775835) || (in_x3 < 194.6557200393805) || (in_x3 > 204.2117183626023)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_x1_raw = in_x1;
    const double si_x2_raw = in_x2;
    const double si_x3_raw = in_x3;
    const formuladora_transient_thermal_inertia_state_t prev_state = *state;
    double si_dyn_x2_lpf = 0.0;
    if (!state->initialized || reset) {
        state->state_zoh_x2_lpf = si_x2_raw;
        si_dyn_x2_lpf = state->state_zoh_x2_lpf;
        state->initialized = true;
    } else {
        const double alpha_zoh_x2_lpf = exp(-dt_scan_s / 84.0);
        state->state_zoh_x2_lpf = ((1.0 - alpha_zoh_x2_lpf) * si_x2_raw) + (alpha_zoh_x2_lpf * state->state_zoh_x2_lpf);
        si_dyn_x2_lpf = state->state_zoh_x2_lpf;
    }

    bool domain_fault = false;
    double g_den_1 = si_x3_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double t_ssa_0 = ((1.0) / g_den_1);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_den_2 = si_x1_raw;
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_ex_3 = (((-(((0.0013221198637112476 * t_ssa_0) * si_x2_raw)))) / g_den_2);
    if (!isfinite(g_ex_3) || fabs(g_ex_3) > 80.0) { domain_fault = true; g_ex_3 = 0.0; }
    const double y_si_out = ((t_ssa_0 * si_dyn_x2_lpf) + (si_x1_raw * exp(g_ex_3)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        *state = prev_state;
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 738.1043610415882)) {
        *state = prev_state;
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_TRANSIENT_THERMAL_INERTIA_QUALITY_OK; }
    return out_plant;
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_TRANSIENT_THERMAL_INERTIA_H */
