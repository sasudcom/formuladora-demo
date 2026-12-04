/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_combined_cycle_plant_ctypes.c | SHA-256: 7d2731df812c3ed252751db2 */
#if defined(__has_include) && __has_include("../../c99/formuladora_combined_cycle_plant.h")
#include "../../c99/formuladora_combined_cycle_plant.h"
#else
#include "formuladora_combined_cycle_plant.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_combined_cycle_plant_eval_c(double in_AP, double in_AT, double in_RH, double in_V, int *quality_code) {
    return formuladora_combined_cycle_plant_eval(in_AP, in_AT, in_RH, in_V, 455.6, quality_code);
}

FORMULADORA_API void formuladora_combined_cycle_plant_eval_batch(int n_rows, const double *in_AP, const double *in_AT, const double *in_RH, const double *in_V, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_AP == NULL || in_AT == NULL || in_RH == NULL || in_V == NULL) { return; }
    formuladora_combined_cycle_plant_state_t st;
    formuladora_combined_cycle_plant_init(&st, 455.6);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_combined_cycle_plant_step(&st, in_AP[i], in_AT[i], in_RH[i], in_V[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
