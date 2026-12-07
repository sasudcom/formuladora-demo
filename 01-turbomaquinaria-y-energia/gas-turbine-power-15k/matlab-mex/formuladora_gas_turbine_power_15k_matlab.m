% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_gas_turbine_power_15k_matlab.m
% Caso: gas_turbine_power_15k | SHA-256 Expediente: d4d12c733413997be08933a2baa3dc356e621194257ccd1a0124299494aadb82

fprintf('Compilando mex_formuladora_gas_turbine_power_15k.c ...\n');
mex('mex_formuladora_gas_turbine_power_15k.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_gas_turbine_power_15k(1012.6, 15.257999999999999, 10.468, 1055.5);
assert(q_P10 == 0 && abs(y_P10 - (110.73075329923405)) <= 1.10730753299e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_gas_turbine_power_15k(1016, 27.628, 12.273999999999999, 1094);
assert(q_P50 == 0 && abs(y_P50 - (134.75486665405839)) <= 1.34754866654e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_gas_turbine_power_15k(1025.8, 13.305999999999999, 13.926, 1100);
assert(q_P90 == 0 && abs(y_P90 - (159.21509050908111)) <= 1.59215090509e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_gas_turbine_power_15k([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
