% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_mining_slurry_tms_matlab.m
% Caso: mining_slurry_tms | SHA-256 Expediente: e8b00d2e088d86d3349fcb814ae6d5ece46a7f27e2a1f363fef69b8287864c08

fprintf('Compilando mex_formuladora_mining_slurry_tms.c ...\n');
mex('mex_formuladora_mining_slurry_tms.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_mining_slurry_tms(656.13, 5.8991199999999999, 2.0033500000000002);
assert(q_P10 == 0 && abs(y_P10 - (222.37597845112251)) <= 2.22375978451e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_mining_slurry_tms(1077.472, 7.4105699999999999, 5.1924799999999998);
assert(q_P50 == 0 && abs(y_P50 - (395.42362627367044)) <= 3.95423626274e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_mining_slurry_tms(806.56799999999998, 15.24597, 3.8410299999999999);
assert(q_P90 == 0 && abs(y_P90 - (730.16574318694427)) <= 7.30165743187e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_mining_slurry_tms([], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
