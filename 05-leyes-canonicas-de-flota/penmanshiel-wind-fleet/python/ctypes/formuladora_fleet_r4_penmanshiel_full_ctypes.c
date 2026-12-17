/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota) */
/* Puente C99 para Python ctypes / FFI: formuladora_fleet_r4_penmanshiel_full_ctypes.c | SHA-256: 9b7de9bf9da3b5c91c96a906 */
#if defined(__has_include) && __has_include("../../c99/formuladora_fleet_r4_penmanshiel_full.h")
#include "../../c99/formuladora_fleet_r4_penmanshiel_full.h"
#else
#include "formuladora_fleet_r4_penmanshiel_full.h"
#endif

#ifdef _WIN32
#define FORMULADORA_FLEET_API __declspec(dllexport)
#else
#define FORMULADORA_FLEET_API __attribute__((visibility("default")))
#endif

FORMULADORA_FLEET_API double formuladora_fleet_r4_penmanshiel_full_eval_c(double in_v_wind, double in_T_amb, double kappa_c_2, int *quality_code) {
    formuladora_fleet_r4_penmanshiel_full_state_t st;
    formuladora_fleet_r4_penmanshiel_full_init(&st, 594.59003);
    formuladora_fleet_r4_penmanshiel_full_asset_params_t ap = formuladora_fleet_r4_penmanshiel_full_default_params();
    ap.c_2 = kappa_c_2;
    return formuladora_fleet_r4_penmanshiel_full_step(&st, &ap, in_v_wind, in_T_amb, false, 0.0, quality_code);
}

FORMULADORA_FLEET_API void formuladora_fleet_r4_penmanshiel_full_eval_batch(int n_rows, const double *in_v_wind, const double *in_T_amb, const double *kappa_c_2, const double *y_meas_plant_opt, double *y_out, int *q_out, double *shadow_ratio_out) {
    if (n_rows <= 0 || y_out == NULL || in_v_wind == NULL || in_T_amb == NULL || kappa_c_2 == NULL) { return; }
    formuladora_fleet_r4_penmanshiel_full_state_t st;
    formuladora_fleet_r4_penmanshiel_full_init(&st, 594.59003);
    formuladora_fleet_r4_penmanshiel_full_asset_params_t ap = formuladora_fleet_r4_penmanshiel_full_default_params();
    for (int i = 0; i < n_rows; ++i) {
        ap.c_2 = kappa_c_2[i];
        const bool has_ym = (y_meas_plant_opt != NULL && isfinite(y_meas_plant_opt[i]));
        const double ym_v = has_ym ? y_meas_plant_opt[i] : 0.0;
        int q = 0;
        y_out[i] = formuladora_fleet_r4_penmanshiel_full_step(&st, &ap, in_v_wind[i], in_T_amb[i], has_ym, ym_v, &q);
        if (q_out != NULL) { q_out[i] = q; }
        if (shadow_ratio_out != NULL) {
            shadow_ratio_out[i] = (has_ym && st.shadow_n_obs > 0UL && FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_SIGMA_FLEET_SI > 0.0) ? (sqrt(st.shadow_ewma_resid_sq_si) / FORMULADORA_FLEET_R4_PENMANSHIEL_FULL_SHADOW_SIGMA_FLEET_SI) : 0.0;
        }
    }
}
