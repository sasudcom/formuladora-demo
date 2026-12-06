/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_electric_motor_thermal.h        */
/* Caso: electric_motor_thermal | SHA-256 Expediente: 640dfd35b024595149033adc... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_ELECTRIC_MOTOR_THERMAL_H
#define SASUD_FORMULADORA_ELECTRIC_MOTOR_THERMAL_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_OK = 0,
    FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_NULL_STATE_ERR = 5
} formuladora_electric_motor_thermal_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_electric_motor_thermal_state_t;

static inline void formuladora_electric_motor_thermal_init(formuladora_electric_motor_thermal_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 328.2405129218611;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_electric_motor_thermal_step(formuladora_electric_motor_thermal_state_t *state, double in_G_base, double in_G_forced, double in_I, double in_P_other, double in_R_amb, double in_T_amb, double in_alpha_R, double in_v_air, double in_v_rated, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_NULL_STATE_ERR; }
        return 328.2405129218611;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 328.2405129218611;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_G_base) || !isfinite(in_G_forced) || !isfinite(in_I) || !isfinite(in_P_other) || !isfinite(in_R_amb) || !isfinite(in_T_amb) || !isfinite(in_alpha_R) || !isfinite(in_v_air) || !isfinite(in_v_rated)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    if ((in_G_base < 13.30881152067624) || (in_G_base > 30.044996917038) || (in_G_forced < 8.848452194757376) || (in_G_forced > 24.05955601171358) || (in_I < 19.06315148535733) || (in_I > 107.29233547232698) || (in_P_other < 32.39180208382084) || (in_P_other > 284.99951169414066) || (in_R_amb < 0.10057918982051407) || (in_R_amb > 0.3434387822325281) || (in_T_amb < 277.15114445122185) || (in_T_amb > 316.62744287924494) || (in_alpha_R < 0.003760930764531976) || (in_alpha_R > 0.004089731469531424) || (in_v_air < 0.376147988821371) || (in_v_air > 6.1230628031716545) || (in_v_rated < 1.9859392952271244) || (in_v_rated > 5.099629853816524)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_OUT_OF_RANGE_HOLD; }
        return state->last_valid_out;
    }

    const double si_G_base_raw = in_G_base;
    const double si_G_forced_raw = in_G_forced;
    const double si_I_raw = in_I;
    const double si_P_other_raw = in_P_other;
    const double si_R_amb_raw = in_R_amb;
    const double si_T_amb_raw = in_T_amb;
    const double si_alpha_R_raw = in_alpha_R;
    const double si_v_air_raw = in_v_air;
    const double si_v_rated_raw = in_v_rated;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = (si_R_amb_raw * (si_I_raw * si_I_raw));
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    double g_den_1 = si_v_rated_raw;
    if (!isfinite(g_den_1) || fabs(g_den_1) <= 1e-15) { domain_fault = true; g_den_1 = 1.0; }
    double g_rpb_2 = ((si_v_air_raw) / g_den_1);
    if (!isfinite(g_rpb_2) || g_rpb_2 <= 1.0e-18) { domain_fault = true; g_rpb_2 = 1.0; }
    if (fabs((0.7143305079728175) * log(g_rpb_2)) > 80.0) { domain_fault = true; g_rpb_2 = 1.0; }
    double g_den_3 = ((1.1032986092367452 * si_G_base_raw) + ((1.11206932807287 * si_G_forced_raw) * pow(g_rpb_2, 0.7143305079728175)));
    if (!isfinite(g_den_3) || fabs(g_den_3) <= 1e-15) { domain_fault = true; g_den_3 = 1.0; }
    const double t_ssa_1 = ((1.0) / g_den_3);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    const double y_si_out = (si_T_amb_raw + ((t_ssa_1 * (1.0 + (((2.238842774533931 * t_ssa_0) * t_ssa_1) * si_alpha_R_raw))) * (t_ssa_0 + (0.9890919449577233 * si_P_other_raw))));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = y_si_out;
    if (!isfinite(out_plant) || (out_plant < 0.0) || (out_plant > 1161.50160759541)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (int)FORMULADORA_ELECTRIC_MOTOR_THERMAL_QUALITY_OK; }
    return out_plant;
}

static inline double formuladora_electric_motor_thermal_eval(double in_G_base, double in_G_forced, double in_I, double in_P_other, double in_R_amb, double in_T_amb, double in_alpha_R, double in_v_air, double in_v_rated, double safe_default, int *quality_code) {
    formuladora_electric_motor_thermal_state_t tmp_state;
    formuladora_electric_motor_thermal_init(&tmp_state, safe_default);
    return formuladora_electric_motor_thermal_step(&tmp_state, in_G_base, in_G_forced, in_I, in_P_other, in_R_amb, in_T_amb, in_alpha_R, in_v_air, in_v_rated, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_ELECTRIC_MOTOR_THERMAL_H */
