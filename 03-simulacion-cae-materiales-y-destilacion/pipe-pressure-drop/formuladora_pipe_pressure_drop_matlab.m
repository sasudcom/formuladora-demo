% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_pipe_pressure_drop_matlab.m
% Caso: pipe_pressure_drop | SHA-256 Expediente: 3d481a37b3e0a3ebe9572bd660b37364b563279f10301409c5302f4d5ba33cf2

fprintf('Compilando mex_formuladora_pipe_pressure_drop.c ...\n');
mex('mex_formuladora_pipe_pressure_drop.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_pipe_pressure_drop(0.14500255000000001, 235.07238000000001, 0.011550758, 3.7035593000000003e-05, 0.00090282182999999998, 942.44496000000004);
assert(q_P10 == 0 && abs(y_P10 - (6848.4606008540613)) <= 6.84846060085e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_pipe_pressure_drop(0.17214983, 80.546087999999997, 0.072166052999999994, 1.8515309e-05, 0.0041115600000000002, 899.96862999999996);
assert(q_P50 == 0 && abs(y_P50 - (36543.649101700757)) <= 0.000365436491017, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_pipe_pressure_drop(0.14500255000000001, 235.07238000000001, 0.052352309, 3.7035593000000003e-05, 0.0011733231, 1015.4257);
assert(q_P90 == 0 && abs(y_P90 - (145908.07655708835)) <= 0.00145908076557, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_pipe_pressure_drop([], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
