/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Puente C99 para Python ctypes / FFI: formuladora_electric_motor_thermal_ctypes.c | SHA-256: 3c76887e8265788923591b9b */
#if defined(__has_include) && __has_include("../../c99/formuladora_electric_motor_thermal.h")
#include "../../c99/formuladora_electric_motor_thermal.h"
#else
#include "formuladora_electric_motor_thermal.h"
#endif

#ifdef _WIN32
#define FORMULADORA_API __declspec(dllexport)
#else
#define FORMULADORA_API __attribute__((visibility("default")))
#endif

FORMULADORA_API double formuladora_electric_motor_thermal_eval_c(double in_G_base, double in_G_forced, double in_I, double in_P_other, double in_R_amb, double in_T_amb, double in_alpha_R, double in_v_air, double in_v_rated, int *quality_code) {
    return formuladora_electric_motor_thermal_eval(in_G_base, in_G_forced, in_I, in_P_other, in_R_amb, in_T_amb, in_alpha_R, in_v_air, in_v_rated, 328.2405129218611, quality_code);
}

FORMULADORA_API void formuladora_electric_motor_thermal_eval_batch(int n_rows, const double *in_G_base, const double *in_G_forced, const double *in_I, const double *in_P_other, const double *in_R_amb, const double *in_T_amb, const double *in_alpha_R, const double *in_v_air, const double *in_v_rated, double *y_out, int *q_out) {
    if (n_rows <= 0 || y_out == NULL || in_G_base == NULL || in_G_forced == NULL || in_I == NULL || in_P_other == NULL || in_R_amb == NULL || in_T_amb == NULL || in_alpha_R == NULL || in_v_air == NULL || in_v_rated == NULL) { return; }
    formuladora_electric_motor_thermal_state_t st;
    formuladora_electric_motor_thermal_init(&st, 328.2405129218611);
    for (int i = 0; i < n_rows; ++i) {
        int q = 0;
        y_out[i] = formuladora_electric_motor_thermal_step(&st, in_G_base[i], in_G_forced[i], in_I[i], in_P_other[i], in_R_amb[i], in_T_amb[i], in_alpha_R[i], in_v_air[i], in_v_rated[i], 1.0, false, &q);
        if (q_out != NULL) { q_out[i] = q; }
    }
}
