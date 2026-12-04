% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_heat_exchanger_deadtime_matlab.m
% Caso: heat_exchanger_deadtime | SHA-256 Expediente: 26ce1db97af5c203168eb59dcd48a2acad762a289ee9751c2d3c39075716f1f2

fprintf('Compilando mex_formuladora_heat_exchanger_deadtime.c ...\n');
mex('mex_formuladora_heat_exchanger_deadtime.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_heat_exchanger_deadtime(21.7502, 142.8416, 8.1503399999999999, 2.3226100000000001, 10, true);
assert(q_P10 == 0 && abs(y_P10 - (1032.2478409645719)) <= 1.03224784096e-05, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_heat_exchanger_deadtime(24.657599999999999, 126.7457, 6.0452300000000001, 4.8925700000000001, 10, true);
assert(q_P50 == 0 && abs(y_P50 - (1597.5657203254173)) <= 1.59756572033e-05, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_heat_exchanger_deadtime(23.3933, 142.99469999999999, 6.56419, 5.6294700000000004, 10, true);
assert(q_P90 == 0 && abs(y_P90 - (2132.9584470628306)) <= 2.13295844706e-05, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_heat_exchanger_deadtime([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
