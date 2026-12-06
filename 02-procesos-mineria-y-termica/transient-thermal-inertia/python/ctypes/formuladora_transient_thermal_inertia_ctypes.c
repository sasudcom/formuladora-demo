/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_transient_thermal_inertia_ctypes.c | SHA-256: d2a69325204168a5c656be0a */
#if defined(__has_include) && __has_include("../../c99/formuladora_transient_thermal_inertia.h")
#include "../../c99/formuladora_transient_thermal_inertia.h"
#else
#include "formuladora_transient_thermal_inertia.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API void formuladora_transient_thermal_inertia_eval_batch(int n_rows, const double *in_x1, const double *in_x2, const double *in_x3, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_x1 == NULL || in_x2 == NULL || in_x3 == NULL) { return; }
    formuladora_transient_thermal_inertia_state_t st;
    formuladora_transient_thermal_inertia_init(&st, 331.5784526365835);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_transient_thermal_inertia_step(&st, in_x1[i], in_x2[i], in_x3[i], 5.0, (i == 0), &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
