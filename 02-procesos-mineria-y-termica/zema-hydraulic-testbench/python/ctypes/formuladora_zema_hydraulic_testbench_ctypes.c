/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_zema_hydraulic_testbench_ctypes.c | SHA-256: 75cc9e58d6bcb861f9babe61 */
#if defined(__has_include) && __has_include("../../c99/formuladora_zema_hydraulic_testbench.h")
#include "../../c99/formuladora_zema_hydraulic_testbench.h"
#else
#include "formuladora_zema_hydraulic_testbench.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_zema_hydraulic_testbench_eval_c(double in_P_pump, double in_T_oil, int *quality_code) {
    return formuladora_zema_hydraulic_testbench_eval(in_P_pump, in_T_oil, 2477.497, quality_code);
}

FORMULADORA_API void formuladora_zema_hydraulic_testbench_eval_batch(int n_rows, const double *in_P_pump, const double *in_T_oil, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_P_pump == NULL || in_T_oil == NULL) { return; }
    formuladora_zema_hydraulic_testbench_state_t st;
    formuladora_zema_hydraulic_testbench_init(&st, 2477.497);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_zema_hydraulic_testbench_step(&st, in_P_pump[i], in_T_oil[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
