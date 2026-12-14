% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fem_wind_foundation_mrc_matlab.m
% Caso: fem_wind_foundation_mrc | SHA-256 Expediente: 7f3142f84da2f63961e396dcfbe84bf07b653232aef146d1d41f5553cc7c31f9

fprintf('Compilando mex_formuladora_fem_wind_foundation_mrc.c ...\n');
mex('mex_formuladora_fem_wind_foundation_mrc.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_fem_wind_foundation_mrc(23, 37000, 25, 1.2, 2000, 0);
assert(q_P10 == 0 && abs(y_P10 - (0.087211937342535364)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_fem_wind_foundation_mrc(20, 30000, 75, 1.6000000000000001, 2000, 18);
assert(q_P50 == 0 && abs(y_P50 - (1.68454711197936)) <= 1.68454711198e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_fem_wind_foundation_mrc(23, 37000, 25, 1.2, 2000, 26);
assert(q_P90 == 0 && abs(y_P90 - (2.7741542479671026)) <= 2.77415424797e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_fem_wind_foundation_mrc([], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
