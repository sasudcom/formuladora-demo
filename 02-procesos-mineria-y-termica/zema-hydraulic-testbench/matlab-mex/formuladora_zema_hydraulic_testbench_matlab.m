% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_zema_hydraulic_testbench_matlab.m
% Caso: zema_hydraulic_testbench | SHA-256 Expediente: 75cc9e58d6bcb861f9babe615e5a9f5669c1f13aed6079af53f70a22e60509fb

fprintf('Compilando mex_formuladora_zema_hydraulic_testbench.c ...\n');
mex('mex_formuladora_zema_hydraulic_testbench.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_zema_hydraulic_testbench(149.21097, 44.554699999999997);
assert(q_P10 == 0 && abs(y_P10 - (2338.5382199208461)) <= 2.33853821992e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_zema_hydraulic_testbench(156.25909999999999, 36.2562);
assert(q_P50 == 0 && abs(y_P50 - (2480.4636834508356)) <= 2.48046368345e-05, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_zema_hydraulic_testbench(191.48660000000001, 35.335799999999999);
assert(q_P90 == 0 && abs(y_P90 - (2953.2472824906627)) <= 2.95324728249e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_zema_hydraulic_testbench([], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
