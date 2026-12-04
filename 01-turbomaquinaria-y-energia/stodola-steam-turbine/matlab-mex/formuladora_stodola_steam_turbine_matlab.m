% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_stodola_steam_turbine_matlab.m
% Caso: stodola_steam_turbine | SHA-256 Expediente: 58fdc964f6a0dac7c5ade5a27f946044710d7ca57f8ff102409caf06c068325a

fprintf('Compilando mex_formuladora_stodola_steam_turbine.c ...\n');
mex('mex_formuladora_stodola_steam_turbine.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_stodola_steam_turbine(600969.46999999997, 185045.31, 8.0781037999999992, 0.00095781523000000005);
assert(q_P10 == 0 && abs(y_P10 - (1.3647439081681774)) <= 1.36474390817e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_stodola_steam_turbine(436297.42999999999, 351468.01000000001, 9.7164864000000009, 0.0041355656000000001);
assert(q_P50 == 0 && abs(y_P50 - (3.4264955811546103)) <= 3.42649558115e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_stodola_steam_turbine(1224402, 370260.47999999998, 5.7883282999999999, 0.0036845131);
assert(q_P90 == 0 && abs(y_P90 - (6.3549771509118811)) <= 6.35497715091e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_stodola_steam_turbine([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
