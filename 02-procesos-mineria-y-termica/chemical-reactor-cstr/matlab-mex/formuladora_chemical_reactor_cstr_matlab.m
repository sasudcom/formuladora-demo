% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_chemical_reactor_cstr_matlab.m
% Caso: chemical_reactor_cstr | SHA-256 Expediente: 875825512a55093ef1716d8b2c4bde8b4545e3360cb99783caeccc2e129d47ee

fprintf('Compilando mex_formuladora_chemical_reactor_cstr.c ...\n');
mex('mex_formuladora_chemical_reactor_cstr.c');

% Verificacion determinista contra vectores P10 / P50 / P90:
[y_P10, q_P10] = mex_formuladora_chemical_reactor_cstr(173.65799999999999, 46.073900000000002, 67.388000000000005, 0.51280000000000003);
assert(q_P10 == 0 && abs(y_P10 - (0.10667105876772554)) <= 1e-08, 'Error en vector P10');
[y_P50, q_P50] = mex_formuladora_chemical_reactor_cstr(249.31200000000001, 64.181799999999996, 109.429, 1.0688);
assert(q_P50 == 0 && abs(y_P50 - (0.24299501877667695)) <= 1e-08, 'Error en vector P50');
[y_P90, q_P90] = mex_formuladora_chemical_reactor_cstr(424.30399999999997, 81.204300000000003, 93.638000000000005, 1.1309);
assert(q_P90 == 0 && abs(y_P90 - (0.51253483663510535)) <= 1e-08, 'Error en vector P90');
[y_emp, q_emp] = mex_formuladora_chemical_reactor_cstr([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX superada en P10 / P50 / P90 y [].\n');
