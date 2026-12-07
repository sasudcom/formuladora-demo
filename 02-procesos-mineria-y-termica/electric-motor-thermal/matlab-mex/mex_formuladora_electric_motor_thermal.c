/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Pasarela MATLAB / Simulink MEX (ISO C99): mex_formuladora_electric_motor_thermal.c */
/* Caso: electric_motor_thermal | SHA-256 Expediente: 1cb9719fc86883cdbe0ae4a6... */
/* Compilacion en MATLAB:  mex mex_formuladora_electric_motor_thermal.c */
/* Uso: [y, q] = mex_formuladora_electric_motor_thermal(in_G_base, in_G_forced, in_I, in_P_other, in_R_amb, in_T_amb, in_alpha_R, in_v_air, in_v_rated);  % opcional: (..., dt_s, reset) */
/* ============================================================================ */
#include "mex.h"
#if defined(__has_include) && __has_include("../c99/formuladora_electric_motor_thermal.h")
#include "../c99/formuladora_electric_motor_thermal.h"
#else
#include "formuladora_electric_motor_thermal.h"
#endif

static formuladora_electric_motor_thermal_state_t g_scalar_state;
static bool g_scalar_state_ready = false;

static void _formuladora_mex_atexit(void) {
    g_scalar_state_ready = false;
}

void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) {
    if (nrhs < 9 || nrhs > 11) {
        mexErrMsgIdAndTxt("SASUD:Formuladora:Arity", "Se requieren 9 entradas (in_G_base, in_G_forced, in_I, in_P_other, in_R_amb, in_T_amb, in_alpha_R, in_v_air, in_v_rated) [+ opcionales dt_s, reset].");
    }
    if (nlhs > 2) {
        mexErrMsgIdAndTxt("SASUD:Formuladora:Outputs", "Devuelve como maximo 2 salidas: [y, quality_code].");
    }
    bool any_empty = false;
    mwSize n_elem = 1;
    for (int j = 0; j < 9; ++j) {
        if (!mxIsDouble(prhs[j]) || mxIsComplex(prhs[j])) {
            mexErrMsgIdAndTxt("SASUD:Formuladora:Type", "Todas las entradas deben ser arreglos reales double.");
        }
        mwSize nj = mxGetNumberOfElements(prhs[j]);
        if (nj == 0) {
            any_empty = true;
        } else if (nj > 1) {
            if (n_elem == 1) { n_elem = nj; }
            else if (nj != n_elem) {
                mexErrMsgIdAndTxt("SASUD:Formuladora:Shape", "Las entradas vectoriales deben tener igual longitud.");
            }
        }
    }
    if (any_empty) {
        plhs[0] = mxCreateDoubleMatrix(0, 1, mxREAL);
        if (nlhs >= 2) { plhs[1] = mxCreateDoubleMatrix(0, 1, mxREAL); }
        return;
    }
    double dt_scan_s = 1.0;
    if (nrhs >= 10) {
        if (!mxIsDouble(prhs[9]) || mxIsComplex(prhs[9]) || mxGetNumberOfElements(prhs[9]) != 1) {
            mexErrMsgIdAndTxt("SASUD:Formuladora:Dt", "El argumento opcional dt_s debe ser un escalar real double.");
        }
        dt_scan_s = mxGetScalar(prhs[9]);
    }
    bool force_reset = false;
    if (nrhs >= 11) {
        if (!(mxIsLogicalScalar(prhs[10]) || (mxIsDouble(prhs[10]) && mxGetNumberOfElements(prhs[10]) == 1))) {
            mexErrMsgIdAndTxt("SASUD:Formuladora:Reset", "El argumento opcional reset debe ser un escalar logico o numerico.");
        }
        force_reset = (mxGetScalar(prhs[10]) != 0.0);
    }
    plhs[0] = mxCreateDoubleMatrix(n_elem, 1, mxREAL);
    double *y_out = mxGetPr(plhs[0]);
    double *q_out = NULL;
    if (nlhs >= 2) {
        plhs[1] = mxCreateDoubleMatrix(n_elem, 1, mxREAL);
        q_out = mxGetPr(plhs[1]);
    }
    const double *p_0 = mxGetPr(prhs[0]);
    const mwSize len_0 = mxGetNumberOfElements(prhs[0]);
    const double *p_1 = mxGetPr(prhs[1]);
    const mwSize len_1 = mxGetNumberOfElements(prhs[1]);
    const double *p_2 = mxGetPr(prhs[2]);
    const mwSize len_2 = mxGetNumberOfElements(prhs[2]);
    const double *p_3 = mxGetPr(prhs[3]);
    const mwSize len_3 = mxGetNumberOfElements(prhs[3]);
    const double *p_4 = mxGetPr(prhs[4]);
    const mwSize len_4 = mxGetNumberOfElements(prhs[4]);
    const double *p_5 = mxGetPr(prhs[5]);
    const mwSize len_5 = mxGetNumberOfElements(prhs[5]);
    const double *p_6 = mxGetPr(prhs[6]);
    const mwSize len_6 = mxGetNumberOfElements(prhs[6]);
    const double *p_7 = mxGetPr(prhs[7]);
    const mwSize len_7 = mxGetNumberOfElements(prhs[7]);
    const double *p_8 = mxGetPr(prhs[8]);
    const mwSize len_8 = mxGetNumberOfElements(prhs[8]);
    if (n_elem == 1) {
        if (!g_scalar_state_ready) {
            formuladora_electric_motor_thermal_init(&g_scalar_state, 328.2405129218611);
            mexAtExit(_formuladora_mex_atexit);
            g_scalar_state_ready = true;
        }
        int q = 0;
        y_out[0] = formuladora_electric_motor_thermal_step(&g_scalar_state, p_0[0], p_1[0], p_2[0], p_3[0], p_4[0], p_5[0], p_6[0], p_7[0], p_8[0], dt_scan_s, force_reset, &q);
        if (q_out != NULL) { q_out[0] = (double)q; }
        return;
    }
    formuladora_electric_motor_thermal_state_t st_batch;
    formuladora_electric_motor_thermal_init(&st_batch, 328.2405129218611);
    for (mwSize i = 0; i < n_elem; ++i) {
        int q = 0;
        const bool rst_i = false;
        y_out[i] = formuladora_electric_motor_thermal_step(&st_batch, (len_0 == 1 ? p_0[0] : p_0[i]), (len_1 == 1 ? p_1[0] : p_1[i]), (len_2 == 1 ? p_2[0] : p_2[i]), (len_3 == 1 ? p_3[0] : p_3[i]), (len_4 == 1 ? p_4[0] : p_4[i]), (len_5 == 1 ? p_5[0] : p_5[i]), (len_6 == 1 ? p_6[0] : p_6[i]), (len_7 == 1 ? p_7[0] : p_7[i]), (len_8 == 1 ? p_8[0] : p_8[i]), dt_scan_s, rst_i, &q);
        if (q_out != NULL) { q_out[i] = (double)q; }
    }
}
