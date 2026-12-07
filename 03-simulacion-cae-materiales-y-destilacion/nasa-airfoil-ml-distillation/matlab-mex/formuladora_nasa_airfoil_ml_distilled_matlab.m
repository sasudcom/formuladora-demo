% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_nasa_airfoil_ml_distilled_matlab.m
% Caso: nasa_airfoil_ml_distilled | SHA-256 Expediente: 291d57c13225b3bbb84c06745c72d790e7b52a6c9c675e73b8716cc92aa2bcff

fprintf('Compilando mex_formuladora_nasa_airfoil_ml_distilled.c ...\n');
mex('mex_formuladora_nasa_airfoil_ml_distilled.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_nasa_airfoil_ml_distilled(39.600000000000001, 12.6, 0.15240000000000001, 0.058411299999999999, 1000);
assert(q_P10 == 0 && abs(y_P10 - (122.26833319847489)) <= 1.22268333198e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_nasa_airfoil_ml_distilled(71.299999999999997, 4, 0.2286, 0.0040060299999999998, 500);
assert(q_P50 == 0 && abs(y_P50 - (128.73196731207955)) <= 1.28731967312e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_nasa_airfoil_ml_distilled(31.699999999999999, 0, 0.050799999999999998, 0.00081216399999999998, 5000);
assert(q_P90 == 0 && abs(y_P90 - (129.58673010285102)) <= 1.29586730103e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_nasa_airfoil_ml_distilled([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
