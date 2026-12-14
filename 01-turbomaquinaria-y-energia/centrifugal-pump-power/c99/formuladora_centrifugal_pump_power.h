/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_centrifugal_pump_power.h        */
/* Caso: centrifugal_pump_power | SHA-256 Expediente: 90caf6e0839ff60778e0e6c3... */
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

static inline double formuladora_centrifugal_pump_power_step(formuladora_centrifugal_pump_power_state_t *state, double in_D, double in_Q, double in_delta_p, double in_mu, double in_n, double in_rho, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_NULL_STATE_ERR; }
        return 16724.667415888507;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 16724.667415888507;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_D) || !isfinite(in_Q) || !isfinite(in_delta_p) || !isfinite(in_mu) || !isfinite(in_n) || !isfinite(in_rho)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_CENTRIFUGAL_PUMP_POWER_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_D < 0.22744901227713013) || (in_D > 0.4803827465598631) || (in_Q < 0.0042927227674676655) || (in_Q > 0.709233564318794) || (in_delta_p < 8062.969747860198) || (in_delta_p > 583180.9166566945) || (in_mu < 0.00048626454507695604) || (in_mu > 0.0077551260430908445) || (in_n < 19.614271962919574) || (in_n > 58.36533601810979) || (in_rho < 846.5396935614529) || (in_rho > 1083.8319846615668));

    const double si_D_raw = in_D;
    const double si_Q_raw = in_Q;
    const double si_delta_p_raw = in_delta_p;
    const double si_mu_raw = in_mu;
    const double si_n_raw = in_n;
    const double si_rho_raw = in_rho;
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_n_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double t_ssa_0 = ((1.0) / g_den_1);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_den_2 = ((si_D_raw * si_D_raw) * si_rho_raw);
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_rpb_3 = (((t_ssa_0 * si_mu_raw)) / g_den_2);
    if (!isfinite(g_rpb_3) || g_rpb_3 <= 1.0e-18) { domain_fault = true; g_rpb_3 = 1.0; }
    if (fabs((1.191615511045588) * log(g_rpb_3)) > 80.0) { domain_fault = true; g_rpb_3 = 1.0; }
    double g_den_4 = (si_D_raw * si_D_raw * si_D_raw);
    if (!isfinite(g_den_4) || fabs(g_den_4) <= 1e-15) { domain_fault = true; g_den_4 = 1.0; }
    const double g_pw_5 = (0.07183270806178202 - (((t_ssa_0 * si_Q_raw)) / g_den_4));
    const double y_si_out = (((si_Q_raw * si_delta_p_raw) * ((1.1855663260548381 + (144476.30101797986 * pow(g_rpb_3, 1.191615511045588))) + (112.28930465079809 * (g_pw_5 * g_pw_5)))) + (((0.0025144405710794417 * si_rho_raw) * (si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw)) * (si_n_raw * si_n_raw * si_n_raw)));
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

static inline double formuladora_centrifugal_pump_power_eval(double in_D, double in_Q, double in_delta_p, double in_mu, double in_n, double in_rho, double safe_default, int *quality_code) {
    formuladora_centrifugal_pump_power_state_t tmp_state;
    formuladora_centrifugal_pump_power_init(&tmp_state, safe_default);
    return formuladora_centrifugal_pump_power_step(&tmp_state, in_D, in_Q, in_delta_p, in_mu, in_n, in_rho, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_CENTRIFUGAL_PUMP_POWER_H */
