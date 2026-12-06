/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_centrifugal_pump_power.h        */
/* Caso: centrifugal_pump_power | SHA-256 Expediente: d0408d6dd1bfb7719aae2a43... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_CENTRIFUGAL_PUMP_POWER_H
#define SASUD_FORMULADORA_CENTRIFUGAL_PUMP_POWER_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_OK = 0,
    FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_NULL_STATE_ERR = 5
} formuladora_centrifugal_pump_power_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_centrifugal_pump_power_state_t;

static inline void formuladora_centrifugal_pump_power_init(formuladora_centrifugal_pump_power_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 16724.667415888507;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_centrifugal_pump_power_step(formuladora_centrifugal_pump_power_state_t *state, double in_D, double in_Q, double in_delta_p, double in_n, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_NULL_STATE_ERR; }
        return 16724.667415888507;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 16724.667415888507;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_D) || !isfinite(in_Q) || !isfinite(in_delta_p) || !isfinite(in_n)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_D < 0.22744901227713013) || (in_D > 0.4803827465598631) || (in_Q < 0.0042927227674676655) || (in_Q > 0.709233564318794) || (in_delta_p < 8062.969747860198) || (in_delta_p > 583180.9166566945) || (in_n < 19.614271962919574) || (in_n > 58.36533601810979));

    const double si_D_raw = in_D;
    const double si_Q_raw = in_Q;
    const double si_delta_p_raw = in_delta_p;
    const double si_n_raw = in_n;
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = ((si_D_raw * si_D_raw * si_D_raw) * si_n_raw);
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double g_pw_2 = (17.74543587775192 - (((118.33316719148597 * si_Q_raw)) / g_den_1));
    double g_den_3 = ((si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw) * (si_n_raw * si_n_raw * si_n_raw));
    if (!isfinite(g_den_3) || fabs(g_den_3) <= 1e-15) { domain_fault = true; g_den_3 = 1.0; }
    const double y_si_out = ((si_Q_raw * si_delta_p_raw) * (1.5310710834108923 - ((((si_Q_raw * si_Q_raw * si_Q_raw) * (g_pw_2 * g_pw_2 * g_pw_2))) / g_den_3)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 460541791745.7853)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_centrifugal_pump_power_eval(double in_D, double in_Q, double in_delta_p, double in_n, double safe_default, int *quality_code) {
    formuladora_centrifugal_pump_power_state_t tmp_state;
    formuladora_centrifugal_pump_power_init(&tmp_state, safe_default);
    return formuladora_centrifugal_pump_power_step(&tmp_state, in_D, in_Q, in_delta_p, in_n, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_CENTRIFUGAL_PUMP_POWER_H */
