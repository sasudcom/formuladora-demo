/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota) */
/* Puente C99 para Python ctypes / FFI: formuladora_fleet_r2_br_pvgen_solar_ctypes.c | SHA-256: adeacec2bed076e106e05090 */
#if defined(__has_include) && __has_include("../../c99/formuladora_fleet_r2_br_pvgen_solar.h")
#include "../../c99/formuladora_fleet_r2_br_pvgen_solar.h"
#else
#include "formuladora_fleet_r2_br_pvgen_solar.h"
#endif

#ifdef _WIN32
#define FORMULADORA_FLEET_API __declspec(dllexport)
#else
#define FORMULADORA_FLEET_API __attribute__((visibility("default")))
#endif

FORMULADORA_FLEET_API double formuladora_fleet_r2_br_pvgen_solar_eval_c(double in_G_poa, double in_A_array, double in_P_nom, int *quality_code) {
    formuladora_fleet_r2_br_pvgen_solar_state_t st;
    formuladora_fleet_r2_br_pvgen_solar_init(&st, 1379505.060416559);
    formuladora_fleet_r2_br_pvgen_solar_asset_params_t ap = formuladora_fleet_r2_br_pvgen_solar_default_params();
    return formuladora_fleet_r2_br_pvgen_solar_step(&st, &ap, in_G_poa, in_A_array, in_P_nom, false, 0.0, quality_code);
}

FORMULADORA_FLEET_API void formuladora_fleet_r2_br_pvgen_solar_eval_batch(int n_rows, const double *in_G_poa, const double *in_A_array, const double *in_P_nom, const double *y_meas_plant_opt, double *y_out, int *q_out, double *shadow_ratio_out) {
    if (n_rows <= 0 || y_out == NULL || in_G_poa == NULL || in_A_array == NULL || in_P_nom == NULL) { return; }
    formuladora_fleet_r2_br_pvgen_solar_state_t st;
    formuladora_fleet_r2_br_pvgen_solar_init(&st, 1379505.060416559);
    formuladora_fleet_r2_br_pvgen_solar_asset_params_t ap = formuladora_fleet_r2_br_pvgen_solar_default_params();
    for (int i = 0; i < n_rows; ++i) {
        const bool has_ym = (y_meas_plant_opt != NULL && isfinite(y_meas_plant_opt[i]));
        const double ym_v = has_ym ? y_meas_plant_opt[i] : 0.0;
        int q = 0;
        y_out[i] = formuladora_fleet_r2_br_pvgen_solar_step(&st, &ap, in_G_poa[i], in_A_array[i], in_P_nom[i], has_ym, ym_v, &q);
        if (q_out != NULL) { q_out[i] = q; }
        if (shadow_ratio_out != NULL) {
            shadow_ratio_out[i] = (has_ym && st.shadow_n_obs > 0UL && FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_SIGMA_FLEET_SI > 0.0) ? (sqrt(st.shadow_ewma_resid_sq_si) / FORMULADORA_FLEET_R2_BR_PVGEN_SOLAR_SHADOW_SIGMA_FLEET_SI) : 0.0;
        }
    }
}
