/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_gas_turbine_power_15k.h         */
/* Caso: gas_turbine_power_15k | SHA-256 Expediente: 7f9a3f1bd366ec8e16d76f26... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_GAS_TURBINE_POWER_15K_H
#define SASUD_FORMULADORA_GAS_TURBINE_POWER_15K_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_OK = 0,
    FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_NULL_STATE_ERR = 5
} formuladora_gas_turbine_power_15k_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_gas_turbine_power_15k_state_t;

static inline void formuladora_gas_turbine_power_15k_init(formuladora_gas_turbine_power_15k_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 133.77;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_gas_turbine_power_15k_step(formuladora_gas_turbine_power_15k_state_t *state, double in_AP, double in_AT, double in_CDP, double in_TIT, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_NULL_STATE_ERR; }
        return 133.77;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 133.77;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_AP) || !isfinite(in_AT) || !isfinite(in_CDP) || !isfinite(in_TIT)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_AP < 985.3665) || (in_AP > 1034.6835) || (in_AT < -0.05654149999999847) || (in_AT > 35.27539149999998) || (in_CDP < 9.823344) || (in_CDP > 15.133056) || (in_TIT < 999.7999999999998) || (in_TIT > 1101.7999999999997)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_AP_raw = (in_AP * 100.0);
    const double si_AT_raw = (in_AT + 273.15);
    const double si_CDP_raw = (in_CDP * 100000.0);
    const double si_TIT_raw = (in_TIT + 273.15);
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_AP_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double t_ssa_0 = ((si_CDP_raw) / g_den_1);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_sq_2 = t_ssa_0;
    if (!isfinite(g_sq_2) || g_sq_2 < (-1e-12)) { domain_fault = true; g_sq_2 = 0.0; } else if (g_sq_2 < 0.0) { g_sq_2 = 0.0; }
    double g_den_3 = (si_AP_raw * si_AP_raw);
    if (!isfinite(g_den_3) || fabs(g_den_3) <= 1e-15) { domain_fault = true; g_den_3 = 1.0; }
    double g_ex_4 = (-(t_ssa_0));
    if (!isfinite(g_ex_4) || fabs(g_ex_4) > 80.0) { domain_fault = true; g_ex_4 = 0.0; }
    double g_den_5 = si_TIT_raw;
    if (!isfinite(g_den_5) || fabs(g_den_5) <= 1e-15) { domain_fault = true; g_den_5 = 1.0; }
    const double y_si_out = ((656327.4070229642 * si_CDP_raw) * ((((107.2911723701762 * sqrt(g_sq_2)) - (((14.301023197618314 * (si_CDP_raw * si_CDP_raw))) / g_den_3)) * exp(g_ex_4)) - ((((1.7654230868851406 * si_AT_raw) - si_TIT_raw)) / g_den_5)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 3600000000.0);
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 546.8100000000001)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_GAS_TURBINE_POWER_15K_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_gas_turbine_power_15k_eval(double in_AP, double in_AT, double in_CDP, double in_TIT, double safe_default, int *quality_code) {
    formuladora_gas_turbine_power_15k_state_t tmp_state;
    formuladora_gas_turbine_power_15k_init(&tmp_state, safe_default);
    return formuladora_gas_turbine_power_15k_step(&tmp_state, in_AP, in_AT, in_CDP, in_TIT, 3600.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_GAS_TURBINE_POWER_15K_H */
