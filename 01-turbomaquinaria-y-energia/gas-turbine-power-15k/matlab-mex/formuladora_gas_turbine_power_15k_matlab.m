% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_gas_turbine_power_15k_matlab.m
% Caso: gas_turbine_power_15k | SHA-256 Expediente: 7f9a3f1bd366ec8e16d76f2624688a5c25e8244e0226cc7b4cde8564770bc73f

fprintf('Compilando mex_formuladora_gas_turbine_power_15k.c ...\n');
mex('mex_formuladora_gas_turbine_power_15k.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_gas_turbine_power_15k(1012.6, 15.257999999999999, 10.468, 1055.5);
assert(q_P10 == 0 && abs(y_P10 - (110.39572383087642)) <= 1.10395723831e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_gas_turbine_power_15k(1016, 27.628, 12.273999999999999, 1094);
assert(q_P50 == 0 && abs(y_P50 - (134.68442091750353)) <= 1.34684420918e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_gas_turbine_power_15k(1025.8, 13.305999999999999, 13.926, 1100);
assert(q_P90 == 0 && abs(y_P90 - (159.6617508830833)) <= 1.59661750883e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_gas_turbine_power_15k([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
