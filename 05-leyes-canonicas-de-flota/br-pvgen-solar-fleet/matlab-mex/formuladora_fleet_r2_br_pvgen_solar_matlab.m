% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fleet_r2_br_pvgen_solar_matlab.m
% Caso: r2_br_pvgen_solar | SHA-256 Expediente Flota: adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d

fprintf('Compilando mex_formuladora_fleet_r2_br_pvgen_solar.c ...\n');
mex('mex_formuladora_fleet_r2_br_pvgen_solar.c');

% Verificacion determinista contra vectores producto (X x kappa):
[y_HOMOG_P10, q_HOMOG_P10] = mex_formuladora_fleet_r2_br_pvgen_solar(301.01387, 6709.7203, 1000000);
assert(q_HOMOG_P10 == 0 && abs(y_HOMOG_P10 - (387686.1339138656)) <= 0.00387686133914, 'Error en vector HOMOG_P10');
[y_HOMOG_P50, q_HOMOG_P50] = mex_formuladora_fleet_r2_br_pvgen_solar(251.74537000000001, 24874.465, 4000000);
assert(q_HOMOG_P50 == 0 && abs(y_HOMOG_P50 - (1219443.0734643594)) <= 0.0121944307346, 'Error en vector HOMOG_P50');
[y_HOMOG_P90, q_HOMOG_P90] = mex_formuladora_fleet_r2_br_pvgen_solar(961.27994999999999, 24602.308000000001, 4000000);
assert(q_HOMOG_P90 == 0 && abs(y_HOMOG_P90 - (3604433.1025399445)) <= 0.0360443310254, 'Error en vector HOMOG_P90');

% Verificacion vectorizada N x 1 (flota multi-activo en una llamada):
[y_batch, q_batch] = mex_formuladora_fleet_r2_br_pvgen_solar([301.01387; 961.27994999999999], [6709.7203; 24602.308000000001], [1000000; 4000000]);
assert(all(q_batch == 0) && max(abs(y_batch - [387686.1339138656; 3604433.1025399445])) <= 0.0360443310254, 'Error en modo batch');

% Seguridad frente a entradas vacias []:
[y_emp, q_emp] = mex_formuladora_fleet_r2_br_pvgen_solar([], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX de flota superada en todos los vectores X x kappa, batch y [].\n');
