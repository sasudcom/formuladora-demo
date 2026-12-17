% SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flota)
% Script de Compilacion y Verificacion MATLAB/Simulink: formuladora_fleet_r5_eth_exp_compressors_matlab.m
% Caso: r5_eth_exp_compressors | SHA-256 Expediente Flota: d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258

fprintf('Compilando mex_formuladora_fleet_r5_eth_exp_compressors.c ...\n');
mex('mex_formuladora_fleet_r5_eth_exp_compressors.c');

% Verificacion determinista contra vectores producto (X x kappa):
[y_K_MIN_P10, q_K_MIN_P10] = mex_formuladora_fleet_r5_eth_exp_compressors(2.9958999999999998, 27.513300000000001, 13.4, 0.023774686951422055);
assert(q_K_MIN_P10 == 0 && abs(y_K_MIN_P10 - (0.60784379809961564)) <= 1e-08, 'Error en vector K_MIN_P10');
[y_K_MIN_P50, q_K_MIN_P50] = mex_formuladora_fleet_r5_eth_exp_compressors(3.0789, 16.116800000000001, 86.269999999999996, 0.023774686951422055);
assert(q_K_MIN_P50 == 0 && abs(y_K_MIN_P50 - (0.82288050300044058)) <= 1e-08, 'Error en vector K_MIN_P50');
[y_K_MIN_P90, q_K_MIN_P90] = mex_formuladora_fleet_r5_eth_exp_compressors(4.8323, 17.0989, 51.479999999999997, 0.023774686951422055);
assert(q_K_MIN_P90 == 0 && abs(y_K_MIN_P90 - (0.83339410071374842)) <= 1e-08, 'Error en vector K_MIN_P90');
[y_K_MED_P10, q_K_MED_P10] = mex_formuladora_fleet_r5_eth_exp_compressors(2.9958999999999998, 27.513300000000001, 13.4, 0.033843767216180487);
assert(q_K_MED_P10 == 0 && abs(y_K_MED_P10 - (0.52871971500213022)) <= 1e-08, 'Error en vector K_MED_P10');
[y_K_MED_P50, q_K_MED_P50] = mex_formuladora_fleet_r5_eth_exp_compressors(3.0789, 16.116800000000001, 86.269999999999996, 0.033843767216180487);
assert(q_K_MED_P50 == 0 && abs(y_K_MED_P50 - (0.78193806945083422)) <= 1e-08, 'Error en vector K_MED_P50');
[y_K_MED_P90, q_K_MED_P90] = mex_formuladora_fleet_r5_eth_exp_compressors(4.8323, 17.0989, 51.479999999999997, 0.033843767216180487);
assert(q_K_MED_P90 == 0 && abs(y_K_MED_P90 - (0.80885086004912432)) <= 1e-08, 'Error en vector K_MED_P90');
[y_K_MAX_P10, q_K_MAX_P10] = mex_formuladora_fleet_r5_eth_exp_compressors(2.9958999999999998, 27.513300000000001, 13.4, 0.037858225539920444);
assert(q_K_MAX_P10 == 0 && abs(y_K_MAX_P10 - (0.49717360297929464)) <= 1e-08, 'Error en vector K_MAX_P10');
[y_K_MAX_P50, q_K_MAX_P50] = mex_formuladora_fleet_r5_eth_exp_compressors(3.0789, 16.116800000000001, 86.269999999999996, 0.037858225539920444);
assert(q_K_MAX_P50 == 0 && abs(y_K_MAX_P50 - (0.76561466266137301)) <= 1e-08, 'Error en vector K_MAX_P50');
[y_K_MAX_P90, q_K_MAX_P90] = mex_formuladora_fleet_r5_eth_exp_compressors(4.8323, 17.0989, 51.479999999999997, 0.037858225539920444);
assert(q_K_MAX_P90 == 0 && abs(y_K_MAX_P90 - (0.79906567469088474)) <= 1e-08, 'Error en vector K_MAX_P90');

% Verificacion vectorizada N x 1 (flota multi-activo en una llamada):
[y_batch, q_batch] = mex_formuladora_fleet_r5_eth_exp_compressors([2.9958999999999998; 4.8323], [27.513300000000001; 17.0989], [13.4; 51.479999999999997], [0.023774686951422055; 0.037858225539920444]);
assert(all(q_batch == 0) && max(abs(y_batch - [0.60784379809961564; 0.79906567469088474])) <= 1e-08, 'Error en modo batch');

% Seguridad frente a entradas vacias []:
[y_emp, q_emp] = mex_formuladora_fleet_r5_eth_exp_compressors([], [], [], []);
assert(isempty(y_emp) && isempty(q_emp), 'Error en manejo de entrada vacia []');
fprintf('[OK] Verificacion MATLAB MEX de flota superada en todos los vectores X x kappa, batch y [].\n');
