% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_gas_turbine_co_kinetics_matlab.m
% Caso: gas_turbine_co_kinetics | SHA-256 Expediente: d13be89eaca8f30a87e9a0a01f1c3bd0b29ea76e536d75958c6c153f7161b37e

fprintf('Compilando mex_formuladora_gas_turbine_co_kinetics.c ...\n');
mex('mex_formuladora_gas_turbine_co_kinetics.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_gas_turbine_co_kinetics(1019.5, 5.0381999999999998, 521.42999999999995, 169.43000000000001, 1099.9000000000001);
assert(q_P10 == 0 && abs(y_P10 - (0.71818994573111583)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_gas_turbine_co_kinetics(1016.4, 13.615, 550.15999999999997, 132.56999999999999, 1084.7);
assert(q_P50 == 0 && abs(y_P50 - (1.7358119292178567)) <= 1.73581192922e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_gas_turbine_co_kinetics(999.77999999999997, 20.719999999999999, 549.82000000000005, 103.59999999999999, 1047.3);
assert(q_P90 == 0 && abs(y_P90 - (4.9719462685020339)) <= 4.9719462685e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_gas_turbine_co_kinetics([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
