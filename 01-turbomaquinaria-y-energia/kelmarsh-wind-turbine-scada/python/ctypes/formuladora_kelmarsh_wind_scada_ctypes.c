/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_kelmarsh_wind_scada_ctypes.c | SHA-256: 31d7b694c6f85a494d6f43dc */
#if defined(__has_include) && __has_include("../../c99/formuladora_kelmarsh_wind_scada.h")
#include "../../c99/formuladora_kelmarsh_wind_scada.h"
#else
#include "formuladora_kelmarsh_wind_scada.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_kelmarsh_wind_scada_eval_c(double in_T_amb, double in_v_wind, int *quality_code) {
    return formuladora_kelmarsh_wind_scada_eval(in_T_amb, in_v_wind, 494.45598000000007, quality_code);
}

FORMULADORA_API void formuladora_kelmarsh_wind_scada_eval_batch(int n_rows, const double *in_T_amb, const double *in_v_wind, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_T_amb == NULL || in_v_wind == NULL) { return; }
    formuladora_kelmarsh_wind_scada_state_t st;
    formuladora_kelmarsh_wind_scada_init(&st, 494.45598000000007);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_kelmarsh_wind_scada_step(&st, in_T_amb[i], in_v_wind[i], 600.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
