/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_fem_wind_foundation_mr_c_ctypes.c | SHA-256: 6cce0cd49d212710b4f95785 */
#if defined(__has_include) && __has_include("../../c99/formuladora_fem_wind_foundation_mr_c.h")
#include "../../c99/formuladora_fem_wind_foundation_mr_c.h"
#else
#include "formuladora_fem_wind_foundation_mr_c.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_fem_wind_foundation_mr_c_eval_c(double in_Dbot, double in_Econc, double in_Esoil, double in_H1, double in_N, double in_ecc, int *quality_code) {
    return formuladora_fem_wind_foundation_mr_c_eval(in_Dbot, in_Econc, in_Esoil, in_H1, in_N, in_ecc, 1.5649400434, quality_code);
}

FORMULADORA_API void formuladora_fem_wind_foundation_mr_c_eval_batch(int n_rows, const double *in_Dbot, const double *in_Econc, const double *in_Esoil, const double *in_H1, const double *in_N, const double *in_ecc, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_Dbot == NULL || in_Econc == NULL || in_Esoil == NULL || in_H1 == NULL || in_N == NULL || in_ecc == NULL) { return; }
    formuladora_fem_wind_foundation_mr_c_state_t st;
    formuladora_fem_wind_foundation_mr_c_init(&st, 1.5649400434);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_fem_wind_foundation_mr_c_step(&st, in_Dbot[i], in_Econc[i], in_Esoil[i], in_H1[i], in_N[i], in_ecc[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
