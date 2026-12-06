% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_concrete_strength_uci165_matlab.m
% Caso: concrete_strength_uci165 | SHA-256 Expediente: fcc860b1bd638c4b32d957db0d05580d706b2a990dee7a9d18a39915d05c816e

fprintf('Compilando mex_formuladora_concrete_strength_uci165.c ...\n');
mex('mex_formuladora_concrete_strength_uci165.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_concrete_strength_uci165(3, 212.5, 100.40000000000001, 0, 159.30000000000001);
assert(q_P10 == 0 && abs(y_P10 - (12.472752492721174)) <= 1.24727524927e-07, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_concrete_strength_uci165(28, 149, 0, 236, 176);
assert(q_P50 == 0 && abs(y_P50 - (34.851628114137654)) <= 3.48516281141e-07, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_concrete_strength_uci165(90, 380, 0, 0, 228);
assert(q_P90 == 0 && abs(y_P90 - (37.360484550362777)) <= 3.73604845504e-07, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_concrete_strength_uci165([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
