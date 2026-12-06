% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_gas_turbine_co_kinetics_matlab.m
% Caso: gas_turbine_co_kinetics | SHA-256 Expediente: b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef

fprintf('Compilando mex_formuladora_gas_turbine_co_kinetics.c ...\n');
mex('mex_formuladora_gas_turbine_co_kinetics.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_gas_turbine_co_kinetics(59.612000000000002, 1099.9000000000001);
assert(q_P10 == 0 && abs(y_P10 - (0.84494471897045464)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_gas_turbine_co_kinetics(95.713999999999999, 1084.7);
assert(q_P50 == 0 && abs(y_P50 - (1.9794954223545853)) <= 1.97949542235e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_gas_turbine_co_kinetics(62.786999999999999, 1047.3);
assert(q_P90 == 0 && abs(y_P90 - (4.9930162149995034)) <= 4.993016215e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_gas_turbine_co_kinetics([], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
