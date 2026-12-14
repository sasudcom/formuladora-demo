% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_gas_turbine_co_kinetics_matlab.m
% Caso: gas_turbine_co_kinetics | SHA-256 Expediente: 7ddfbb2fc5925baae3ab92bfe783f1847c3376b894e8bf873b4c871f1c24ac49

fprintf('Compilando mex_formuladora_gas_turbine_co_kinetics.c ...\n');
mex('mex_formuladora_gas_turbine_co_kinetics.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_gas_turbine_co_kinetics(1099.9000000000001);
assert(q_P10 == 0 && abs(y_P10 - (1.0654442533250141)) <= 1.06544425333e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_gas_turbine_co_kinetics(1084.7);
assert(q_P50 == 0 && abs(y_P50 - (1.7516379728805702)) <= 1.75163797288e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_gas_turbine_co_kinetics(1047.3);
assert(q_P90 == 0 && abs(y_P90 - (6.2498304117043864)) <= 6.2498304117e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_gas_turbine_co_kinetics([]);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
