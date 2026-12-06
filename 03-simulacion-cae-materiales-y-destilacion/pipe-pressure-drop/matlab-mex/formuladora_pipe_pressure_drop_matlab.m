% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_pipe_pressure_drop_matlab.m
% Caso: pipe_pressure_drop | SHA-256 Expediente: e0e076a1b397c950cc660d6b7b4135e547cd24c5599c75910138b8c76ed678b5

fprintf('Compilando mex_formuladora_pipe_pressure_drop.c ...\n');
mex('mex_formuladora_pipe_pressure_drop.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_pipe_pressure_drop(0.14500255000000001, 235.07238000000001, 0.011550758, 3.7035593000000003e-05, 0.00090282182999999998, 942.44496000000004);
assert(q_P10 == 0 && abs(y_P10 - (7165.0610420693729)) <= 7.16506104207e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_pipe_pressure_drop(0.17214983, 80.546087999999997, 0.072166052999999994, 1.8515309e-05, 0.0041115600000000002, 899.96862999999996);
assert(q_P50 == 0 && abs(y_P50 - (36746.420828496448)) <= 0.000367464208285, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_pipe_pressure_drop(0.14500255000000001, 235.07238000000001, 0.052352309, 3.7035593000000003e-05, 0.0011733231, 1015.4257);
assert(q_P90 == 0 && abs(y_P90 - (135238.55449141306)) <= 0.00135238554491, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_pipe_pressure_drop([], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
