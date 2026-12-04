% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_electric_motor_thermal_matlab.m
% Caso: electric_motor_thermal | SHA-256 Expediente: c2a4d7635b15fc8dfa5414bb10f4fc11ece4a4a0f19b9e28d38cc16f1d4d4ff2

fprintf('Compilando mex_formuladora_electric_motor_thermal.c ...\n');
mex('mex_formuladora_electric_motor_thermal.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_electric_motor_thermal(24.261896, 17.866620000000001, 58.498176999999998, 100.94495000000001, 0.21659079000000001, 278.55968999999999, 0.0038510205999999999, 3.6845775999999999, 4.9247984999999996);
assert(q_P10 == 0 && abs(y_P10 - (301.70618026557668)) <= 3.01706180266e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_electric_motor_thermal(18.562168, 15.859757, 51.179721999999998, 114.26309999999999, 0.16297017, 309.00745999999998, 0.0039378816000000001, 1.4011416999999999, 2.5833301999999998);
assert(q_P50 == 0 && abs(y_P50 - (328.27292095370871)) <= 3.28272920954e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_electric_motor_thermal(27.612894000000001, 20.201854000000001, 87.203565999999995, 219.19887, 0.29798275000000002, 312.54181999999997, 0.0037786119000000002, 5.4243494999999999, 5.0691034999999998);
assert(q_P90 == 0 && abs(y_P90 - (374.81987053754511)) <= 3.74819870538e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_electric_motor_thermal([], [], [], [], [], [], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
