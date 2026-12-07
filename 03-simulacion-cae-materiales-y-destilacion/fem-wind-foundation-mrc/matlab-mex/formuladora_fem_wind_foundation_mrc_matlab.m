% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fem_wind_foundation_mrc_matlab.m
% Caso: fem_wind_foundation_mrc | SHA-256 Expediente: d79d6a20c00b2e6d1a9969a3e286ea54ad23f2bf18292d6a6e599a7cacabaa06

fprintf('Compilando mex_formuladora_fem_wind_foundation_mrc.c ...\n');
mex('mex_formuladora_fem_wind_foundation_mrc.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_fem_wind_foundation_mrc(23, 25, 1.2, 2000, 0);
assert(q_P10 == 0 && abs(y_P10 - (0.18336995033386963)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_fem_wind_foundation_mrc(20, 75, 1.6000000000000001, 2000, 18);
assert(q_P50 == 0 && abs(y_P50 - (1.5698195927883365)) <= 1.56981959279e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_fem_wind_foundation_mrc(23, 25, 1.2, 2000, 26);
assert(q_P90 == 0 && abs(y_P90 - (2.8360953985718962)) <= 2.83609539857e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_fem_wind_foundation_mrc([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
