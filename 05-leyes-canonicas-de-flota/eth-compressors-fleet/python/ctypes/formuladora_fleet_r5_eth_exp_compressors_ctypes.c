/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota) */
/* Puente C99 para Python ctypes / FFI: formuladora_fleet_r5_eth_exp_compressors_ctypes.c | SHA-256: d90cb3bd006fdd8909a80b44 */
#if defined(__has_include) && __has_include("../../c99/formuladora_fleet_r5_eth_exp_compressors.h")
#include "../../c99/formuladora_fleet_r5_eth_exp_compressors.h"
#else
#include "formuladora_fleet_r5_eth_exp_compressors.h"
#endif

#ifdef _WIN32
#define FORMULADORA_FLEET_API __declspec(dllexport)
#else
#define FORMULADORA_FLEET_API __attribute__((visibility("default")))
#endif

FORMULADORA_FLEET_API double formuladora_fleet_r5_eth_exp_compressors_eval_c(double in_p_suc, double in_p_dis, double in_T_suc, double kappa_c_cl, int *quality_code) {
    formuladora_fleet_r5_eth_exp_compressors_state_t st;
    formuladora_fleet_r5_eth_exp_compressors_init(&st, 0.774);
    formuladora_fleet_r5_eth_exp_compressors_asset_params_t ap = formuladora_fleet_r5_eth_exp_compressors_default_params();
    ap.c_cl = kappa_c_cl;
    return formuladora_fleet_r5_eth_exp_compressors_step(&st, &ap, in_p_suc, in_p_dis, in_T_suc, false, 0.0, quality_code);
}

FORMULADORA_FLEET_API void formuladora_fleet_r5_eth_exp_compressors_eval_batch(int n_rows, const double *in_p_suc, const double *in_p_dis, const double *in_T_suc, const double *kappa_c_cl, const double *y_meas_plant_opt, double *y_out, int *q_out, double *shadow_ratio_out) {
    if (n_rows <= 0 || y_out == NULL || in_p_suc == NULL || in_p_dis == NULL || in_T_suc == NULL || kappa_c_cl == NULL) { return; }
    formuladora_fleet_r5_eth_exp_compressors_state_t st;
    formuladora_fleet_r5_eth_exp_compressors_init(&st, 0.774);
    formuladora_fleet_r5_eth_exp_compressors_asset_params_t ap = formuladora_fleet_r5_eth_exp_compressors_default_params();
    for (int i = 0; i < n_rows; ++i) {
        ap.c_cl = kappa_c_cl[i];
        const bool has_ym = (y_meas_plant_opt != NULL && isfinite(y_meas_plant_opt[i]));
        const double ym_v = has_ym ? y_meas_plant_opt[i] : 0.0;
        int q = 0;
        y_out[i] = formuladora_fleet_r5_eth_exp_compressors_step(&st, &ap, in_p_suc[i], in_p_dis[i], in_T_suc[i], has_ym, ym_v, &q);
        if (q_out != NULL) { q_out[i] = q; }
        if (shadow_ratio_out != NULL) {
            shadow_ratio_out[i] = (has_ym && st.shadow_n_obs > 0UL && FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_SIGMA_FLEET_SI > 0.0) ? (sqrt(st.shadow_ewma_resid_sq_si) / FORMULADORA_FLEET_R5_ETH_EXP_COMPRESSORS_SHADOW_SIGMA_FLEET_SI) : 0.0;
        }
    }
}
