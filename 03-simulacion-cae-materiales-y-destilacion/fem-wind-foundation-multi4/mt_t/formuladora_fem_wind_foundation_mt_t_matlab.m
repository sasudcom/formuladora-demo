% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fem_wind_foundation_mt_t_matlab.m
% Caso: fem_wind_foundation_mt_t | SHA-256 Expediente: a770bfe26fa742873bd5581147cadf5d18d08539a7116b88804d52c24829f244

fprintf('Compilando mex_formuladora_fem_wind_foundation_mt_t.c ...\n');
mex('mex_formuladora_fem_wind_foundation_mt_t.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_fem_wind_foundation_mt_t(20, 1.2, 2, 2000, 26);
assert(q_P10 == 0 && abs(y_P10 - (-1.0014141528988725)) <= 1.0014141529e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_fem_wind_foundation_mt_t(17, 1.6000000000000001, 1, 2000, 18);
assert(q_P50 == 0 && abs(y_P50 - (-0.58414372908782586)) <= 1e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_fem_wind_foundation_mt_t(19.528189999999999, 0.87827, 1.37375, 2071.3076999999998, 0);
assert(q_P90 == 0 && abs(y_P90 - (0.044175560306547665)) <= 1e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_fem_wind_foundation_mt_t([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
