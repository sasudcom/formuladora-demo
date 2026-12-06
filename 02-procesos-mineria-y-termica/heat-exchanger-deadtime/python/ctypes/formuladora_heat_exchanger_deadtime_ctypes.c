/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_heat_exchanger_deadtime_ctypes.c | SHA-256: 81401064f933b426ce34ba6c */
#if defined(__has_include) && __has_include("../../c99/formuladora_heat_exchanger_deadtime.h")
#include "../../c99/formuladora_heat_exchanger_deadtime.h"
#else
#include "formuladora_heat_exchanger_deadtime.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API void formuladora_heat_exchanger_deadtime_eval_batch(int n_rows, const double *in_T_cold_in, const double *in_T_hot_in, const double *in_m_dot_cold, const double *in_m_dot_hot, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_T_cold_in == NULL || in_T_hot_in == NULL || in_m_dot_cold == NULL || in_m_dot_hot == NULL) { return; }
    formuladora_heat_exchanger_deadtime_state_t st;
    formuladora_heat_exchanger_deadtime_init(&st, 1577.43065);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_heat_exchanger_deadtime_step(&st, in_T_cold_in[i], in_T_hot_in[i], in_m_dot_cold[i], in_m_dot_hot[i], 10.0, (i == 0), &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
