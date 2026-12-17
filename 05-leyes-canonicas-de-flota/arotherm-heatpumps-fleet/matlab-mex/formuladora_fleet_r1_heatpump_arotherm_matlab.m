% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fleet_r1_heatpump_arotherm_matlab.m
% Caso: r1_heatpump_arotherm | SHA-256 Expediente Flota: 36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de

fprintf('Compilando mex_formuladora_fleet_r1_heatpump_arotherm.c ...\n');
mex('mex_formuladora_fleet_r1_heatpump_arotherm.c');

% Verificacion determinista contra vectores producto (X x kappa):
[y_K_MIN_P10, q_K_MIN_P10] = mex_formuladora_fleet_r1_heatpump_arotherm(2823.5, 26.039999999999999, 9.3699999999999992, 5000, 0.23100534973243392);
assert(q_K_MIN_P10 == 0 && abs(y_K_MIN_P10 - (436.63304791376993)) <= 4.36633047914e-06, 'Error en vector K_MIN_P10');
[y_K_MIN_P50, q_K_MIN_P50] = mex_formuladora_fleet_r1_heatpump_arotherm(3561.4000000000001, 28.809999999999999, 10.59, 7000, 0.23100534973243392);
assert(q_K_MIN_P50 == 0 && abs(y_K_MIN_P50 - (577.26194045511443)) <= 5.77261940455e-06, 'Error en vector K_MIN_P50');
[y_K_MIN_P90, q_K_MIN_P90] = mex_formuladora_fleet_r1_heatpump_arotherm(4547.1999999999998, 31.300000000000001, 8.1199999999999992, 7000, 0.23100534973243392);
assert(q_K_MIN_P90 == 0 && abs(y_K_MIN_P90 - (872.08028298471072)) <= 8.72080282985e-06, 'Error en vector K_MIN_P90');
[y_K_MED_P10, q_K_MED_P10] = mex_formuladora_fleet_r1_heatpump_arotherm(2823.5, 26.039999999999999, 9.3699999999999992, 5000, 0.27004734101621497);
assert(q_K_MED_P10 == 0 && abs(y_K_MED_P10 - (473.22607004375442)) <= 4.73226070044e-06, 'Error en vector K_MED_P10');
[y_K_MED_P50, q_K_MED_P50] = mex_formuladora_fleet_r1_heatpump_arotherm(3561.4000000000001, 28.809999999999999, 10.59, 7000, 0.27004734101621497);
assert(q_K_MED_P50 == 0 && abs(y_K_MED_P50 - (628.01812830848587)) <= 6.28018128308e-06, 'Error en vector K_MED_P50');
[y_K_MED_P90, q_K_MED_P90] = mex_formuladora_fleet_r1_heatpump_arotherm(4547.1999999999998, 31.300000000000001, 8.1199999999999992, 7000, 0.27004734101621497);
assert(q_K_MED_P90 == 0 && abs(y_K_MED_P90 - (958.32670504920259)) <= 9.58326705049e-06, 'Error en vector K_MED_P90');
[y_K_MAX_P10, q_K_MAX_P10] = mex_formuladora_fleet_r1_heatpump_arotherm(2823.5, 26.039999999999999, 9.3699999999999992, 5000, 0.40035011723902308);
assert(q_K_MAX_P10 == 0 && abs(y_K_MAX_P10 - (595.35540354167051)) <= 5.95355403542e-06, 'Error en vector K_MAX_P10');
[y_K_MAX_P50, q_K_MAX_P50] = mex_formuladora_fleet_r1_heatpump_arotherm(3561.4000000000001, 28.809999999999999, 10.59, 7000, 0.40035011723902308);
assert(q_K_MAX_P50 == 0 && abs(y_K_MAX_P50 - (797.4170746815962)) <= 7.97417074682e-06, 'Error en vector K_MAX_P50');
[y_K_MAX_P90, q_K_MAX_P90] = mex_formuladora_fleet_r1_heatpump_arotherm(4547.1999999999998, 31.300000000000001, 8.1199999999999992, 7000, 0.40035011723902308);
assert(q_K_MAX_P90 == 0 && abs(y_K_MAX_P90 - (1246.1744265601683)) <= 1.24617442656e-05, 'Error en vector K_MAX_P90');

% Verificacion vectorizada N x 1 (flota multi-activo en una llamada):
[y_batch, q_batch] = mex_formuladora_fleet_r1_heatpump_arotherm([2823.5; 4547.1999999999998], [26.039999999999999; 31.300000000000001], [9.3699999999999992; 8.1199999999999992], [5000; 7000], [0.23100534973243392; 0.40035011723902308]);
assert(all(q_batch == 0) && max(abs(y_batch - [436.63304791376993; 1246.1744265601683])) <= 1.24617442656e-05, 'Error en modo batch');

% Seguridad frente a entradas vacias []:
[y_emp, q_emp] = mex_formuladora_fleet_r1_heatpump_arotherm([], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX de flota superada en todos los vectores X x kappa, batch y [].\n');
