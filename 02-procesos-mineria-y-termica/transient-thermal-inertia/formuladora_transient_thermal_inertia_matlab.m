% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_transient_thermal_inertia_matlab.m
% Caso: transient_thermal_inertia | SHA-256 Expediente: 49c828b27aeb4f7f3feb67a1922141f3d5debd508591b52f7e5fd682d1dc3161

fprintf('Compilando mex_formuladora_transient_thermal_inertia.c ...\n');
mex('mex_formuladora_transient_thermal_inertia.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_transient_thermal_inertia(298.64503000000002, 769.80714999999998, 198.95479, 5, true);
assert(q_P10 == 0 && abs(y_P10 - (302.54331546455347)) <= 3.02543315465e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_transient_thermal_inertia(294.31427000000002, 14694.587, 200.58369999999999, 5, true);
assert(q_P50 == 0 && abs(y_P50 - (367.45439577870036)) <= 3.67454395779e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_transient_thermal_inertia(297.68572999999998, 11519.462, 200.18789000000001, 5, true);
assert(q_P90 == 0 && abs(y_P90 - (355.14380383639434)) <= 3.55143803836e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_transient_thermal_inertia([], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
