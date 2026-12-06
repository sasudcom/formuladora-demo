/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_gas_turbine_co_kinetics.h       */
/* Caso: gas_turbine_co_kinetics | SHA-256 Expediente: b88c2575ca5c1c048592a2ca... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_H
#define SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_OK = 0,
    FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_NULL_STATE_ERR = 5
} formuladora_gas_turbine_co_kinetics_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_gas_turbine_co_kinetics_state_t;

static inline void formuladora_gas_turbine_co_kinetics_init(formuladora_gas_turbine_co_kinetics_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 1.5242;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_gas_turbine_co_kinetics_step(formuladora_gas_turbine_co_kinetics_state_t *state, double in_AH, double in_TIT, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_NULL_STATE_ERR; }
        return 1.5242;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1.5242;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_AH) || !isfinite(in_TIT)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_AH < 26.777040000000003) || (in_AH > 100.2) || (in_TIT < 999.7999999999998) || (in_TIT > 1101.7999999999997)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_AH_raw = (in_AH * 0.01);
    const double si_TIT_raw = (in_TIT + 273.15);
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_TIT_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    double g_ex_2 = ((si_AH_raw + ((60139.7770038617) / g_den_1)) - 0.8226600000000001);
    if (!isfinite(g_ex_2) || fabs(g_ex_2) > 80.0) { domain_fault = true; g_ex_2 = 0.0; }
    const double y_si_out = (1.0070613101304819e-25 * exp(g_ex_2));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1e-06);
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 264.61606245)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_gas_turbine_co_kinetics_eval(double in_AH, double in_TIT, double safe_default, int *quality_code) {
    formuladora_gas_turbine_co_kinetics_state_t tmp_state;
    formuladora_gas_turbine_co_kinetics_init(&tmp_state, safe_default);
    return formuladora_gas_turbine_co_kinetics_step(&tmp_state, in_AH, in_TIT, 3600.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_H */
