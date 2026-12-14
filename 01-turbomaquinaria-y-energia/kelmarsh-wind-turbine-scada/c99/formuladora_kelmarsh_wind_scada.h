/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_kelmarsh_wind_scada.h           */
/* Caso: kelmarsh_wind_scada | SHA-256 Expediente: 68e7b435dfe88bb8773f58e1... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_KELMARSH_WIND_SCADA_H
#define SASUD_FORMULADORA_KELMARSH_WIND_SCADA_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_OK = 0,
    FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_NULL_STATE_ERR = 5
} formuladora_kelmarsh_wind_scada_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_kelmarsh_wind_scada_state_t;

static inline void formuladora_kelmarsh_wind_scada_init(formuladora_kelmarsh_wind_scada_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 494.45598000000007;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_kelmarsh_wind_scada_step(formuladora_kelmarsh_wind_scada_state_t *state, double in_T_amb, double in_v_wind, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_NULL_STATE_ERR; }
        return 494.45598000000007;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 494.45598000000007;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_T_amb) || !isfinite(in_v_wind)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_T_amb < 0.9607250000000089) || (in_T_amb > 35.82177500000002) || (in_v_wind < 3.4401534000000003) || (in_v_wind > 9.5598066)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_T_amb_raw = (in_T_amb + 273.15);
    const double si_v_wind_raw = in_v_wind;
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = (si_T_amb_raw * 234.37155758637496);
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    double g_th_2 = (((48.081555401696 * (si_v_wind_raw * si_v_wind_raw * si_v_wind_raw))) / g_den_1);
    if (!isfinite(g_th_2)) { domain_fault = true; g_th_2 = 0.0; } else if (g_th_2 > 40.0) { g_th_2 = 40.0; } else if (g_th_2 < -40.0) { g_th_2 = -40.0; }
    const double y_si_out = ((3112891.7683530645 * tanh(g_th_2)) - 35750.38624651086);
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000.0);
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 11012.486869999999)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_KELMARSH_WIND_SCADA_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_kelmarsh_wind_scada_eval(double in_T_amb, double in_v_wind, double safe_default, int *quality_code) {
    formuladora_kelmarsh_wind_scada_state_t tmp_state;
    formuladora_kelmarsh_wind_scada_init(&tmp_state, safe_default);
    return formuladora_kelmarsh_wind_scada_step(&tmp_state, in_T_amb, in_v_wind, 600.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_KELMARSH_WIND_SCADA_H */
