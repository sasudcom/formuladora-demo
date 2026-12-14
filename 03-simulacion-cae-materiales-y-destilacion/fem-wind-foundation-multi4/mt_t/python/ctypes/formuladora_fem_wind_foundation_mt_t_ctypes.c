/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_fem_wind_foundation_mt_t_ctypes.c | SHA-256: 8f0b4d627c45a0d9328e3757 */
#if defined(__has_include) && __has_include("../../c99/formuladora_fem_wind_foundation_mt_t.h")
#include "../../c99/formuladora_fem_wind_foundation_mt_t.h"
#else
#include "formuladora_fem_wind_foundation_mt_t.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_fem_wind_foundation_mt_t_eval_c(double in_Dbot, double in_H1, double in_H2, double in_H3, double in_N, double in_ecc, int *quality_code) {
    return formuladora_fem_wind_foundation_mt_t_eval(in_Dbot, in_H1, in_H2, in_H3, in_N, in_ecc, -0.55316793955, quality_code);
}

FORMULADORA_API void formuladora_fem_wind_foundation_mt_t_eval_batch(int n_rows, const double *in_Dbot, const double *in_H1, const double *in_H2, const double *in_H3, const double *in_N, const double *in_ecc, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_Dbot == NULL || in_H1 == NULL || in_H2 == NULL || in_H3 == NULL || in_N == NULL || in_ecc == NULL) { return; }
    formuladora_fem_wind_foundation_mt_t_state_t st;
    formuladora_fem_wind_foundation_mt_t_init(&st, -0.55316793955);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_fem_wind_foundation_mt_t_step(&st, in_Dbot[i], in_H1[i], in_H2[i], in_H3[i], in_N[i], in_ecc[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
