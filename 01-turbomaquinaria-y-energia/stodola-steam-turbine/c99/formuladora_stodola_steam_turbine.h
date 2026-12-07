/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_stodola_steam_turbine.h         */
/* Caso: stodola_steam_turbine | SHA-256 Expediente: 4be902b4468c200802a88bdb... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_STODOLA_STEAM_TURBINE_H
#define SASUD_FORMULADORA_STODOLA_STEAM_TURBINE_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_OK = 0,
    FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_NULL_STATE_ERR = 5
} formuladora_stodola_steam_turbine_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_stodola_steam_turbine_state_t;

static inline void formuladora_stodola_steam_turbine_init(formuladora_stodola_steam_turbine_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 3.4436868063676824;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_stodola_steam_turbine_step(formuladora_stodola_steam_turbine_state_t *state, double in_x1, double in_x2, double in_x3, double in_x4, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_NULL_STATE_ERR; }
        return 3.4436868063676824;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 3.4436868063676824;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_x1) || !isfinite(in_x2) || !isfinite(in_x3) || !isfinite(in_x4)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_x1 < 390042.0675817076) || (in_x1 > 1604797.5371250636) || (in_x2 < 43859.465990505) || (in_x2 > 1265627.980593034) || (in_x3 < 3.4013008931334827) || (in_x3 > 14.103126292392597) || (in_x4 < 0.000765892889315865) || (in_x4 > 0.004528015847537235)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_x1_raw = in_x1;
    const double si_x2_raw = in_x2;
    const double si_x3_raw = in_x3;
    const double si_x4_raw = in_x4;
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_x2_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double t_ssa_0 = ((si_x1_raw) / g_den_1);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_sq_2 = si_x1_raw;
    if (!isfinite(g_sq_2) || g_sq_2 < (-1e-12)) { domain_fault = true; g_sq_2 = 0.0; } else if (g_sq_2 < 0.0) { g_sq_2 = 0.0; }
    double g_sq_3 = si_x3_raw;
    if (!isfinite(g_sq_3) || g_sq_3 < (-1e-12)) { domain_fault = true; g_sq_3 = 0.0; } else if (g_sq_3 < 0.0) { g_sq_3 = 0.0; }
    double g_den_4 = (t_ssa_0 - 0.9501245593975466);
    if (!isfinite(g_den_4) || fabs(g_den_4) <= 1e-15) { domain_fault = true; g_den_4 = 1.0; }
    double g_den_5 = (si_x2_raw * si_x2_raw);
    if (!isfinite(g_den_5) || fabs(g_den_5) <= 1e-15) { domain_fault = true; g_den_5 = 1.0; }
    double g_den_6 = ((((si_x1_raw * si_x1_raw)) / g_den_5) - 0.27954503010590015);
    if (!isfinite(g_den_6) || fabs(g_den_6) <= 1e-15) { domain_fault = true; g_den_6 = 1.0; }
    const double y_si_out = (((si_x4_raw * sqrt(g_sq_2)) * sqrt(g_sq_3)) * (((((0.6810405703093613 * t_ssa_0) - 0.6569166186078248)) / g_den_4) - ((0.3088361791192223) / g_den_6)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 69.86079166515063)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_STODOLA_STEAM_TURBINE_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_stodola_steam_turbine_eval(double in_x1, double in_x2, double in_x3, double in_x4, double safe_default, int *quality_code) {
    formuladora_stodola_steam_turbine_state_t tmp_state;
    formuladora_stodola_steam_turbine_init(&tmp_state, safe_default);
    return formuladora_stodola_steam_turbine_step(&tmp_state, in_x1, in_x2, in_x3, in_x4, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_STODOLA_STEAM_TURBINE_H */
