/* ============================================================================ */
/* SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)      */
/* Pasarela MATLAB / Simulink MEX (ISO C99): mex_formuladora_fleet_r1_heatpump_arotherm.c */
/* Caso: r1_heatpump_arotherm | SHA-256 Expediente Flota: 36bd1194638bcea389ef70a3... */
/* Compilacion en MATLAB:  mex mex_formuladora_fleet_r1_heatpump_arotherm.c */
/* Uso: [y, q, shadow_ratio] = mex_formuladora_fleet_r1_heatpump_arotherm(in_Q_heat, in_T_flow, in_T_outside, in_P_nom, kappa_c_comp);  % opcional: (..., y_meas_plant) */
/* ============================================================================ */
#include "mex.h"
#if defined(__has_include) && __has_include("../c99/formuladora_fleet_r1_heatpump_arotherm.h")
#include "../c99/formuladora_fleet_r1_heatpump_arotherm.h"
#else
#include "formuladora_fleet_r1_heatpump_arotherm.h"
#endif

static formuladora_fleet_r1_heatpump_arotherm_state_t g_fleet_scalar_state;
static bool g_fleet_scalar_ready = false;

static void _formuladora_fleet_mex_atexit(void) {
    g_fleet_scalar_ready = false;
}

static double _fleet_shadow_ratio(const formuladora_fleet_r1_heatpump_arotherm_state_t *st) {
    if (st == NULL || st->shadow_n_obs == 0UL || FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_SIGMA_FLEET_SI <= 0.0) { return 0.0; }
    return sqrt(st->shadow_ewma_resid_sq_si) / FORMULADORA_FLEET_R1_HEATPUMP_AROTHERM_SHADOW_SIGMA_FLEET_SI;
}

void mexFunction(int nlhs, mxArray *plhs[], int nrhs, const mxArray *prhs[]) {
    if (nrhs < 5 || nrhs > 6) {
        mexErrMsgIdAndTxt("SASUD:FormuladoraFleet:Arity", "Se requieren 5 argumentos (in_Q_heat, in_T_flow, in_T_outside, in_P_nom, kappa_c_comp) [+ opcional y_meas_plant para Shadow Mode].");
    }
    if (nlhs > 3) {
        mexErrMsgIdAndTxt("SASUD:FormuladoraFleet:Outputs", "Devuelve como maximo 3 salidas: [y, quality_code, shadow_rmse_ratio].");
    }
    bool any_empty = false;
    mwSize n_elem = 1;
    for (int j = 0; j < 5; ++j) {
        if (!mxIsDouble(prhs[j]) || mxIsComplex(prhs[j])) {
            mexErrMsgIdAndTxt("SASUD:FormuladoraFleet:Type", "Todas las entradas deben ser arreglos reales double.");
        }
        mwSize nj = mxGetNumberOfElements(prhs[j]);
        if (nj == 0) {
            any_empty = true;
        } else if (nj > 1) {
            if (n_elem == 1) { n_elem = nj; }
            else if (nj != n_elem) {
                mexErrMsgIdAndTxt("SASUD:FormuladoraFleet:Shape", "Las entradas vectoriales deben tener igual longitud.");
            }
        }
    }
    if (any_empty) {
        plhs[0] = mxCreateDoubleMatrix(0, 1, mxREAL);
        if (nlhs >= 2) { plhs[1] = mxCreateDoubleMatrix(0, 1, mxREAL); }
        if (nlhs >= 3) { plhs[2] = mxCreateDoubleMatrix(0, 1, mxREAL); }
        return;
    }
    bool has_ym_arg = (nrhs == 6);
    const double *p_ym = NULL;
    mwSize l_ym = 0;
    if (has_ym_arg) {
        if (!mxIsDouble(prhs[5]) || mxIsComplex(prhs[5])) {
            mexErrMsgIdAndTxt("SASUD:FormuladoraFleet:Type", "El argumento opcional y_meas_plant debe ser real double.");
        }
        l_ym = mxGetNumberOfElements(prhs[5]);
        if (l_ym == 0) {
            has_ym_arg = false;
        } else {
            if (l_ym > 1) {
                if (n_elem == 1) { n_elem = l_ym; }
                else if (l_ym != n_elem) {
                    mexErrMsgIdAndTxt("SASUD:FormuladoraFleet:Shape", "y_meas_plant debe ser escalar o coincidir con la longitud vectorial.");
                }
            }
            p_ym = mxGetPr(prhs[5]);
        }
    }
    plhs[0] = mxCreateDoubleMatrix(n_elem, 1, mxREAL);
    double *y_out = mxGetPr(plhs[0]);
    double *q_out = NULL;
    if (nlhs >= 2) {
        plhs[1] = mxCreateDoubleMatrix(n_elem, 1, mxREAL);
        q_out = mxGetPr(plhs[1]);
    }
    double *sh_out = NULL;
    if (nlhs >= 3) {
        plhs[2] = mxCreateDoubleMatrix(n_elem, 1, mxREAL);
        sh_out = mxGetPr(plhs[2]);
    }
    const double *pin_0 = mxGetPr(prhs[0]);
    const mwSize lin_0 = mxGetNumberOfElements(prhs[0]);
    const double *pin_1 = mxGetPr(prhs[1]);
    const mwSize lin_1 = mxGetNumberOfElements(prhs[1]);
    const double *pin_2 = mxGetPr(prhs[2]);
    const mwSize lin_2 = mxGetNumberOfElements(prhs[2]);
    const double *pin_3 = mxGetPr(prhs[3]);
    const mwSize lin_3 = mxGetNumberOfElements(prhs[3]);
    const double *pkp_0 = mxGetPr(prhs[4]);
    const mwSize lkp_0 = mxGetNumberOfElements(prhs[4]);
    if (n_elem == 1) {
        if (!g_fleet_scalar_ready) {
            formuladora_fleet_r1_heatpump_arotherm_init(&g_fleet_scalar_state, 596.1500000000001);
            mexAtExit(_formuladora_fleet_mex_atexit);
            g_fleet_scalar_ready = true;
        }
        formuladora_fleet_r1_heatpump_arotherm_asset_params_t ap = formuladora_fleet_r1_heatpump_arotherm_default_params();
        ap.c_comp = pkp_0[0];
        const bool has_ym = (has_ym_arg && isfinite(p_ym[0]));
        const double ym_v = has_ym ? p_ym[0] : 0.0;
        int q = 0;
        y_out[0] = formuladora_fleet_r1_heatpump_arotherm_step(&g_fleet_scalar_state, &ap, pin_0[0], pin_1[0], pin_2[0], pin_3[0], has_ym, ym_v, &q);
        if (q_out != NULL) { q_out[0] = (double)q; }
        if (sh_out != NULL) { sh_out[0] = has_ym ? _fleet_shadow_ratio(&g_fleet_scalar_state) : 0.0; }
        return;
    }
    formuladora_fleet_r1_heatpump_arotherm_state_t st_batch;
    formuladora_fleet_r1_heatpump_arotherm_init(&st_batch, 596.1500000000001);
    formuladora_fleet_r1_heatpump_arotherm_asset_params_t ap_i = formuladora_fleet_r1_heatpump_arotherm_default_params();
    for (mwSize i = 0; i < n_elem; ++i) {
        ap_i.c_comp = (lkp_0 == 1 ? pkp_0[0] : pkp_0[i]);
        const double ym_raw = has_ym_arg ? (l_ym == 1 ? p_ym[0] : p_ym[i]) : 0.0;
        const bool has_ym_i = (has_ym_arg && isfinite(ym_raw));
        int q = 0;
        y_out[i] = formuladora_fleet_r1_heatpump_arotherm_step(&st_batch, &ap_i, (lin_0 == 1 ? pin_0[0] : pin_0[i]), (lin_1 == 1 ? pin_1[0] : pin_1[i]), (lin_2 == 1 ? pin_2[0] : pin_2[i]), (lin_3 == 1 ? pin_3[0] : pin_3[i]), has_ym_i, has_ym_i ? ym_raw : 0.0, &q);
        if (q_out != NULL) { q_out[i] = (double)q; }
        if (sh_out != NULL) { sh_out[i] = has_ym_i ? _fleet_shadow_ratio(&st_batch) : 0.0; }
    }
}
