% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fem_wind_foundation_mr_c_matlab.m
% Caso: fem_wind_foundation_mr_c | SHA-256 Expediente: 6cce0cd49d212710b4f957856704d3eb1ca4f8cc14fcabc27b0456e0da64dfac

fprintf('Compilando mex_formuladora_fem_wind_foundation_mr_c.c ...\n');
mex('mex_formuladora_fem_wind_foundation_mr_c.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_fem_wind_foundation_mr_c(23, 37000, 25, 1.2, 2000, 0);
assert(q_P10 == 0 && abs(y_P10 - (0.099074150044043297)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_fem_wind_foundation_mr_c(20, 30000, 75, 1.6000000000000001, 2000, 18);
assert(q_P50 == 0 && abs(y_P50 - (1.6769943334538342)) <= 1.67699433345e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_fem_wind_foundation_mr_c(23, 37000, 25, 1.2, 2000, 26);
assert(q_P90 == 0 && abs(y_P90 - (2.7895560764272318)) <= 2.78955607643e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_fem_wind_foundation_mr_c([], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
