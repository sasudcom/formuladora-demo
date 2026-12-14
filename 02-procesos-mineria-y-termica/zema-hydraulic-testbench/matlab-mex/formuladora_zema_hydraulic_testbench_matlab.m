% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_zema_hydraulic_testbench_matlab.m
% Caso: zema_hydraulic_testbench | SHA-256 Expediente: 980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80

fprintf('Compilando mex_formuladora_zema_hydraulic_testbench.c ...\n');
mex('mex_formuladora_zema_hydraulic_testbench.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_zema_hydraulic_testbench(149.21097, 7.8287300000000002, 44.554699999999997);
assert(q_P10 == 0 && abs(y_P10 - (2337.7452407621449)) <= 2.33774524076e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_zema_hydraulic_testbench(156.25909999999999, 7.83765, 36.2562);
assert(q_P50 == 0 && abs(y_P50 - (2481.0163173764295)) <= 2.48101631738e-05, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_zema_hydraulic_testbench(191.48660000000001, 0.0012999999999999999, 35.335799999999999);
assert(q_P90 == 0 && abs(y_P90 - (2951.8536339781076)) <= 2.95185363398e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_zema_hydraulic_testbench([], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
