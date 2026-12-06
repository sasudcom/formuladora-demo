% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_kelmarsh_wind_scada_matlab.m
% Caso: kelmarsh_wind_scada | SHA-256 Expediente: bf9690737b95c2c60a21fc0ca7340a96ae9c662f7f949e0c9c71c789bf112b58

fprintf('Compilando mex_formuladora_kelmarsh_wind_scada.c ...\n');
mex('mex_formuladora_kelmarsh_wind_scada.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_kelmarsh_wind_scada(24.261109999999999, 4.1089500000000001);
assert(q_P10 == 0 && abs(y_P10 - (139.01575722105073)) <= 1.39015757221e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_kelmarsh_wind_scada(15.039999999999999, 6.0601599999999998);
assert(q_P50 == 0 && abs(y_P50 - (458.70291557968346)) <= 4.5870291558e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_kelmarsh_wind_scada(13.567500000000001, 8.6308299999999996);
assert(q_P90 == 0 && abs(y_P90 - (1296.2633453561625)) <= 1.29626334536e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_kelmarsh_wind_scada([], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
