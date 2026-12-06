/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_nasa_airfoil_ml_distilled.h     */
/* Caso: nasa_airfoil_ml_distilled | SHA-256 Expediente: ad193d5037a0699cb7a12c12... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_H
#define SASUD_FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_OK = 0,
    FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_NULL_STATE_ERR = 5
} formuladora_nasa_airfoil_ml_distilled_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_nasa_airfoil_ml_distilled_state_t;

static inline void formuladora_nasa_airfoil_ml_distilled_init(formuladora_nasa_airfoil_ml_distilled_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 126.37366397344483;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_nasa_airfoil_ml_distilled_step(formuladora_nasa_airfoil_ml_distilled_state_t *state, double in_U_inf, double in_alpha, double in_c, double in_delta_star, double in_f, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_NULL_STATE_ERR; }
        return 126.37366397344483;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 126.37366397344483;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_U_inf) || !isfinite(in_alpha) || !isfinite(in_c) || !isfinite(in_delta_star) || !isfinite(in_f)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_U_inf < 31.304) || (in_U_inf > 71.696) || (in_alpha < -0.222) || (in_alpha > 22.422) || (in_c < 0.023368) || (in_c > 0.230632) || (in_delta_star < 0.000200341) || (in_delta_star > 0.05899140618) || (in_f < 2.0) || (in_f > 20198.0));

    const double si_U_inf_raw = in_U_inf;
    const double si_alpha_raw = (in_alpha * 0.017453292519943295);
    const double si_c_raw = in_c;
    const double si_delta_star_raw = in_delta_star;
    const double si_f_raw = in_f;
    state->initialized = true;

    bool domain_fault = false;
    double g_den_1 = si_delta_star_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    const double t_ssa_0 = ((si_c_raw) / g_den_1);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_den_2 = si_U_inf_raw;
    if (!isfinite(g_den_2) || fabs(g_den_2) <= 1e-15) { domain_fault = true; g_den_2 = 1.0; }
    double g_lg_3 = (((si_c_raw * si_f_raw)) / g_den_2);
    if (!isfinite(g_lg_3) || g_lg_3 <= 1e-18) { domain_fault = true; g_lg_3 = 1.0; }
    const double t_ssa_1 = log(g_lg_3);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    double g_sq_4 = t_ssa_0;
    if (!isfinite(g_sq_4) || g_sq_4 < (-1e-12)) { domain_fault = true; g_sq_4 = 0.0; } else if (g_sq_4 < 0.0) { g_sq_4 = 0.0; }
    const double g_pw_5 = (si_alpha_raw - 11.514418101607061);
    const double g_pw_6 = (t_ssa_1 + (2.135736953878609 * si_alpha_raw));
    const double y_si_out = ((((sqrt(g_sq_4) + (g_pw_5 * g_pw_5)) - (t_ssa_1 * t_ssa_1)) - (0.12506807404424666 * t_ssa_0)) - ((6.948060763284881 * si_alpha_raw) * (g_pw_6 * g_pw_6)));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < -104555680.44843525) || (out_plant > 140467894.4962294)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_nasa_airfoil_ml_distilled_eval(double in_U_inf, double in_alpha, double in_c, double in_delta_star, double in_f, double safe_default, int *quality_code) {
    formuladora_nasa_airfoil_ml_distilled_state_t tmp_state;
    formuladora_nasa_airfoil_ml_distilled_init(&tmp_state, safe_default);
    return formuladora_nasa_airfoil_ml_distilled_step(&tmp_state, in_U_inf, in_alpha, in_c, in_delta_star, in_f, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_NASA_AIRFOIL_ML_DISTILLED_H */
