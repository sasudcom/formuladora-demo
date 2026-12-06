% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_zema_hydraulic_testbench_matlab.m
% Caso: zema_hydraulic_testbench | SHA-256 Expediente: 87321ea68afee7145b5ef9b170b1b020cfefe7cf11d3b18b5d661c2158f5d956

fprintf('Compilando mex_formuladora_zema_hydraulic_testbench.c ...\n');
mex('mex_formuladora_zema_hydraulic_testbench.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_zema_hydraulic_testbench(149.21097, 9.7197499999999994);
assert(q_P10 == 0 && abs(y_P10 - (2339.3802375888263)) <= 2.33938023759e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_zema_hydraulic_testbench(156.25909999999999, 10.17257);
assert(q_P50 == 0 && abs(y_P50 - (2483.8524551752262)) <= 2.48385245518e-05, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_zema_hydraulic_testbench(191.48660000000001, 10.165469999999999);
assert(q_P90 == 0 && abs(y_P90 - (2950.7357368055127)) <= 2.95073573681e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_zema_hydraulic_testbench([], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
