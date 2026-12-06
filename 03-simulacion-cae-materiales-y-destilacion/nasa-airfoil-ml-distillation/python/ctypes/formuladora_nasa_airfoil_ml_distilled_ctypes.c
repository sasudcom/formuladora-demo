/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_nasa_airfoil_ml_distilled_ctypes.c | SHA-256: bf951bd273ca9ddfc8cc9e94 */
#if defined(__has_include) && __has_include("../../c99/formuladora_nasa_airfoil_ml_distilled.h")
#include "../../c99/formuladora_nasa_airfoil_ml_distilled.h"
#else
#include "formuladora_nasa_airfoil_ml_distilled.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_nasa_airfoil_ml_distilled_eval_c(double in_U_inf, double in_alpha, double in_c, double in_delta_star, double in_f, int *quality_code) {
    return formuladora_nasa_airfoil_ml_distilled_eval(in_U_inf, in_alpha, in_c, in_delta_star, in_f, 126.37366397344483, quality_code);
}

FORMULADORA_API void formuladora_nasa_airfoil_ml_distilled_eval_batch(int n_rows, const double *in_U_inf, const double *in_alpha, const double *in_c, const double *in_delta_star, const double *in_f, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_U_inf == NULL || in_alpha == NULL || in_c == NULL || in_delta_star == NULL || in_f == NULL) { return; }
    formuladora_nasa_airfoil_ml_distilled_state_t st;
    formuladora_nasa_airfoil_ml_distilled_init(&st, 126.37366397344483);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_nasa_airfoil_ml_distilled_step(&st, in_U_inf[i], in_alpha[i], in_c[i], in_delta_star[i], in_f[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
