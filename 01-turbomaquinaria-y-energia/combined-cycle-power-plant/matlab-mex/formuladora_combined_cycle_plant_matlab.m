% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_combined_cycle_plant_matlab.m
% Caso: combined_cycle_plant | SHA-256 Expediente: deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9

fprintf('Compilando mex_formuladora_combined_cycle_plant.c ...\n');
mex('mex_formuladora_combined_cycle_plant.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_combined_cycle_plant(1011.73, 23.699999999999999, 73.180000000000007, 69.230000000000004);
assert(q_P10 == 0 && abs(y_P10 - (441.2950524391506)) <= 4.41295052439e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_combined_cycle_plant(1012.89, 19.399999999999999, 75.530000000000001, 49.689999999999998);
assert(q_P50 == 0 && abs(y_P50 - (454.51801707013743)) <= 4.5451801707e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_combined_cycle_plant(1016.54, 10.93, 90.560000000000002, 39.159999999999997);
assert(q_P90 == 0 && abs(y_P90 - (473.27791422422331)) <= 4.73277914224e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_combined_cycle_plant([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
