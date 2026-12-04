/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_chemical_reactor_cstr.h         */
/* Caso: chemical_reactor_cstr | SHA-256 Expediente: b6e81126df6940b190313060... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_H
#define SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_OK = 0,
    FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_NULL_STATE_ERR = 5
} formuladora_chemical_reactor_cstr_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_chemical_reactor_cstr_state_t;

static inline void formuladora_chemical_reactor_cstr_init(formuladora_chemical_reactor_cstr_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 0.24330000000000002;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_chemical_reactor_cstr_step(formuladora_chemical_reactor_cstr_state_t *state, double in_C_A0, double in_F_feed, double in_T_react, double in_V_liq, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_NULL_STATE_ERR; }
        return 0.24330000000000002;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 0.24330000000000002;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_C_A0) || !isfinite(in_F_feed) || !isfinite(in_T_react) || !isfinite(in_V_liq)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_C_A0 < 115.01349) || (in_C_A0 > 624.8615100000001) || (in_F_feed < 17.326792) || (in_F_feed > 95.765608) || (in_T_react < 51.50855999999997) || (in_T_react > 112.54944000000002) || (in_V_liq < 0.342311) || (in_V_liq > 1.157189)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_C_A0_raw = in_C_A0;
    const double si_F_feed_raw = (in_F_feed * 1.6666666666666667e-05);
    const double si_T_react_raw = (in_T_react + 273.15);
    const double si_V_liq_raw = in_V_liq;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_T_react_raw) / 354.91999999999996);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_den_1 = (si_V_liq_raw * 0.0012085432807803437);
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    double g_sq_2 = ((si_F_feed_raw) / g_den_1);
    if (!isfinite(g_sq_2) || g_sq_2 < (-1e-12)) { domain_fault = true; g_sq_2 = 0.0; } else if (g_sq_2 < 0.0) { g_sq_2 = 0.0; }
    double g_den_3 = (t_ssa_0 - 0.2472668327139449);
    if (!isfinite(g_den_3) || fabs(g_den_3) <= 1e-15) { domain_fault = true; g_den_3 = 1.0; }
    const double y_si_out = (-(((si_C_A0_raw * si_F_feed_raw) * ((0.2087594920056615 + ((t_ssa_0 - 1.114621539597509) * ((t_ssa_0 + (((si_T_react_raw * si_T_react_raw)) / 125968.20639999997)) - ((sqrt(g_sq_2)) / g_den_3)))) - t_ssa_0))));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 5.898149999999999)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CHEMICAL_REACTOR_CSTR_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_chemical_reactor_cstr_eval(double in_C_A0, double in_F_feed, double in_T_react, double in_V_liq, double safe_default, int *quality_code) {
    formuladora_chemical_reactor_cstr_state_t tmp_state;
    formuladora_chemical_reactor_cstr_init(&tmp_state, safe_default);
    return formuladora_chemical_reactor_cstr_step(&tmp_state, in_C_A0, in_F_feed, in_T_react, in_V_liq, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_CHEMICAL_REACTOR_CSTR_H */
