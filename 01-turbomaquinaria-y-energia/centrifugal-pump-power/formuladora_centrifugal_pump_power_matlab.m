% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_centrifugal_pump_power_matlab.m
% Caso: centrifugal_pump_power | SHA-256 Expediente: f6c482abb0133ab7a3bfaaea71d988f8d40307688a3f414d5995d749be0405fa

fprintf('Compilando mex_formuladora_centrifugal_pump_power.c ...\n');
mex('mex_formuladora_centrifugal_pump_power.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_centrifugal_pump_power(0.28975801000000001, 0.048114867999999998, 37430.790000000001, 27.160059);
assert(q_P10 == 0 && abs(y_P10 - (2228.4376330751165)) <= 2.22843763308e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_centrifugal_pump_power(0.27515806999999998, 0.094909043999999998, 142982.17999999999, 53.736722999999998);
assert(q_P50 == 0 && abs(y_P50 - (16982.475504627902)) <= 0.000169824755046, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_centrifugal_pump_power(0.36200591999999998, 0.29776629999999998, 281216.71000000002, 56.312182);
assert(q_P90 == 0 && abs(y_P90 - (117242.54397759346)) <= 0.00117242543978, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_centrifugal_pump_power([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
