/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_concrete_strength_uci165_ctypes.c | SHA-256: fcc860b1bd638c4b32d957db */
#if defined(__has_include) && __has_include("../../c99/formuladora_concrete_strength_uci165.h")
#include "../../c99/formuladora_concrete_strength_uci165.h"
#else
#include "formuladora_concrete_strength_uci165.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_concrete_strength_uci165_eval_c(double in_Age, double in_Cement, double in_Fly_Ash, double in_Slag, double in_Water, int *quality_code) {
    return formuladora_concrete_strength_uci165_eval(in_Age, in_Cement, in_Fly_Ash, in_Slag, in_Water, 32.96, quality_code);
}

FORMULADORA_API void formuladora_concrete_strength_uci165_eval_batch(int n_rows, const double *in_Age, const double *in_Cement, const double *in_Fly_Ash, const double *in_Slag, const double *in_Water, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_Age == NULL || in_Cement == NULL || in_Fly_Ash == NULL || in_Slag == NULL || in_Water == NULL) { return; }
    formuladora_concrete_strength_uci165_state_t st;
    formuladora_concrete_strength_uci165_init(&st, 32.96);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_concrete_strength_uci165_step(&st, in_Age[i], in_Cement[i], in_Fly_Ash[i], in_Slag[i], in_Water[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
