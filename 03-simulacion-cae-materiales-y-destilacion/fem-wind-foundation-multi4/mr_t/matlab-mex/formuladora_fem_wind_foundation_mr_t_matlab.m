% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fem_wind_foundation_mr_t_matlab.m
% Caso: fem_wind_foundation_mr_t | SHA-256 Expediente: b471c382eb3182c8216de0d62509c8f34985042001cbe9e4b1a4e93279d7e52c

fprintf('Compilando mex_formuladora_fem_wind_foundation_mr_t.c ...\n');
mex('mex_formuladora_fem_wind_foundation_mr_t.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_fem_wind_foundation_mr_t(20.874289999999998, 0.93847000000000003, 1.90523, 3509.7991999999999, 18.15044, 1.0836399999999999);
assert(q_P10 == 0 && abs(y_P10 - (-2.5237193058954475)) <= 2.5237193059e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_fem_wind_foundation_mr_t(23, 0.80000000000000004, 1.5, 2000, 18, 0.90000000000000002);
assert(q_P50 == 0 && abs(y_P50 - (-1.5959091135426557)) <= 1.59590911354e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_fem_wind_foundation_mr_t(23, 0.80000000000000004, 1, 2000, 0, 0.90000000000000002);
assert(q_P90 == 0 && abs(y_P90 - (0.077481492734618546)) <= 1e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_fem_wind_foundation_mr_t([], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
