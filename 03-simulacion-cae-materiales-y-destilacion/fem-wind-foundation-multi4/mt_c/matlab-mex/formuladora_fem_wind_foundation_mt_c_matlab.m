% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fem_wind_foundation_mt_c_matlab.m
% Caso: fem_wind_foundation_mt_c | SHA-256 Expediente: 8318eeecf2f8bfa0e6fde8a16b8284f0467e6078ebbfa7b33ad19f3289a440c9

fprintf('Compilando mex_formuladora_fem_wind_foundation_mt_c.c ...\n');
mex('mex_formuladora_fem_wind_foundation_mt_c.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_fem_wind_foundation_mt_c(23, 0.80000000000000004, 1.5, 2000, 0);
assert(q_P10 == 0 && abs(y_P10 - (0.027273337550603641)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_fem_wind_foundation_mt_c(17, 1.6000000000000001, 1, 2000, 18);
assert(q_P50 == 0 && abs(y_P50 - (1.0626023792803538)) <= 1.06260237928e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_fem_wind_foundation_mt_c(23, 1.2, 2, 2000, 26);
assert(q_P90 == 0 && abs(y_P90 - (1.7283130047607984)) <= 1.72831300476e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_fem_wind_foundation_mt_c([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
