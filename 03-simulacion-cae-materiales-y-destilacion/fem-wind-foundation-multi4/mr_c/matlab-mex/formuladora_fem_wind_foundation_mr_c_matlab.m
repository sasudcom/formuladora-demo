% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fem_wind_foundation_mr_c_matlab.m
% Caso: fem_wind_foundation_mr_c | SHA-256 Expediente: a6d27baa1d1579e139e0e903e8b785151f04d8ae5ed9695923b8a5f21b517526

fprintf('Compilando mex_formuladora_fem_wind_foundation_mr_c.c ...\n');
mex('mex_formuladora_fem_wind_foundation_mr_c.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_fem_wind_foundation_mr_c(23, 25, 1.2, 2000, 0);
assert(q_P10 == 0 && abs(y_P10 - (0.18336995033386963)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_fem_wind_foundation_mr_c(20, 75, 1.6000000000000001, 2000, 18);
assert(q_P50 == 0 && abs(y_P50 - (1.5698195927883365)) <= 1.56981959279e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_fem_wind_foundation_mr_c(23, 25, 1.2, 2000, 26);
assert(q_P90 == 0 && abs(y_P90 - (2.8360953985718962)) <= 2.83609539857e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_fem_wind_foundation_mr_c([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
