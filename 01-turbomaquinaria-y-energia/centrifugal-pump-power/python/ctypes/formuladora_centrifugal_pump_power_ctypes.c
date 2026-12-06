/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_centrifugal_pump_power_ctypes.c | SHA-256: a38be65f55904b8c62b2f0f9 */
#if defined(__has_include) && __has_include("../../c99/formuladora_centrifugal_pump_power.h")
#include "../../c99/formuladora_centrifugal_pump_power.h"
#else
#include "formuladora_centrifugal_pump_power.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_centrifugal_pump_power_eval_c(double in_D, double in_Q, double in_delta_p, double in_mu, double in_n, double in_rho, int *quality_code) {
    return formuladora_centrifugal_pump_power_eval(in_D, in_Q, in_delta_p, in_mu, in_n, in_rho, 16724.667415888507, quality_code);
}

FORMULADORA_API void formuladora_centrifugal_pump_power_eval_batch(int n_rows, const double *in_D, const double *in_Q, const double *in_delta_p, const double *in_mu, const double *in_n, const double *in_rho, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_D == NULL || in_Q == NULL || in_delta_p == NULL || in_mu == NULL || in_n == NULL || in_rho == NULL) { return; }
    formuladora_centrifugal_pump_power_state_t st;
    formuladora_centrifugal_pump_power_init(&st, 16724.667415888507);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_centrifugal_pump_power_step(&st, in_D[i], in_Q[i], in_delta_p[i], in_mu[i], in_n[i], in_rho[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
