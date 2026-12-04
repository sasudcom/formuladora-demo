% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_gas_turbine_power_15k_matlab.m
% Caso: gas_turbine_power_15k | SHA-256 Expediente: 70d412f0ddbc944d0d1d27a23824fbefe267118948b7fd2a12231fb2cde5f21c

fprintf('Compilando mex_formuladora_gas_turbine_power_15k.c ...\n');
mex('mex_formuladora_gas_turbine_power_15k.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_gas_turbine_power_15k(1012.6, 15.257999999999999, 10.468, 1055.5);
assert(q_P10 == 0 && abs(y_P10 - (110.38147470469796)) <= 1.10381474705e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_gas_turbine_power_15k(1016, 27.628, 12.273999999999999, 1094);
assert(q_P50 == 0 && abs(y_P50 - (134.71686877141013)) <= 1.34716868771e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_gas_turbine_power_15k(1025.8, 13.305999999999999, 13.926, 1100);
assert(q_P90 == 0 && abs(y_P90 - (159.18900563367734)) <= 1.59189005634e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_gas_turbine_power_15k([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
