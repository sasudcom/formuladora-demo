/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_chemical_reactor_cstr_ctypes.c | SHA-256: 875825512a55093ef1716d8b */
#if defined(__has_include) && __has_include("../../c99/formuladora_chemical_reactor_cstr.h")
#include "../../c99/formuladora_chemical_reactor_cstr.h"
#else
#include "formuladora_chemical_reactor_cstr.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_chemical_reactor_cstr_eval_c(double in_C_A0, double in_F_feed, double in_T_react, double in_V_liq, int *quality_code) {
    return formuladora_chemical_reactor_cstr_eval(in_C_A0, in_F_feed, in_T_react, in_V_liq, 0.24330000000000002, quality_code);
}

FORMULADORA_API void formuladora_chemical_reactor_cstr_eval_batch(int n_rows, const double *in_C_A0, const double *in_F_feed, const double *in_T_react, const double *in_V_liq, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_C_A0 == NULL || in_F_feed == NULL || in_T_react == NULL || in_V_liq == NULL) { return; }
    formuladora_chemical_reactor_cstr_state_t st;
    formuladora_chemical_reactor_cstr_init(&st, 0.24330000000000002);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_chemical_reactor_cstr_step(&st, in_C_A0[i], in_F_feed[i], in_T_react[i], in_V_liq[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
