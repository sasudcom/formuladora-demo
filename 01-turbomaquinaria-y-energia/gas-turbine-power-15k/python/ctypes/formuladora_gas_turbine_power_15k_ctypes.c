/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_gas_turbine_power_15k_ctypes.c | SHA-256: b3a95deab4ea7b79b1d75d4c */
#if defined(__has_include) && __has_include("../../c99/formuladora_gas_turbine_power_15k.h")
#include "../../c99/formuladora_gas_turbine_power_15k.h"
#else
#include "formuladora_gas_turbine_power_15k.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_gas_turbine_power_15k_eval_c(double in_AP, double in_AT, double in_CDP, double in_TIT, int *quality_code) {
    return formuladora_gas_turbine_power_15k_eval(in_AP, in_AT, in_CDP, in_TIT, 133.77, quality_code);
}

FORMULADORA_API void formuladora_gas_turbine_power_15k_eval_batch(int n_rows, const double *in_AP, const double *in_AT, const double *in_CDP, const double *in_TIT, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_AP == NULL || in_AT == NULL || in_CDP == NULL || in_TIT == NULL) { return; }
    formuladora_gas_turbine_power_15k_state_t st;
    formuladora_gas_turbine_power_15k_init(&st, 133.77);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_gas_turbine_power_15k_step(&st, in_AP[i], in_AT[i], in_CDP[i], in_TIT[i], 3600.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
