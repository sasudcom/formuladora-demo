/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_heat_exchanger_deadtime.h       */
/* Caso: heat_exchanger_deadtime | SHA-256 Expediente: 4e17782752405ba8b617e5de... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_HEAT_EXCHANGER_DEADTIME_H
#define SASUD_FORMULADORA_HEAT_EXCHANGER_DEADTIME_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_OK = 0,
    FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_NULL_STATE_ERR = 5
} formuladora_heat_exchanger_deadtime_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
    double buf_fifo_T_hot_in[8];
    int head_fifo_T_hot_in;
    double buf_fifo_m_dot_hot[7];
    int head_fifo_m_dot_hot;
} formuladora_heat_exchanger_deadtime_state_t;

static inline void formuladora_heat_exchanger_deadtime_init(formuladora_heat_exchanger_deadtime_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 1577.43065;
    state->initialized = false;
    state->last_valid_out = clean_default;
    for (int i = 0; i < 8; ++i) { state->buf_fifo_T_hot_in[i] = 0.0; }
    state->head_fifo_T_hot_in = 0;
    for (int i = 0; i < 7; ++i) { state->buf_fifo_m_dot_hot[i] = 0.0; }
    state->head_fifo_m_dot_hot = 0;
}

static inline double formuladora_heat_exchanger_deadtime_step(formuladora_heat_exchanger_deadtime_state_t *state, double in_T_cold_in, double in_T_hot_in, double in_m_dot_cold, double in_m_dot_hot, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_NULL_STATE_ERR; }
        return 1577.43065;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1577.43065;
    }
    if (!isfinite(in_T_cold_in) || !isfinite(in_T_hot_in) || !isfinite(in_m_dot_cold) || !isfinite(in_m_dot_hot) || !isfinite(dt_scan_s) || (dt_scan_s <= 0.0) || (dt_scan_s > 1.0e9)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if (fabs(dt_scan_s - 10.0) > 0.5) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_DT_MISMATCH_HOLD; }
        return state->last_valid_out;
    }
    if ((in_T_cold_in < 20.118730000000024) || (in_T_cold_in > 27.908470000000026) || (in_T_hot_in < 116.84590699999998) || (in_T_hot_in > 158.87939300000002) || (in_m_dot_cold < 5.1708504) || (in_m_dot_cold > 8.4399096) || (in_m_dot_hot < 1.870577) || (in_m_dot_hot > 6.628163000000001)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_T_cold_in_raw = (in_T_cold_in + 273.15);
    const double si_T_hot_in_raw = (in_T_hot_in + 273.15);
    const double si_m_dot_cold_raw = in_m_dot_cold;
    const double si_m_dot_hot_raw = in_m_dot_hot;
    const formuladora_heat_exchanger_deadtime_state_t prev_state = *state;
    double si_T_hot_in = 0.0;
    double si_m_dot_hot = 0.0;
    if (!state->initialized || reset) {
        for (int i = 0; i < 8; ++i) { state->buf_fifo_T_hot_in[i] = si_T_hot_in_raw; }
        state->head_fifo_T_hot_in = 0;
        si_T_hot_in = si_T_hot_in_raw;
        for (int i = 0; i < 7; ++i) { state->buf_fifo_m_dot_hot[i] = si_m_dot_hot_raw; }
        state->head_fifo_m_dot_hot = 0;
        si_m_dot_hot = si_m_dot_hot_raw;
        state->initialized = true;
    } else {
        state->head_fifo_T_hot_in = (state->head_fifo_T_hot_in + 1) % 8;
        state->buf_fifo_T_hot_in[state->head_fifo_T_hot_in] = si_T_hot_in_raw;
        const int read_fifo_T_hot_in = (state->head_fifo_T_hot_in + 1) % 8;
        si_T_hot_in = state->buf_fifo_T_hot_in[read_fifo_T_hot_in];
        state->head_fifo_m_dot_hot = (state->head_fifo_m_dot_hot + 1) % 7;
        state->buf_fifo_m_dot_hot[state->head_fifo_m_dot_hot] = si_m_dot_hot_raw;
        const int read_fifo_m_dot_hot = (state->head_fifo_m_dot_hot + 1) % 7;
        si_m_dot_hot = state->buf_fifo_m_dot_hot[read_fifo_m_dot_hot];
    }

    bool domain_fault = false;
    double g_rpb_1 = ((si_m_dot_cold_raw) / 6.749485);
    if (!isfinite(g_rpb_1) || g_rpb_1 <= 1.0e-18) { domain_fault = true; g_rpb_1 = 1.0; }
    if (fabs((0.6015863355488338) * log(g_rpb_1)) > 80.0) { domain_fault = true; g_rpb_1 = 1.0; }
    double g_den_2 = si_m_dot_hot;
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_rpb_3 = ((4.017725) / g_den_2);
    if (!isfinite(g_rpb_3) || g_rpb_3 <= 1.0e-18) { domain_fault = true; g_rpb_3 = 1.0; }
    if (fabs((0.5768235607179066) * log(g_rpb_3)) > 80.0) { domain_fault = true; g_rpb_3 = 1.0; }
    double g_ex_4 = (-(((2.2896685764551665 * pow(g_rpb_1, 0.6015863355488338)) * pow(g_rpb_3, 0.5768235607179066))));
    if (!isfinite(g_ex_4) || fabs(g_ex_4) > 80.0) { domain_fault = true; g_ex_4 = 0.0; }
    const double y_si_out = (-((((3747.6878098016027 * si_m_dot_hot) * (1.0 - exp(g_ex_4))) * (si_T_cold_in_raw - si_T_hot_in))));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        *state = prev_state;
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000.0);
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 12120.2175)) {
        *state = prev_state;
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_HEAT_EXCHANGER_DEADTIME_QUALITY_OK; }
    return out_plant;
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_HEAT_EXCHANGER_DEADTIME_H */
