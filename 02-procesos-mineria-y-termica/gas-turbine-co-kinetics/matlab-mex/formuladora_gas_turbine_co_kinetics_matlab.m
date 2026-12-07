% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_gas_turbine_co_kinetics_matlab.m
% Caso: gas_turbine_co_kinetics | SHA-256 Expediente: ca2959ab3eaf1943593cd09ff425a76a4a66dbb665826b4b629f802eefba809f

fprintf('Compilando mex_formuladora_gas_turbine_co_kinetics.c ...\n');
mex('mex_formuladora_gas_turbine_co_kinetics.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_gas_turbine_co_kinetics(59.612000000000002, 1099.9000000000001);
assert(q_P10 == 0 && abs(y_P10 - (0.93993013685780979)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_gas_turbine_co_kinetics(95.713999999999999, 1084.7);
assert(q_P50 == 0 && abs(y_P50 - (1.8852077175903588)) <= 1.88520771759e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_gas_turbine_co_kinetics(62.786999999999999, 1047.3);
assert(q_P90 == 0 && abs(y_P90 - (5.5225023189420313)) <= 5.52250231894e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_gas_turbine_co_kinetics([], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
