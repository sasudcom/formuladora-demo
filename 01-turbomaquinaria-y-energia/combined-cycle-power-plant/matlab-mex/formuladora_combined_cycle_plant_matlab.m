% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_combined_cycle_plant_matlab.m
% Caso: combined_cycle_plant | SHA-256 Expediente: 3fb81f776221713fa23ba218bcccdc2d4f03033fa7c3a930bdeb4d816f1e8ca9

fprintf('Compilando mex_formuladora_combined_cycle_plant.c ...\n');
mex('mex_formuladora_combined_cycle_plant.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_combined_cycle_plant(1011.73, 23.699999999999999, 73.180000000000007, 69.230000000000004);
assert(q_P10 == 0 && abs(y_P10 - (441.32205470442415)) <= 4.41322054704e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_combined_cycle_plant(1012.89, 19.399999999999999, 75.530000000000001, 49.689999999999998);
assert(q_P50 == 0 && abs(y_P50 - (454.54859942669179)) <= 4.54548599427e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_combined_cycle_plant(1016.54, 10.93, 90.560000000000002, 39.159999999999997);
assert(q_P90 == 0 && abs(y_P90 - (473.3046475879998)) <= 4.73304647588e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_combined_cycle_plant([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
