% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fleet_r4_penmanshiel_full_matlab.m
% Caso: r4_penmanshiel_full | SHA-256 Expediente Flota: 9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e

fprintf('Compilando mex_formuladora_fleet_r4_penmanshiel_full.c ...\n');
mex('mex_formuladora_fleet_r4_penmanshiel_full.c');

% Verificacion determinista contra vectores producto (X x kappa):
[y_K_MIN_P10, q_K_MIN_P10] = mex_formuladora_fleet_r4_penmanshiel_full(4.8200000000000003, 10.720000000000001, -0.49331252579653856);
assert(q_K_MIN_P10 == 0 && abs(y_K_MIN_P10 - (127.43933254692259)) <= 1.27439332547e-06, 'Error en vector K_MIN_P10');
[y_K_MIN_P50, q_K_MIN_P50] = mex_formuladora_fleet_r4_penmanshiel_full(7.1600000000000001, 3.0699999999999998, -0.49331252579653856);
assert(q_K_MIN_P50 == 0 && abs(y_K_MIN_P50 - (551.97245735270167)) <= 5.51972457353e-06, 'Error en vector K_MIN_P50');
[y_K_MIN_P90, q_K_MIN_P90] = mex_formuladora_fleet_r4_penmanshiel_full(11.69, 3.3900000000000001, -0.49331252579653856);
assert(q_K_MIN_P90 == 0 && abs(y_K_MIN_P90 - (1803.9434367271426)) <= 1.80394343673e-05, 'Error en vector K_MIN_P90');
[y_K_MED_P10, q_K_MED_P10] = mex_formuladora_fleet_r4_penmanshiel_full(4.8200000000000003, 10.720000000000001, -0.48176929072114);
assert(q_K_MED_P10 == 0 && abs(y_K_MED_P10 - (132.92821172472676)) <= 1.32928211725e-06, 'Error en vector K_MED_P10');
[y_K_MED_P50, q_K_MED_P50] = mex_formuladora_fleet_r4_penmanshiel_full(7.1600000000000001, 3.0699999999999998, -0.48176929072114);
assert(q_K_MED_P50 == 0 && abs(y_K_MED_P50 - (571.63324272065029)) <= 5.71633242721e-06, 'Error en vector K_MED_P50');
[y_K_MED_P90, q_K_MED_P90] = mex_formuladora_fleet_r4_penmanshiel_full(11.69, 3.3900000000000001, -0.48176929072114);
assert(q_K_MED_P90 == 0 && abs(y_K_MED_P90 - (1820.640638686167)) <= 1.82064063869e-05, 'Error en vector K_MED_P90');
[y_K_MAX_P10, q_K_MAX_P10] = mex_formuladora_fleet_r4_penmanshiel_full(4.8200000000000003, 10.720000000000001, -0.45745356366595119);
assert(q_K_MAX_P10 == 0 && abs(y_K_MAX_P10 - (145.70627475497196)) <= 1.45706274755e-06, 'Error en vector K_MAX_P10');
[y_K_MAX_P50, q_K_MAX_P50] = mex_formuladora_fleet_r4_penmanshiel_full(7.1600000000000001, 3.0699999999999998, -0.45745356366595119);
assert(q_K_MAX_P50 == 0 && abs(y_K_MAX_P50 - (616.45441945756124)) <= 6.16454419458e-06, 'Error en vector K_MAX_P50');
[y_K_MAX_P90, q_K_MAX_P90] = mex_formuladora_fleet_r4_penmanshiel_full(11.69, 3.3900000000000001, -0.45745356366595119);
assert(q_K_MAX_P90 == 0 && abs(y_K_MAX_P90 - (1854.7874095324121)) <= 1.85478740953e-05, 'Error en vector K_MAX_P90');

% Verificacion vectorizada N x 1 (flota multi-activo en una llamada):
[y_batch, q_batch] = mex_formuladora_fleet_r4_penmanshiel_full([4.8200000000000003; 11.69], [10.720000000000001; 3.3900000000000001], [-0.49331252579653856; -0.45745356366595119]);
assert(all(q_batch == 0) && max(abs(y_batch - [127.43933254692259; 1854.7874095324121])) <= 1.85478740953e-05, 'Error en modo batch');

% Seguridad frente a entradas vacias []:
[y_emp, q_emp] = mex_formuladora_fleet_r4_penmanshiel_full([], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX de flota superada en todos los vectores X x kappa, batch y [].\n');
