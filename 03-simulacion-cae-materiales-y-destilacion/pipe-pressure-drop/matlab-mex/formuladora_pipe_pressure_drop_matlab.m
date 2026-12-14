% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_pipe_pressure_drop_matlab.m
% Caso: pipe_pressure_drop | SHA-256 Expediente: 276470f4bd24bf9bed33860c2ea7d92ed0389394897dfc0f029e185a4103a999

fprintf('Compilando mex_formuladora_pipe_pressure_drop.c ...\n');
mex('mex_formuladora_pipe_pressure_drop.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_pipe_pressure_drop(0.14500255000000001, 235.07238000000001, 0.011550758, 3.7035593000000003e-05, 0.00090282182999999998, 942.44496000000004);
assert(q_P10 == 0 && abs(y_P10 - (7170.720273356952)) <= 7.17072027336e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_pipe_pressure_drop(0.17214983, 80.546087999999997, 0.072166052999999994, 1.8515309e-05, 0.0041115600000000002, 899.96862999999996);
assert(q_P50 == 0 && abs(y_P50 - (36623.579728348639)) <= 0.000366235797283, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_pipe_pressure_drop(0.14500255000000001, 235.07238000000001, 0.052352309, 3.7035593000000003e-05, 0.0011733231, 1015.4257);
assert(q_P90 == 0 && abs(y_P90 - (135428.82903300118)) <= 0.00135428829033, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_pipe_pressure_drop([], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
