% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_kelmarsh_wind_scada_matlab.m
% Caso: kelmarsh_wind_scada | SHA-256 Expediente: ccc113ab043311e77d404a92410eb43750772e9bc42d42bfe32f31aef757cbad

fprintf('Compilando mex_formuladora_kelmarsh_wind_scada.c ...\n');
mex('mex_formuladora_kelmarsh_wind_scada.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_kelmarsh_wind_scada(24.261109999999999, 4.1089500000000001);
assert(q_P10 == 0 && abs(y_P10 - (112.1449223963928)) <= 1.12144922396e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_kelmarsh_wind_scada(15.039999999999999, 6.0601599999999998);
assert(q_P50 == 0 && abs(y_P50 - (454.83853118855347)) <= 4.54838531189e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_kelmarsh_wind_scada(13.567500000000001, 8.6308299999999996);
assert(q_P90 == 0 && abs(y_P90 - (1291.0736221976672)) <= 1.2910736222e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_kelmarsh_wind_scada([], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
