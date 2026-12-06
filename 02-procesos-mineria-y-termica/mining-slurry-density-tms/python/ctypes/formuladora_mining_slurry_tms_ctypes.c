/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_mining_slurry_tms_ctypes.c | SHA-256: f345828231bca4052594ed63 */
#if defined(__has_include) && __has_include("../../c99/formuladora_mining_slurry_tms.h")
#include "../../c99/formuladora_mining_slurry_tms.h"
#else
#include "formuladora_mining_slurry_tms.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_mining_slurry_tms_eval_c(double in_Q_pulp, double in_dP_exc, double in_dP_fric, int *quality_code) {
    return formuladora_mining_slurry_tms_eval(in_Q_pulp, in_dP_exc, in_dP_fric, 398.32574999999997, quality_code);
}

FORMULADORA_API void formuladora_mining_slurry_tms_eval_batch(int n_rows, const double *in_Q_pulp, const double *in_dP_exc, const double *in_dP_fric, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_Q_pulp == NULL || in_dP_exc == NULL || in_dP_fric == NULL) { return; }
    formuladora_mining_slurry_tms_state_t st;
    formuladora_mining_slurry_tms_init(&st, 398.32574999999997);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_mining_slurry_tms_step(&st, in_Q_pulp[i], in_dP_exc[i], in_dP_fric[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
