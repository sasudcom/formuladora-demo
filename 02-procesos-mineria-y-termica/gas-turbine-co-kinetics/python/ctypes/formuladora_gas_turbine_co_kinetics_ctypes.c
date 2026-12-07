/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_gas_turbine_co_kinetics_ctypes.c | SHA-256: ca2959ab3eaf1943593cd09f */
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

FORMULADORA_API double formuladora_gas_turbine_co_kinetics_eval_c(double in_AH, double in_TIT, int *quality_code) {
    return formuladora_gas_turbine_co_kinetics_eval(in_AH, in_TIT, 1.5242, quality_code);
}

FORMULADORA_API void formuladora_gas_turbine_co_kinetics_eval_batch(int n_rows, const double *in_AH, const double *in_TIT, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_AH == NULL || in_TIT == NULL) { return; }
    formuladora_gas_turbine_co_kinetics_state_t st;
    formuladora_gas_turbine_co_kinetics_init(&st, 1.5242);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_gas_turbine_co_kinetics_step(&st, in_AH[i], in_TIT[i], 3600.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
