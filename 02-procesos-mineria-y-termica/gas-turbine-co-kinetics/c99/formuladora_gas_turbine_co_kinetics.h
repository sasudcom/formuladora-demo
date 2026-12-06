/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_gas_turbine_co_kinetics.h       */
/* Caso: gas_turbine_co_kinetics | SHA-256 Expediente: 160f60ef9d91d1a9c7eb36d3... */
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

static inline double formuladora_gas_turbine_co_kinetics_step(formuladora_gas_turbine_co_kinetics_state_t *state, double in_AP, double in_AT, double in_TAT, double in_TEY, double in_TIT, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_NULL_STATE_ERR; }
        return 1.5242;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1.5242;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_AP) || !isfinite(in_AT) || !isfinite(in_TAT) || !isfinite(in_TEY) || !isfinite(in_TIT)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_AP < 985.3665) || (in_AP > 1034.6835) || (in_AT < -0.05654149999999847) || (in_AT > 35.27539149999998) || (in_TAT < 512.0684) || (in_TAT > 550.9916000000001) || (in_TEY < 99.4256) || (in_TEY > 175.35440000000003) || (in_TIT < 999.7999999999998) || (in_TIT > 1101.7999999999997)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_CO_KINETICS_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_AP_raw = (in_AP * 100.0);
    const double si_AT_raw = (in_AT + 273.15);
    const double si_TAT_raw = (in_TAT + 273.15);
    const double si_TEY_raw = (in_TEY * 3600000000.0);
    const double si_TIT_raw = (in_TIT + 273.15);
    state->initialized = true;

    bool domain_fault = false;
    const double g_sq_1 = (si_AP_raw * si_AP_raw);
    double g_den_2 = si_TAT_raw;
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    const double g_sq_3 = (si_AT_raw * si_AT_raw);
    const double g_sq_4 = (si_TEY_raw * si_TEY_raw);
    double g_den_5 = (((((g_sq_3 * g_sq_3) * (si_TAT_raw * si_TAT_raw * si_TAT_raw)) * (g_sq_4 * g_sq_4)) * (si_TIT_raw * si_TIT_raw * si_TIT_raw)) * 1.0521914554515456e+20);
    if (!isfinite(g_den_5) || fabs(g_den_5) <= 1e-15) { domain_fault = true; g_den_5 = 1.0; }
    const double y_si_out = (((-(((((((1.551389681211228e-05 * (g_sq_1 * g_sq_1)) * 7204048243.867874) * 557523050.4304639) * 5.379907015547487e+46) * 2525735250.1316247) * ((6.6740930757696155 + (((823.04 * ((((0.45131926392394656 * (si_TEY_raw * si_TEY_raw * si_TEY_raw))) / 1.1170717711390771e+35) - 6.2232915879157735))) / g_den_2)) - ((si_TEY_raw) / 481608000000.0)))))) / g_den_5);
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

static inline double formuladora_gas_turbine_co_kinetics_eval(double in_AP, double in_AT, double in_TAT, double in_TEY, double in_TIT, double safe_default, int *quality_code) {
    formuladora_gas_turbine_co_kinetics_state_t tmp_state;
    formuladora_gas_turbine_co_kinetics_init(&tmp_state, safe_default);
    return formuladora_gas_turbine_co_kinetics_step(&tmp_state, in_AP, in_AT, in_TAT, in_TEY, in_TIT, 3600.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_GAS_TURBINE_CO_KINETICS_H */
