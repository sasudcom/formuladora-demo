% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_nasa_airfoil_ml_distilled_matlab.m
% Caso: nasa_airfoil_ml_distilled | SHA-256 Expediente: 5c512f234511052026d628685d703ecd9479834b664d2df956aca5fe3babf976

fprintf('Compilando mex_formuladora_nasa_airfoil_ml_distilled.c ...\n');
mex('mex_formuladora_nasa_airfoil_ml_distilled.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_nasa_airfoil_ml_distilled(39.600000000000001, 12.6, 0.15240000000000001, 0.058411299999999999, 1000);
assert(q_P10 == 0 && abs(y_P10 - (121.61479735079193)) <= 1.21614797351e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_nasa_airfoil_ml_distilled(71.299999999999997, 4, 0.2286, 0.0040060299999999998, 500);
assert(q_P50 == 0 && abs(y_P50 - (131.02488541386504)) <= 1.31024885414e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_nasa_airfoil_ml_distilled(31.699999999999999, 0, 0.050799999999999998, 0.00081216399999999998, 5000);
assert(q_P90 == 0 && abs(y_P90 - (127.57456254136605)) <= 1.27574562541e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_nasa_airfoil_ml_distilled([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
