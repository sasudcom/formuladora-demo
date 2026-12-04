% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_mining_slurry_tms_matlab.m
% Caso: mining_slurry_tms | SHA-256 Expediente: ed5a3071f0a74f52f43ca274dd6453d02f74ed0fabb08f1909b330d66ff85e73

fprintf('Compilando mex_formuladora_mining_slurry_tms.c ...\n');
mex('mex_formuladora_mining_slurry_tms.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_mining_slurry_tms(656.13, 5.8991199999999999, 2.0033500000000002);
assert(q_P10 == 0 && abs(y_P10 - (222.3759784411003)) <= 2.22375978441e-06, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_mining_slurry_tms(1077.472, 7.4105699999999999, 5.1924799999999998);
assert(q_P50 == 0 && abs(y_P50 - (395.42357256097443)) <= 3.95423572561e-06, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_mining_slurry_tms(806.56799999999998, 15.24597, 3.8410299999999999);
assert(q_P90 == 0 && abs(y_P90 - (730.16576323038169)) <= 7.3016576323e-06, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_mining_slurry_tms([], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
