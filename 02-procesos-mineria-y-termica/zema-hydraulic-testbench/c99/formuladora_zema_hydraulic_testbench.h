/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_zema_hydraulic_testbench.h      */
/* Caso: zema_hydraulic_testbench | SHA-256 Expediente: 7aae53bd0a8130122868e2d9... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_H
#define SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_OK = 0,
    FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_NULL_STATE_ERR = 5
} formuladora_zema_hydraulic_testbench_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_zema_hydraulic_testbench_state_t;

static inline void formuladora_zema_hydraulic_testbench_init(formuladora_zema_hydraulic_testbench_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 2477.497;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_zema_hydraulic_testbench_step(formuladora_zema_hydraulic_testbench_state_t *state, double in_P_pump, double in_Q_cool, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_NULL_STATE_ERR; }
        return 2477.497;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 2477.497;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_P_pump) || !isfinite(in_Q_cool)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_P_pump < 140.9783665) || (in_P_pump > 192.0205435) || (in_Q_cool < 8.999801000000001) || (in_Q_cool > 10.228798999999999)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_P_pump_raw = (in_P_pump * 100000.0);
    const double si_Q_cool_raw = (in_Q_cool * 1.6666666666666667e-05);
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_Q_cool_raw) / 0.00016092808333333336);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_lg_1 = t_ssa_0;
    if (!isfinite(g_lg_1) || g_lg_1 <= 1e-18) { domain_fault = true; g_lg_1 = 1.0; }
    const double t_ssa_1 = log(g_lg_1);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    double g_rpb_2 = ((si_P_pump_raw) / 15349434.0);
    if (!isfinite(g_rpb_2) || g_rpb_2 <= 1.0e-18) { domain_fault = true; g_rpb_2 = 1.0; }
    if (fabs((0.866431913571911) * log(g_rpb_2)) > 80.0) { domain_fault = true; g_rpb_2 = 1.0; }
    const double y_si_out = (((2391.0172102391557 * pow(g_rpb_2, 0.866431913571911)) + (934.1618581321096 * t_ssa_1)) + ((2391.0172102391557 * t_ssa_0) * (t_ssa_1 * t_ssa_1)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 6944.414999999999)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_zema_hydraulic_testbench_eval(double in_P_pump, double in_Q_cool, double safe_default, int *quality_code) {
    formuladora_zema_hydraulic_testbench_state_t tmp_state;
    formuladora_zema_hydraulic_testbench_init(&tmp_state, safe_default);
    return formuladora_zema_hydraulic_testbench_step(&tmp_state, in_P_pump, in_Q_cool, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_H */
