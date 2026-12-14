/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_zema_hydraulic_testbench.h      */
/* Caso: zema_hydraulic_testbench | SHA-256 Expediente: 980e228c5e5096ece4fbf1a5... */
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

static inline double formuladora_zema_hydraulic_testbench_step(formuladora_zema_hydraulic_testbench_state_t *state, double in_P_pump, double in_Q_work, double in_T_oil, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_NULL_STATE_ERR; }
        return 2477.497;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 2477.497;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_P_pump) || !isfinite(in_Q_work) || !isfinite(in_T_oil)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_P_pump < 140.9783665) || (in_P_pump > 192.0205435) || (in_Q_work < 0.0) || (in_Q_work > 8.030658500000001) || (in_T_oil < 34.90520200000003) || (in_T_oil > 56.01899800000001)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_P_pump_raw = (in_P_pump * 100000.0);
    const double si_Q_work_raw = (in_Q_work * 1.6666666666666667e-05);
    const double si_T_oil_raw = (in_T_oil + 273.15);
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_T_oil_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double y_si_out = (((((549382.7445676683) / g_den_1) + (0.0001364739826446614 * si_P_pump_raw)) + ((0.007460023017667985 * si_P_pump_raw) * si_Q_work_raw)) - 1442.344596276958);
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

static inline double formuladora_zema_hydraulic_testbench_eval(double in_P_pump, double in_Q_work, double in_T_oil, double safe_default, int *quality_code) {
    formuladora_zema_hydraulic_testbench_state_t tmp_state;
    formuladora_zema_hydraulic_testbench_init(&tmp_state, safe_default);
    return formuladora_zema_hydraulic_testbench_step(&tmp_state, in_P_pump, in_Q_work, in_T_oil, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_ZEMA_HYDRAULIC_TESTBENCH_H */
