/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera Multi-Salida ISO C99 Autocontenida: formuladora_fem_wind_foundation_multi.h */
/* Salidas acopladas: Mr_c, Mr_t, Mt_c, Mt_t | SHA-256: 616ee207d7f40726d67da949 */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MULTI_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MULTI_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mr_c.h      */
/* Caso: fem_wind_foundation_mr_c | SHA-256 Expediente: a6d27baa1d1579e139e0e903... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OK = 0,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NULL_STATE_ERR = 5
} formuladora_fem_wind_foundation_mr_c_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_fem_wind_foundation_mr_c_state_t;

static inline void formuladora_fem_wind_foundation_mr_c_init(formuladora_fem_wind_foundation_mr_c_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 1.5649400434;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_fem_wind_foundation_mr_c_step(formuladora_fem_wind_foundation_mr_c_state_t *state, double in_Dbot, double in_Esoil, double in_H1, double in_N, double in_ecc, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NULL_STATE_ERR; }
        return 1.5649400434;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1.5649400434;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_Esoil) || !isfinite(in_H1) || !isfinite(in_N) || !isfinite(in_ecc)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_Esoil < 24.0644806) || (in_Esoil > 119.4874594) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26));

    const double si_Dbot_raw = in_Dbot;
    const double si_Esoil_raw = (in_Esoil * 1000000.0);
    const double si_H1_raw = in_H1;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_Dbot_raw) / 20.0);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_ecc_raw) / 15.49095);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    const double g_sq_1 = (si_Dbot_raw * si_Dbot_raw);
    const double g_pw_2 = (t_ssa_0 + (0.1685456674398669 * t_ssa_1));
    const double g_sq_3 = (g_pw_2 * g_pw_2);
    const double t_ssa_2 = ((((g_sq_1 * g_sq_1) * (g_sq_3 * g_sq_3))) / 160000.0);
    if (!isfinite(t_ssa_2)) { domain_fault = true; }
    const double t_ssa_3 = (t_ssa_1 * ((((si_N_raw) / 2000000.0) + (((0.10018521561894422 * (si_N_raw * si_N_raw))) / 4000000000000.0)) - (((0.18765971815816077 * si_Esoil_raw)) / 70386850.0)));
    if (!isfinite(t_ssa_3)) { domain_fault = true; }
    const double t_ssa_4 = (t_ssa_3 + (0.04206567266386643 * t_ssa_2));
    if (!isfinite(t_ssa_4)) { domain_fault = true; }
    double g_lg_4 = t_ssa_0;
    if (!isfinite(g_lg_4) || g_lg_4 <= 1e-18) { domain_fault = true; g_lg_4 = 1.0; }
    double g_lg_5 = ((si_H1_raw) / 1.2);
    if (!isfinite(g_lg_5) || g_lg_5 <= 1e-18) { domain_fault = true; g_lg_5 = 1.0; }
    const double y_si_out = (((1427564.0971400049 * t_ssa_3) + (60051.44401697947 * t_ssa_2)) - ((142071.95046135387 * t_ssa_4) * ((t_ssa_4 * log(g_lg_4)) + log(g_lg_5))));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < -1032343.2268) || (out_plant > 7048034.742799999)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_C_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_fem_wind_foundation_mr_c_eval(double in_Dbot, double in_Esoil, double in_H1, double in_N, double in_ecc, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mr_c_state_t tmp_state;
    formuladora_fem_wind_foundation_mr_c_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mr_c_step(&tmp_state, in_Dbot, in_Esoil, in_H1, in_N, in_ecc, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_C_H */

/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mr_t.h      */
/* Caso: fem_wind_foundation_mr_t | SHA-256 Expediente: 04cadd92bee01b8d1c23a845... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OK = 0,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NULL_STATE_ERR = 5
} formuladora_fem_wind_foundation_mr_t_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_fem_wind_foundation_mr_t_state_t;

static inline void formuladora_fem_wind_foundation_mr_t_init(formuladora_fem_wind_foundation_mr_t_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : -1.34972951105;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_fem_wind_foundation_mr_t_step(formuladora_fem_wind_foundation_mr_t_state_t *state, double in_Dbot, double in_Esoil, double in_H1, double in_H2, double in_N, double in_ecc, double in_gammaG, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NULL_STATE_ERR; }
        return -1.34972951105;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = -1.34972951105;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_Esoil) || !isfinite(in_H1) || !isfinite(in_H2) || !isfinite(in_N) || !isfinite(in_ecc) || !isfinite(in_gammaG)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_Esoil < 24.0644806) || (in_Esoil > 119.4874594) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_H2 < 0.99) || (in_H2 > 2.01) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26) || (in_gammaG < 0.898) || (in_gammaG > 1.102));

    const double si_Dbot_raw = in_Dbot;
    const double si_Esoil_raw = (in_Esoil * 1000000.0);
    const double si_H1_raw = in_H1;
    const double si_H2_raw = in_H2;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    const double si_gammaG_raw = in_gammaG;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_H2_raw) / 1.5);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_ecc_raw) / 15.49095);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    const double t_ssa_2 = ((si_Dbot_raw) / 20.0);
    if (!isfinite(t_ssa_2)) { domain_fault = true; }
    double g_lg_1 = t_ssa_2;
    if (!isfinite(g_lg_1) || g_lg_1 <= 1e-18) { domain_fault = true; g_lg_1 = 1.0; }
    const double g_pw_2 = log(g_lg_1);
    double g_den_3 = ((si_gammaG_raw * si_gammaG_raw * si_gammaG_raw) * 3717.3560202250324);
    if (!isfinite(g_den_3) || fabs(g_den_3) <= 1e-15) { domain_fault = true; g_den_3 = 1.0; }
    double g_lg_4 = ((si_N_raw) / 2000000.0);
    if (!isfinite(g_lg_4) || g_lg_4 <= 1e-18) { domain_fault = true; g_lg_4 = 1.0; }
    const double y_si_out = ((((((1845553.3944310723 * (si_ecc_raw * si_ecc_raw * si_ecc_raw)) * (g_pw_2 * g_pw_2))) / g_den_3) - ((1205779.3527644344 * t_ssa_2) * (((t_ssa_1 + (0.11633696136062667 * t_ssa_0)) + (t_ssa_1 * log(g_lg_4))) - 0.20030613533775823))) - (((105208.24092424658 * t_ssa_1) * si_H1_raw) * (t_ssa_0 + ((si_Esoil_raw) / 70386850.0))));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < -5366151.2957999995) || (out_plant > 1251650.7555)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_FEM_WIND_FOUNDATION_MR_T_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_fem_wind_foundation_mr_t_eval(double in_Dbot, double in_Esoil, double in_H1, double in_H2, double in_N, double in_ecc, double in_gammaG, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mr_t_state_t tmp_state;
    formuladora_fem_wind_foundation_mr_t_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mr_t_step(&tmp_state, in_Dbot, in_Esoil, in_H1, in_H2, in_N, in_ecc, in_gammaG, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MR_T_H */

/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mt_c.h      */
/* Caso: fem_wind_foundation_mt_c | SHA-256 Expediente: 7700d64c39b9f7bf18072a3c... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OK = 0,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NULL_STATE_ERR = 5
} formuladora_fem_wind_foundation_mt_c_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_fem_wind_foundation_mt_c_state_t;

static inline void formuladora_fem_wind_foundation_mt_c_init(formuladora_fem_wind_foundation_mt_c_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : 1.1016659173;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_fem_wind_foundation_mt_c_step(formuladora_fem_wind_foundation_mt_c_state_t *state, double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NULL_STATE_ERR; }
        return 1.1016659173;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = 1.1016659173;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_H1) || !isfinite(in_H2) || !isfinite(in_N) || !isfinite(in_ecc)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_H2 < 0.99) || (in_H2 > 2.01) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26));

    const double si_Dbot_raw = in_Dbot;
    const double si_H1_raw = in_H1;
    const double si_H2_raw = in_H2;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_H2_raw) / 1.5);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_ecc_raw) / 15.49095);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    double g_sq_1 = ((0.3376048087461514 * t_ssa_0) + ((0.020893022344105373 * t_ssa_1) * si_Dbot_raw));
    if (!isfinite(g_sq_1) || g_sq_1 < (-1e-12)) { domain_fault = true; g_sq_1 = 0.0; } else if (g_sq_1 < 0.0) { g_sq_1 = 0.0; }
    double g_sq_2 = t_ssa_1;
    if (!isfinite(g_sq_2) || g_sq_2 < (-1e-12)) { domain_fault = true; g_sq_2 = 0.0; } else if (g_sq_2 < 0.0) { g_sq_2 = 0.0; }
    double g_rpb_3 = ((si_H1_raw) / 1.2);
    if (!isfinite(g_rpb_3) || g_rpb_3 <= 1.0e-18) { domain_fault = true; g_rpb_3 = 1.0; }
    if (fabs((1.6291972277343758) * log(g_rpb_3)) > 80.0) { domain_fault = true; g_rpb_3 = 1.0; }
    const double y_si_out = (((((1094981.3655736682 * si_N_raw) * sqrt(g_sq_1)) * (sqrt(g_sq_2) + ((0.10150440318636818 * t_ssa_0) * pow(g_rpb_3, 1.6291972277343758))))) / 2000000.0);
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < -1020301.5429) || (out_plant > 4312757.6055)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_C_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_fem_wind_foundation_mt_c_eval(double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mt_c_state_t tmp_state;
    formuladora_fem_wind_foundation_mt_c_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mt_c_step(&tmp_state, in_Dbot, in_H1, in_H2, in_N, in_ecc, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_C_H */

/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Cabecera ISO C99 Autocontenida: formuladora_fem_wind_foundation_mt_t.h      */
/* Caso: fem_wind_foundation_mt_t | SHA-256 Expediente: 3212c90a9632a0986585b2c6... */
/* ============================================================================ */
#ifndef SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_H
#define SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_OK = 0,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_NAN_OR_INF_HOLD = 1,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_OUT_OF_RANGE_HOLD = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_OUT_OF_RANGE_EXTRAPOLATED = 2,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_DOMAIN_GUARD_HOLD = 3,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_DT_MISMATCH_HOLD = 4,
    FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_NULL_STATE_ERR = 5
} formuladora_fem_wind_foundation_mt_t_quality_t;

typedef struct {
    bool initialized;
    double last_valid_out;
} formuladora_fem_wind_foundation_mt_t_state_t;

static inline void formuladora_fem_wind_foundation_mt_t_init(formuladora_fem_wind_foundation_mt_t_state_t *state, double safe_default) {
    if (state == NULL) {
        return;
    }
    const double clean_default = isfinite(safe_default) ? safe_default : -0.55316793955;
    state->initialized = false;
    state->last_valid_out = clean_default;
}

static inline double formuladora_fem_wind_foundation_mt_t_step(formuladora_fem_wind_foundation_mt_t_state_t *state, double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, double dt_scan_s, bool reset, int *quality_code) {
    if (state == NULL) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_NULL_STATE_ERR; }
        return -0.55316793955;
    }
    if (!isfinite(state->last_valid_out)) {
        state->last_valid_out = -0.55316793955;
    }
    (void)dt_scan_s;
    (void)reset;
    if (!isfinite(in_Dbot) || !isfinite(in_H1) || !isfinite(in_H2) || !isfinite(in_N) || !isfinite(in_ecc)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_NAN_OR_INF_HOLD; }
        return state->last_valid_out;
    }
    const bool input_out_of_range = ((in_Dbot < 16.94) || (in_Dbot > 23.06) || (in_H1 < 0.792) || (in_H1 > 1.608) || (in_H2 < 0.99) || (in_H2 > 2.01) || (in_N < 1976.0916532) || (in_N > 4414.7430268) || (in_ecc < 0.0) || (in_ecc > 26.26));

    const double si_Dbot_raw = in_Dbot;
    const double si_H1_raw = in_H1;
    const double si_H2_raw = in_H2;
    const double si_N_raw = (in_N * 1000.0);
    const double si_ecc_raw = in_ecc;
    state->initialized = true;

    bool domain_fault = false;
    const double t_ssa_0 = ((si_ecc_raw) / 15.49095);
    if (!isfinite(t_ssa_0)) { domain_fault = true; }
    const double t_ssa_1 = ((si_H2_raw) / 1.5);
    if (!isfinite(t_ssa_1)) { domain_fault = true; }
    double g_lg_1 = ((((t_ssa_1 * si_H1_raw) * (si_Dbot_raw * si_Dbot_raw))) / 480.0);
    if (!isfinite(g_lg_1) || g_lg_1 <= 1e-18) { domain_fault = true; g_lg_1 = 1.0; }
    double g_sq_2 = t_ssa_0;
    if (!isfinite(g_sq_2) || g_sq_2 < (-1e-12)) { domain_fault = true; g_sq_2 = 0.0; } else if (g_sq_2 < 0.0) { g_sq_2 = 0.0; }
    const double y_si_out = ((84231.08000109367 + ((529839.9219135108 * ((0.1843431268073787 * t_ssa_1) - (0.13871438511390802 * t_ssa_0))) * log(g_lg_1))) - ((((529839.9219135108 * si_N_raw) * ((1.8314773430066393 * t_ssa_0) - (0.7882579493280212 * sqrt(g_sq_2))))) / 2000000.0));
    if (!isfinite(y_si_out)) { domain_fault = true; }
    if (domain_fault) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    const double out_plant = (y_si_out / 1000000.0);
    if (!isfinite(out_plant) || (out_plant < -3273664.6582) || (out_plant > 1201704.1831)) {
        if (quality_code != NULL) { *quality_code = (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_DOMAIN_GUARD_HOLD; }
        return state->last_valid_out;
    }
    state->last_valid_out = out_plant;
    if (quality_code != NULL) { *quality_code = (input_out_of_range ? (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_OUT_OF_RANGE_EXTRAPOLATED : (int)FORMULADORA_FEM_WIND_FOUNDATION_MT_T_QUALITY_OK); }
    return out_plant;
}

static inline double formuladora_fem_wind_foundation_mt_t_eval(double in_Dbot, double in_H1, double in_H2, double in_N, double in_ecc, double safe_default, int *quality_code) {
    formuladora_fem_wind_foundation_mt_t_state_t tmp_state;
    formuladora_fem_wind_foundation_mt_t_init(&tmp_state, safe_default);
    return formuladora_fem_wind_foundation_mt_t_step(&tmp_state, in_Dbot, in_H1, in_H2, in_N, in_ecc, 1.0, false, quality_code);
}

#ifdef __cplusplus
}
#endif

#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MT_T_H */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    double out_mr_c; /* [MN*m/m] Momento flector radial máximo por unidad de ancho (cara comprimida) */
    int quality_mr_c;
    double out_mr_t; /* [MN*m/m] Momento flector radial máximo por unidad de ancho (cara traccionada) */
    int quality_mr_t;
    double out_mt_c; /* [MN*m/m] Momento flector tangencial máximo por unidad de ancho (cara comprimida) */
    int quality_mt_c;
    double out_mt_t; /* [MN*m/m] Momento flector tangencial máximo por unidad de ancho (cara traccionada) */
    int quality_mt_t;
    int overall_quality;
} formuladora_fem_wind_foundation_multi_output_t;

typedef struct {
    formuladora_fem_wind_foundation_mr_c_state_t st_mr_c;
    formuladora_fem_wind_foundation_mr_t_state_t st_mr_t;
    formuladora_fem_wind_foundation_mt_c_state_t st_mt_c;
    formuladora_fem_wind_foundation_mt_t_state_t st_mt_t;
} formuladora_fem_wind_foundation_multi_state_t;

static inline void formuladora_fem_wind_foundation_multi_init(formuladora_fem_wind_foundation_multi_state_t *state) {
    if (state == NULL) { return; }
    formuladora_fem_wind_foundation_mr_c_init(&state->st_mr_c, 1.5649400434);
    formuladora_fem_wind_foundation_mr_t_init(&state->st_mr_t, -1.34972951105);
    formuladora_fem_wind_foundation_mt_c_init(&state->st_mt_c, 1.1016659173);
    formuladora_fem_wind_foundation_mt_t_init(&state->st_mt_t, -0.55316793955);
}

static inline formuladora_fem_wind_foundation_multi_output_t formuladora_fem_wind_foundation_multi_step(formuladora_fem_wind_foundation_multi_state_t *state, double in_Dbot, double in_Esoil, double in_H1, double in_N, double in_ecc, double in_H2, double in_gammaG, double dt_scan_s, bool reset) {
    formuladora_fem_wind_foundation_multi_output_t res;
    res.overall_quality = 0;
    if (state == NULL) {
        res.out_mr_c = 1.5649400434; res.quality_mr_c = 5;
        res.out_mr_t = -1.34972951105; res.quality_mr_t = 5;
        res.out_mt_c = 1.1016659173; res.quality_mt_c = 5;
        res.out_mt_t = -0.55316793955; res.quality_mt_t = 5;
        res.overall_quality = 5; return res;
    }
    res.out_mr_c = formuladora_fem_wind_foundation_mr_c_step(&state->st_mr_c, in_Dbot, in_Esoil, in_H1, in_N, in_ecc, dt_scan_s, reset, &res.quality_mr_c);
    if (res.quality_mr_c > res.overall_quality) { res.overall_quality = res.quality_mr_c; }
    res.out_mr_t = formuladora_fem_wind_foundation_mr_t_step(&state->st_mr_t, in_Dbot, in_Esoil, in_H1, in_H2, in_N, in_ecc, in_gammaG, dt_scan_s, reset, &res.quality_mr_t);
    if (res.quality_mr_t > res.overall_quality) { res.overall_quality = res.quality_mr_t; }
    res.out_mt_c = formuladora_fem_wind_foundation_mt_c_step(&state->st_mt_c, in_Dbot, in_H1, in_H2, in_N, in_ecc, dt_scan_s, reset, &res.quality_mt_c);
    if (res.quality_mt_c > res.overall_quality) { res.overall_quality = res.quality_mt_c; }
    res.out_mt_t = formuladora_fem_wind_foundation_mt_t_step(&state->st_mt_t, in_Dbot, in_H1, in_H2, in_N, in_ecc, dt_scan_s, reset, &res.quality_mt_t);
    if (res.quality_mt_t > res.overall_quality) { res.overall_quality = res.quality_mt_t; }
    return res;
}

static inline formuladora_fem_wind_foundation_multi_output_t formuladora_fem_wind_foundation_multi_eval(double in_Dbot, double in_Esoil, double in_H1, double in_N, double in_ecc, double in_H2, double in_gammaG) {
    formuladora_fem_wind_foundation_multi_state_t tmp_st;
    formuladora_fem_wind_foundation_multi_init(&tmp_st);
    return formuladora_fem_wind_foundation_multi_step(&tmp_st, in_Dbot, in_Esoil, in_H1, in_N, in_ecc, in_H2, in_gammaG, 1.0, false);
}

#ifdef __cplusplus
}
#endif
#endif /* SASUD_FORMULADORA_FEM_WIND_FOUNDATION_MULTI_H */
