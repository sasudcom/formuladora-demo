% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_centrifugal_pump_power_matlab.m
% Caso: centrifugal_pump_power | SHA-256 Expediente: a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa

fprintf('Compilando mex_formuladora_centrifugal_pump_power.c ...\n');
mex('mex_formuladora_centrifugal_pump_power.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_centrifugal_pump_power(0.28975801000000001, 0.048114867999999998, 37430.790000000001, 0.0020111979, 27.160059, 855.70277999999996);
assert(q_P10 == 0 && abs(y_P10 - (2251.9844672675731)) <= 2.25198446727e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_centrifugal_pump_power(0.27515806999999998, 0.094909043999999998, 142982.17999999999, 0.0038454818999999999, 53.736722999999998, 945.28458999999998);
assert(q_P50 == 0 && abs(y_P50 - (17270.740922439101)) <= 0.000172707409224, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_centrifugal_pump_power(0.36200591999999998, 0.29776629999999998, 281216.71000000002, 0.0016534576000000001, 56.312182, 1026.9829999999999);
assert(q_P90 == 0 && abs(y_P90 - (115253.22516799401)) <= 0.00115253225168, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_centrifugal_pump_power([], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
