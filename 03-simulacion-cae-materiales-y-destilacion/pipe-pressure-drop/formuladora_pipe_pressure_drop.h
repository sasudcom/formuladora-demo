/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_pipe_pressure_drop.h            */
/* Caso: pipe_pressure_drop | SHA-256 Expediente: 3d481a37b3e0a3ebe9572bd6... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_PIPE_PRESSURE_DROP_H
#define SASUD_FORMULADORA_PIPE_PRESSURE_DROP_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_OK = 0,
    FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_NULL_STATE_ERR = 5
} formuladora_pipe_pressure_drop_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_pipe_pressure_drop_state_t;

static inline void formuladora_pipe_pressure_drop_init(formuladora_pipe_pressure_drop_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 36191.179062585805;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_pipe_pressure_drop_step(formuladora_pipe_pressure_drop_state_t *state, double in_D, double in_L, double in_Q, double in_epsilon, double in_mu, double in_rho, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_NULL_STATE_ERR; }
        return 36191.179062585805;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 36191.179062585805;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_D) || !isfinite(in_L) || !isfinite(in_Q) || !isfinite(in_epsilon) || !isfinite(in_mu) || !isfinite(in_rho)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_D < 0.08209265177519705) || (in_D > 0.19931871516034605) || (in_L < 59.883095170606936) || (in_L > 236.8069262961379) || (in_Q < 0.002360670473285864) || (in_Q > 0.12406423807453913) || (in_epsilon < 4.9634636555953295e-06) || (in_epsilon > 0.0004016147304611585) || (in_mu < 0.000526163018492251) || (in_mu > 0.005362109186285448) || (in_rho < 876.771217020281) || (in_rho > 1065.906550807288)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_D_raw = in_D;
    const double si_L_raw = in_L;
    const double si_Q_raw = in_Q;
    const double si_epsilon_raw = in_epsilon;
    const double si_mu_raw = in_mu;
    const double si_rho_raw = in_rho;
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = (((((si_D_raw * si_D_raw * si_D_raw * si_D_raw * si_D_raw) * 148.35545264180564) * 0.0011934203675649105) * 969.19477147571) * ((((((0.03631118110850306 * si_epsilon_raw)) / 3.7035592937273e-05) + (((0.03631118110850306 * si_mu_raw)) / 0.0017210391905492)) - 1.0) - (((0.03631118110850306 * si_Q_raw)) / 0.0345459168001793)));
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double y_si_out = (((-(((((38039.54416588743 * si_L_raw) * si_rho_raw) * (si_Q_raw * si_Q_raw)) * 6.410297288664966e-05)))) / g_den_1);
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 2022833.1232544922)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_PIPE_PRESSURE_DROP_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_pipe_pressure_drop_eval(double in_D, double in_L, double in_Q, double in_epsilon, double in_mu, double in_rho, double safe_default, int *quality_code) {
    formuladora_pipe_pressure_drop_state_t tmp_state;
    formuladora_pipe_pressure_drop_init(&tmp_state, safe_default);
    return formuladora_pipe_pressure_drop_step(&tmp_state, in_D, in_L, in_Q, in_epsilon, in_mu, in_rho, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_PIPE_PRESSURE_DROP_H */
