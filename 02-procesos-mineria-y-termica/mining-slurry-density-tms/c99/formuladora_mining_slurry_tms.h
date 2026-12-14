/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_mining_slurry_tms.h             */
/* Caso: mining_slurry_tms | SHA-256 Expediente: e8b00d2e088d86d3349fcb81... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_MINING_SLURRY_TMS_H
#define SASUD_FORMULADORA_MINING_SLURRY_TMS_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_MINING_SLURRY_TMS_QUALITY_OK = 0,
    FORMULADORA_MINING_SLURRY_TMS_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_MINING_SLURRY_TMS_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_MINING_SLURRY_TMS_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_MINING_SLURRY_TMS_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_MINING_SLURRY_TMS_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_MINING_SLURRY_TMS_QUALITY_NULL_STATE_ERR = 5
} formuladora_mining_slurry_tms_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_mining_slurry_tms_state_t;

static inline void formuladora_mining_slurry_tms_init(formuladora_mining_slurry_tms_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 398.32574999999997;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_mining_slurry_tms_step(formuladora_mining_slurry_tms_state_t *state, double in_Q_pulp, double in_dP_exc, double in_dP_fric, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_MINING_SLURRY_TMS_QUALITY_NULL_STATE_ERR; }
        return 398.32574999999997;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 398.32574999999997;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Q_pulp) || !isfinite(in_dP_exc) || !isfinite(in_dP_fric)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_MINING_SLURRY_TMS_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_Q_pulp < 353.00081) || (in_Q_pulp > 1127.40419) || (in_dP_exc < 4.5350988) || (in_dP_exc > 18.8305212) || (in_dP_fric < 0.564025) || (in_dP_fric > 7.556635)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_MINING_SLURRY_TMS_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_Q_pulp_raw = (in_Q_pulp * 0.0002777777777777778);
    const double si_dP_exc_raw = (in_dP_exc * 1000.0);
    const double si_dP_fric_raw = (in_dP_fric * 1000.0);
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_dP_exc_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double y_si_out = (((0.0649109093420207 * si_Q_pulp_raw) * si_dP_exc_raw) * fabs((((si_dP_exc_raw - (0.3383334553898627 * si_dP_fric_raw))) / g_den_1)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_MINING_SLURRY_TMS_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 0.2777777777777778);
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 6408.557999999999)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_MINING_SLURRY_TMS_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_MINING_SLURRY_TMS_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_mining_slurry_tms_eval(double in_Q_pulp, double in_dP_exc, double in_dP_fric, double safe_default, int *quality_code) {
    formuladora_mining_slurry_tms_state_t tmp_state;
    formuladora_mining_slurry_tms_init(&tmp_state, safe_default);
    return formuladora_mining_slurry_tms_step(&tmp_state, in_Q_pulp, in_dP_exc, in_dP_fric, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_MINING_SLURRY_TMS_H */
