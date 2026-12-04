/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_gas_turbine_co_kinetics_ctypes.c | SHA-256: d13be89eaca8f30a87e9a0a0 */
#if defined(__has_include) && __has_include("../../c99/formuladora_gas_turbine_co_kinetics.h")
#include "../../c99/formuladora_gas_turbine_co_kinetics.h"
#else
#include "formuladora_gas_turbine_co_kinetics.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_gas_turbine_co_kinetics_eval_c(double in_AP, double in_AT, double in_TAT, double in_TEY, double in_TIT, int *quality_code) {
    return formuladora_gas_turbine_co_kinetics_eval(in_AP, in_AT, in_TAT, in_TEY, in_TIT, 1.5242, quality_code);
}

FORMULADORA_API void formuladora_gas_turbine_co_kinetics_eval_batch(int n_rows, const double *in_AP, const double *in_AT, const double *in_TAT, const double *in_TEY, const double *in_TIT, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_AP == NULL || in_AT == NULL || in_TAT == NULL || in_TEY == NULL || in_TIT == NULL) { return; }
    formuladora_gas_turbine_co_kinetics_state_t st;
    formuladora_gas_turbine_co_kinetics_init(&st, 1.5242);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_gas_turbine_co_kinetics_step(&st, in_AP[i], in_AT[i], in_TAT[i], in_TEY[i], in_TIT[i], 3600.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
