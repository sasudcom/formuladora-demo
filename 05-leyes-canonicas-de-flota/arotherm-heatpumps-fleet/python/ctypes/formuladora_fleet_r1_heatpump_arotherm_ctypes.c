/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota) */
/* Puente C99 para Python ctypes / FFI: formuladora_fleet_r1_heatpump_arotherm_ctypes.c | SHA-256: 36bd1194638bcea389ef70a3 */
#if defined(__has_include) && __has_include("../../c99/formuladora_fleet_r1_heatpump_arotherm.h")
#include "../../c99/formuladora_fleet_r1_heatpump_arotherm.h"
#else
#include "formuladora_fleet_r1_heatpump_arotherm.h"
#endif

#ifdef _WIN32
#define FORMULADORA_FLEET_API __declspec(dllexport)
#else
#define FORMULADORA_FLEET_API __attribute__((visibility("default")))
#endif

FORMULADORA_FLEET_API double formuladora_fleet_r1_heatpump_arotherm_eval_c(double in_Q_heat, double in_T_flow, double in_T_outside, double in_P_nom, double kappa_c_comp, int *quality_code) {
    formuladora_fleet_r1_heatpump_arotherm_state_t st;
    formuladora_fleet_r1_heatpump_arotherm_init(&st, 596.1500000000001);
    formuladora_fleet_r1_heatpump_arotherm_asset_params_t ap = formuladora_fleet_r1_heatpump_arotherm_default_params();
    ap.c_comp = kappa_c_comp;
    return formuladora_fleet_r1_heatpump_arotherm_step(&st, &ap, in_Q_heat, in_T_flow, in_T_outside, in_P_nom, false, 0.0, quality_code);
}

FORMULADORA_FLEET_API void formuladora_fleet_r1_heatpump_arotherm_eval_batch(int n_rows, const double *in_Q_heat, const double *in_T_flow, const double *in_T_outside, const double *in_P_nom, const double *kappa_c_comp, const double *y_meas_plant_opt, double *y_out, int *q_out, double *shadow_ratio_out) {
    if (n_rows <= 0 || y_out == NULL || in_Q_heat == NULL || in_T_flow == NULL || in_T_outside == NULL || in_P_nom == NULL || kappa_c_comp == NULL) { return; }
    formuladora_fleet_r1_heatpump_arotherm_state_t st;
    formuladora_fleet_r1_heatpump_arotherm_init(&st, 596.1500000000001);
    formuladora_fleet_r1_heatpump_arotherm_asset_params_t ap = formuladora_fleet_r1_heatpump_arotherm_default_params();
    for (int i = 0; i < n_rows; ++i) {
        ap.c_comp = kappa_c_comp[i];
        const bool has_ym = (y_meas_plant_opt != NULL && isfinite(y_meas_plant_opt[i]));
        const double ym_v = has_ym ? y_meas_plant_opt[i] : 0.0;
        int q = 0;
        y_out[i] = formuladora_fleet_r1_heatpump_arotherm_step(&st, &ap, in_Q_heat[i], in_T_flow[i], in_T_outside[i], in_P_nom[i], has_ym, ym_v, &q);
        if (q_out != NULL) { q_out[i] = q; }
        if (shadow_ratio_out != NULL) {
            shadow_ratio_out[i] = (has_ym && st.shadow_n_obs > 0UL && FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_SIGMA_FLEET_SI > 0.0) ? (sqrt(st.shadow_ewma_resid_sq_si) / FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_SIGMA_FLEET_SI) : 0.0;
        }
    }
}
