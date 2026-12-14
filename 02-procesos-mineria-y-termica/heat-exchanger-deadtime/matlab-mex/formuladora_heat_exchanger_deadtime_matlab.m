% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_heat_exchanger_deadtime_matlab.m
% Caso: heat_exchanger_deadtime | SHA-256 Expediente: 6bc053c8bd618c30bb739f42fe8d2672bca44d69403e39cac288d48e15792f81

fprintf('Compilando mex_formuladora_heat_exchanger_deadtime.c ...\n');
mex('mex_formuladora_heat_exchanger_deadtime.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_heat_exchanger_deadtime(21.7502, 142.8416, 8.1503399999999999, 2.3226100000000001, 10, true);
assert(q_P10 == 0 && abs(y_P10 - (1026.5214954122173)) <= 1.02652149541e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_heat_exchanger_deadtime(24.657599999999999, 126.7457, 6.0452300000000001, 4.8925700000000001, 10, true);
assert(q_P50 == 0 && abs(y_P50 - (1596.7056757218663)) <= 1.59670567572e-05, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_heat_exchanger_deadtime(23.3933, 142.99469999999999, 6.56419, 5.6294700000000004, 10, true);
assert(q_P90 == 0 && abs(y_P90 - (2128.0457641906569)) <= 2.12804576419e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_heat_exchanger_deadtime([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
