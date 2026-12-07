/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Pasarela MATLAB / Simulink MEX (ISO C99): mex_formuladora_heat_exchanger_deadtime.c */
/* Caso: heat_exchanger_deadtime | SHA-256 Expediente: 4e17782752405ba8b617e5de... */
/* Compilacion en MATLAB:  mex mex_formuladora_heat_exchanger_deadtime.c */
/* Uso: [y, q] = mex_formuladora_heat_exchanger_deadtime(in_T_cold_in, in_T_hot_in, in_m_dot_cold, in_m_dot_hot);  % opcional: (..., dt_s, reset) */
/* ============================================================================ */
#include "mex.h"
#if defined(__has_include) && __has_include("../c99/formuladora_heat_exchanger_deadtime.h")
#include "../c99/formuladora_heat_exchanger_deadtime.h"
#else
#include "formuladora_heat_exchanger_deadtime.h"
#endif

static formuladora_heat_exchanger_deadtime_state_t g_scalar_state;
static bool g_scalar_state_ready = false;

static void _formuladora_mex_atexit(void) {
    g_scalar_state_ready = false;
}

void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) {
    if (nrhs < 4 || nrhs > 6) {
        mexErrMsgIdAndTxt("SASUD:Formuladora:Arity", "Se requieren 4 entradas (in_T_cold_in, in_T_hot_in, in_m_dot_cold, in_m_dot_hot) [+ opcionales dt_s, reset].");
    }
    if (nlhs > 2) {
        mexErrMsgIdAndTxt("SASUD:Formuladora:Outputs", "Devuelve como maximo 2 salidas: [y, quality_code].");
    }
    bool any_empty = false;
    mwSize n_elem = 1;
    for (int j = 0; j < 4; ++j) {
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
    double dt_scan_s = 10.0;
    if (nrhs >= 5) {
        if (!mxIsDouble(prhs[4]) || mxIsComplex(prhs[4]) || mxGetNumberOfElements(prhs[4]) != 1) {
            mexErrMsgIdAndTxt("SASUD:Formuladora:Dt", "El argumento opcional dt_s debe ser un escalar real double.");
        }
        dt_scan_s = mxGetScalar(prhs[4]);
    }
    bool force_reset = false;
    if (nrhs >= 6) {
        if (!(mxIsLogicalScalar(prhs[5]) || (mxIsDouble(prhs[5]) && mxGetNumberOfElements(prhs[5]) == 1))) {
            mexErrMsgIdAndTxt("SASUD:Formuladora:Reset", "El argumento opcional reset debe ser un escalar logico o numerico.");
        }
        force_reset = (mxGetScalar(prhs[5]) != 0.0);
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
    if (n_elem == 1) {
        if (!g_scalar_state_ready) {
            formuladora_heat_exchanger_deadtime_init(&g_scalar_state, 1577.43065);
            mexAtExit(_formuladora_mex_atexit);
            g_scalar_state_ready = true;
        }
        int q = 0;
        y_out[0] = formuladora_heat_exchanger_deadtime_step(&g_scalar_state, p_0[0], p_1[0], p_2[0], p_3[0], dt_scan_s, force_reset, &q);
        if (q_out != NULL) { q_out[0] = (double)q; }
        return;
    }
    formuladora_heat_exchanger_deadtime_state_t st_batch;
    formuladora_heat_exchanger_deadtime_init(&st_batch, 1577.43065);
    for (mwSize i = 0; i < n_elem; ++i) {
        int q = 0;
        const bool rst_i = ((i == 0) || force_reset);
        y_out[i] = formuladora_heat_exchanger_deadtime_step(&st_batch, (len_0 == 1 ? p_0[0] : p_0[i]), (len_1 == 1 ? p_1[0] : p_1[i]), (len_2 == 1 ? p_2[0] : p_2[i]), (len_3 == 1 ? p_3[0] : p_3[i]), dt_scan_s, rst_i, &q);
        if (q_out != NULL) { q_out[i] = (double)q; }
    }
}
