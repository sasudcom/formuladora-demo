/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora              */
/* Pasarela MATLAB / Simulink MEX (ISO C99): mex_formuladora_concrete_strength_uci165.c */
/* Caso: concrete_strength_uci165 | SHA-256 Expediente: 07636db6bfcdbf6e5728422d... */
/* Compilacion en MATLAB:  mex mex_formuladora_concrete_strength_uci165.c */
/* Uso: [y, q] = mex_formuladora_concrete_strength_uci165(in_Age, in_Cement, in_Fly_Ash, in_Slag, in_Water);  % opcional: (..., dt_s, reset) */
/* ============================================================================ */
#include "mex.h"
#if defined(__has_include) && __has_include("../c99/formuladora_concrete_strength_uci165.h")
#include "../c99/formuladora_concrete_strength_uci165.h"
#else
#include "formuladora_concrete_strength_uci165.h"
#endif

static formuladora_concrete_strength_uci165_state_t g_scalar_state;
static bool g_scalar_state_ready = false;

static void _formuladora_mex_atexit(void) {
    g_scalar_state_ready = false;
}

void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) {
    if (nrhs < 5 || nrhs > 7) {
        mexErrMsgIdAndTxt("SASUD:Formuladora:Arity", "Se requieren 5 entradas (in_Age, in_Cement, in_Fly_Ash, in_Slag, in_Water) [+ opcionales dt_s, reset].");
    }
    if (nlhs > 2) {
        mexErrMsgIdAndTxt("SASUD:Formuladora:Outputs", "Devuelve como maximo 2 salidas: [y, quality_code].");
    }
    bool any_empty = false;
    mwSize n_elem = 1;
    for (int j = 0; j < 5; ++j) {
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
    if (nrhs >= 6) {
        if (!mxIsDouble(prhs[5]) || mxIsComplex(prhs[5]) || mxGetNumberOfElements(prhs[5]) != 1) {
            mexErrMsgIdAndTxt("SASUD:Formuladora:Dt", "El argumento opcional dt_s debe ser un escalar real double.");
        }
        dt_scan_s = mxGetScalar(prhs[5]);
    }
    bool force_reset = false;
    if (nrhs >= 7) {
        if (!(mxIsLogicalScalar(prhs[6]) || (mxIsDouble(prhs[6]) && mxGetNumberOfElements(prhs[6]) == 1))) {
            mexErrMsgIdAndTxt("SASUD:Formuladora:Reset", "El argumento opcional reset debe ser un escalar logico o numerico.");
        }
        force_reset = (mxGetScalar(prhs[6]) != 0.0);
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
    if (n_elem == 1) {
        if (!g_scalar_state_ready) {
            formuladora_concrete_strength_uci165_init(&g_scalar_state, 32.96);
            mexAtExit(_formuladora_mex_atexit);
            g_scalar_state_ready = true;
        }
        int q = 0;
        y_out[0] = formuladora_concrete_strength_uci165_step(&g_scalar_state, p_0[0], p_1[0], p_2[0], p_3[0], p_4[0], dt_scan_s, force_reset, &q);
        if (q_out != NULL) { q_out[0] = (double)q; }
        return;
    }
    formuladora_concrete_strength_uci165_state_t st_batch;
    formuladora_concrete_strength_uci165_init(&st_batch, 32.96);
    for (mwSize i = 0; i < n_elem; ++i) {
        int q = 0;
        const bool rst_i = false;
        y_out[i] = formuladora_concrete_strength_uci165_step(&st_batch, (len_0 == 1 ? p_0[0] : p_0[i]), (len_1 == 1 ? p_1[0] : p_1[i]), (len_2 == 1 ? p_2[0] : p_2[i]), (len_3 == 1 ? p_3[0] : p_3[i]), (len_4 == 1 ? p_4[0] : p_4[i]), dt_scan_s, rst_i, &q);
        if (q_out != NULL) { q_out[i] = (double)q; }
    }
}
