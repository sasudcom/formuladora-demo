/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_stodola_steam_turbine_ctypes.c | SHA-256: 58fdc964f6a0dac7c5ade5a2 */
#if defined(__has_include) && __has_include("../../c99/formuladora_stodola_steam_turbine.h")
#include "../../c99/formuladora_stodola_steam_turbine.h"
#else
#include "formuladora_stodola_steam_turbine.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_stodola_steam_turbine_eval_c(double in_x1, double in_x2, double in_x3, double in_x4, int *quality_code) {
    return formuladora_stodola_steam_turbine_eval(in_x1, in_x2, in_x3, in_x4, 3.4436868063676824, quality_code);
}

FORMULADORA_API void formuladora_stodola_steam_turbine_eval_batch(int n_rows, const double *in_x1, const double *in_x2, const double *in_x3, const double *in_x4, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_x1 == NULL || in_x2 == NULL || in_x3 == NULL || in_x4 == NULL) { return; }
    formuladora_stodola_steam_turbine_state_t st;
    formuladora_stodola_steam_turbine_init(&st, 3.4436868063676824);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_stodola_steam_turbine_step(&st, in_x1[i], in_x2[i], in_x3[i], in_x4[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
