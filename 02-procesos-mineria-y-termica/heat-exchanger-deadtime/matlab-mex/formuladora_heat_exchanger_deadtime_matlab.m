% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_heat_exchanger_deadtime_matlab.m
% Caso: heat_exchanger_deadtime | SHA-256 Expediente: 4e17782752405ba8b617e5deaa8d48f6460d5e81416396a8d176c929f87b86e8

fprintf('Compilando mex_formuladora_heat_exchanger_deadtime.c ...\n');
mex('mex_formuladora_heat_exchanger_deadtime.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_heat_exchanger_deadtime(21.7502, 142.8416, 8.1503399999999999, 2.3226100000000001, 10, true);
assert(q_P10 == 0 && abs(y_P10 - (1022.7780335532771)) <= 1.02277803355e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_heat_exchanger_deadtime(24.657599999999999, 126.7457, 6.0452300000000001, 4.8925700000000001, 10, true);
assert(q_P50 == 0 && abs(y_P50 - (1595.4102360084794)) <= 1.59541023601e-05, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_heat_exchanger_deadtime(23.3933, 142.99469999999999, 6.56419, 5.6294700000000004, 10, true);
assert(q_P90 == 0 && abs(y_P90 - (2127.9378953321552)) <= 2.12793789533e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_heat_exchanger_deadtime([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
