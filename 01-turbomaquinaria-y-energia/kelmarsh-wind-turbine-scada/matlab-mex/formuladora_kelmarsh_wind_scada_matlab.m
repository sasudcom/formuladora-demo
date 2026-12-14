% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_kelmarsh_wind_scada_matlab.m
% Caso: kelmarsh_wind_scada | SHA-256 Expediente: 68e7b435dfe88bb8773f58e108051afebf42c41c7b019a5050acf172e6bfe5bb

fprintf('Compilando mex_formuladora_kelmarsh_wind_scada.c ...\n');
mex('mex_formuladora_kelmarsh_wind_scada.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_kelmarsh_wind_scada(24.261109999999999, 4.1089500000000001);
assert(q_P10 == 0 && abs(y_P10 - (113.09716141034946)) <= 1.1309716141e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_kelmarsh_wind_scada(15.039999999999999, 6.0601599999999998);
assert(q_P50 == 0 && abs(y_P50 - (453.35039337730427)) <= 4.53350393377e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_kelmarsh_wind_scada(13.567500000000001, 8.6308299999999996);
assert(q_P90 == 0 && abs(y_P90 - (1303.1069632147719)) <= 1.30310696321e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_kelmarsh_wind_scada([], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
