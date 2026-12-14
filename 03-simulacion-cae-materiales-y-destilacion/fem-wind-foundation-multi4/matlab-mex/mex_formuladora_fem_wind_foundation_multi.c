/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora */
/* Pasarela MATLAB/Simulink MEX Multi-Salida: mex_formuladora_fem_wind_foundation_multi.c | SHA-256: f2ae9e790a07dea5523bcfdf3277741341bdbbedabe3142594ad8f863d804c17 */
/* Compilacion: mex mex_formuladora_fem_wind_foundation_multi.c  | Uso: [Y, Q] = mex_formuladora_fem_wind_foundation_multi(in_Dbot, in_Econc, in_Esoil, in_H1, in_N, in_ecc, in_H2, in_gammaG, in_H3); */
#include "mex.h"
#if defined(__has_include) && __has_include("../c99/formuladora_fem_wind_foundation_multi.h")
#include "../c99/formuladora_fem_wind_foundation_multi.h"
#else
#include "formuladora_fem_wind_foundation_multi.h"
#endif

static formuladora_fem_wind_foundation_multi_state_t g_multi_scalar_st;
static bool g_multi_scalar_ready = false;
static void _multi_mex_atexit(void) { g_multi_scalar_ready = false; }

void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) {
    if (nrhs < 9 || nrhs > 11) { mexErrMsgIdAndTxt("SASUD:Formuladora:Arity", "Se requieren 9 entradas (in_Dbot, in_Econc, in_Esoil, in_H1, in_N, in_ecc, in_H2, in_gammaG, in_H3) [+ opcionales dt_s, reset]."); }
    if (nlhs > 2) { mexErrMsgIdAndTxt("SASUD:Formuladora:Outputs", "Devuelve [Y, Q] (matrices N x K)."); }
    bool any_empty = false;
    mwSize n_elem = 1;
    for (int j = 0; j < 9; ++j) {
        if (!mxIsDouble(prhs[j]) || mxIsComplex(prhs[j])) { mexErrMsgIdAndTxt("SASUD:Formuladora:Type", "Entradas double requeridas."); }
        mwSize nj = mxGetNumberOfElements(prhs[j]);
        if (nj == 0) { any_empty = true; }
        else if (nj > 1) { if (n_elem == 1) n_elem = nj; else if (nj != n_elem) mexErrMsgIdAndTxt("SASUD:Formuladora:Shape", "Longitudes incompatibles."); }
    }
    if (any_empty) {
        plhs[0] = mxCreateDoubleMatrix(0, 4, mxREAL);
        if (nlhs >= 2) { plhs[1] = mxCreateDoubleMatrix(0, 4, mxREAL); }
        return;
    }
    double dt_scan_s = 1.0;
    if (nrhs >= 10) { dt_scan_s = mxGetScalar(prhs[9]); }
    bool force_reset = false;
    if (nrhs >= 11) { force_reset = (mxGetScalar(prhs[10]) != 0.0); }
    plhs[0] = mxCreateDoubleMatrix(n_elem, 4, mxREAL);
    double *Y = mxGetPr(plhs[0]);
    double *Q = NULL;
    if (nlhs >= 2) { plhs[1] = mxCreateDoubleMatrix(n_elem, 4, mxREAL); Q = mxGetPr(plhs[1]); }
    const double *p_0 = mxGetPr(prhs[0]); const mwSize len_0 = mxGetNumberOfElements(prhs[0]);
    const double *p_1 = mxGetPr(prhs[1]); const mwSize len_1 = mxGetNumberOfElements(prhs[1]);
    const double *p_2 = mxGetPr(prhs[2]); const mwSize len_2 = mxGetNumberOfElements(prhs[2]);
    const double *p_3 = mxGetPr(prhs[3]); const mwSize len_3 = mxGetNumberOfElements(prhs[3]);
    const double *p_4 = mxGetPr(prhs[4]); const mwSize len_4 = mxGetNumberOfElements(prhs[4]);
    const double *p_5 = mxGetPr(prhs[5]); const mwSize len_5 = mxGetNumberOfElements(prhs[5]);
    const double *p_6 = mxGetPr(prhs[6]); const mwSize len_6 = mxGetNumberOfElements(prhs[6]);
    const double *p_7 = mxGetPr(prhs[7]); const mwSize len_7 = mxGetNumberOfElements(prhs[7]);
    const double *p_8 = mxGetPr(prhs[8]); const mwSize len_8 = mxGetNumberOfElements(prhs[8]);
    if (n_elem == 1) {
        if (!g_multi_scalar_ready) { formuladora_fem_wind_foundation_multi_init(&g_multi_scalar_st); mexAtExit(_multi_mex_atexit); g_multi_scalar_ready = true; }
        formuladora_fem_wind_foundation_multi_output_t r = formuladora_fem_wind_foundation_multi_step(&g_multi_scalar_st, p_0[0], p_1[0], p_2[0], p_3[0], p_4[0], p_5[0], p_6[0], p_7[0], p_8[0], dt_scan_s, force_reset);
        Y[0] = r.out_mr_c; if (Q != NULL) { Q[0] = (double)r.quality_mr_c; }
        Y[1] = r.out_mr_t; if (Q != NULL) { Q[1] = (double)r.quality_mr_t; }
        Y[2] = r.out_mt_c; if (Q != NULL) { Q[2] = (double)r.quality_mt_c; }
        Y[3] = r.out_mt_t; if (Q != NULL) { Q[3] = (double)r.quality_mt_t; }
        return;
    }
    formuladora_fem_wind_foundation_multi_state_t st;
    formuladora_fem_wind_foundation_multi_init(&st);
    for (mwSize i = 0; i < n_elem; ++i) {
        formuladora_fem_wind_foundation_multi_output_t r = formuladora_fem_wind_foundation_multi_step(&st, (len_0 == 1 ? p_0[0] : p_0[i]), (len_1 == 1 ? p_1[0] : p_1[i]), (len_2 == 1 ? p_2[0] : p_2[i]), (len_3 == 1 ? p_3[0] : p_3[i]), (len_4 == 1 ? p_4[0] : p_4[i]), (len_5 == 1 ? p_5[0] : p_5[i]), (len_6 == 1 ? p_6[0] : p_6[i]), (len_7 == 1 ? p_7[0] : p_7[i]), (len_8 == 1 ? p_8[0] : p_8[i]), dt_scan_s, false);
        Y[i + (0 * n_elem)] = r.out_mr_c;
        if (Q != NULL) { Q[i + (0 * n_elem)] = (double)r.quality_mr_c; }
        Y[i + (1 * n_elem)] = r.out_mr_t;
        if (Q != NULL) { Q[i + (1 * n_elem)] = (double)r.quality_mr_t; }
        Y[i + (2 * n_elem)] = r.out_mt_c;
        if (Q != NULL) { Q[i + (2 * n_elem)] = (double)r.quality_mt_c; }
        Y[i + (3 * n_elem)] = r.out_mt_t;
        if (Q != NULL) { Q[i + (3 * n_elem)] = (double)r.quality_mt_t; }
    }
}
