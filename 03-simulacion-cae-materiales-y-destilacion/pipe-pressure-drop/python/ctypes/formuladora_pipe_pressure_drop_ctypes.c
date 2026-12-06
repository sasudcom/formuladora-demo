/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_pipe_pressure_drop_ctypes.c | SHA-256: 4280b4785815e24de6310c2f */
#if defined(__has_include) && __has_include("../../c99/formuladora_pipe_pressure_drop.h")
#include "../../c99/formuladora_pipe_pressure_drop.h"
#else
#include "formuladora_pipe_pressure_drop.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_pipe_pressure_drop_eval_c(double in_D, double in_L, double in_Q, double in_epsilon, double in_mu, double in_rho, int *quality_code) {
    return formuladora_pipe_pressure_drop_eval(in_D, in_L, in_Q, in_epsilon, in_mu, in_rho, 36191.179062585805, quality_code);
}

FORMULADORA_API void formuladora_pipe_pressure_drop_eval_batch(int n_rows, const double *in_D, const double *in_L, const double *in_Q, const double *in_epsilon, const double *in_mu, const double *in_rho, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_D == NULL || in_L == NULL || in_Q == NULL || in_epsilon == NULL || in_mu == NULL || in_rho == NULL) { return; }
    formuladora_pipe_pressure_drop_state_t st;
    formuladora_pipe_pressure_drop_init(&st, 36191.179062585805);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_pipe_pressure_drop_step(&st, in_D[i], in_L[i], in_Q[i], in_epsilon[i], in_mu[i], in_rho[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
