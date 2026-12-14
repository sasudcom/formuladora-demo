% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_concrete_strength_uci165_matlab.m
% Caso: concrete_strength_uci165 | SHA-256 Expediente: aec8bf8755088445bbb8dc8dcc7b12e2004081da32e33db37a1bf5b56789f9c2

fprintf('Compilando mex_formuladora_concrete_strength_uci165.c ...\n');
mex('mex_formuladora_concrete_strength_uci165.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_concrete_strength_uci165(3, 212.5, 100.40000000000001, 0, 159.30000000000001);
assert(q_P10 == 0 && abs(y_P10 - (14.174460772843769)) <= 1.41744607728e-07, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_concrete_strength_uci165(28, 149, 0, 236, 176);
assert(q_P50 == 0 && abs(y_P50 - (34.844662465842539)) <= 3.48446624658e-07, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_concrete_strength_uci165(90, 380, 0, 0, 228);
assert(q_P90 == 0 && abs(y_P90 - (38.148733165172416)) <= 3.81487331652e-07, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_concrete_strength_uci165([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
