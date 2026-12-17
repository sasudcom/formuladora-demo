**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Fleet Integration Guide — `mex_formuladora_fleet_r5_eth_exp_compressors.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Archivos / Files:** `mex_formuladora_fleet_r5_eth_exp_compressors.c`, `formuladora_fleet_r5_eth_exp_compressors_matlab.m` (`../c99/formuladora_fleet_r5_eth_exp_compressors.h`)
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
```matlab
run('formuladora_fleet_r5_eth_exp_compressors_matlab.m');
[y, q, shadow_ratio] = mex_formuladora_fleet_r5_eth_exp_compressors(3.0131, 15.6339, 56.725, 0.0338438);
% Optional online continuous residual discrepancy monitoring:
% [y, q, shadow_ratio] = mex_formuladora_fleet_r5_eth_exp_compressors(3.0131, 15.6339, 56.725, 0.0338438, y_meas_plant);
```
- Supports both scalar stepping (persistent Simulink loop state) and `N x 1` vectorized fleet evaluation (scalar `kappa_m` for one asset or per-row vector across a fleet), safely handling empty `[]` arrays.

## 2. Inputs & Output
| MEX Input | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_p_suc` | `p_suc` | `bar` | `[0.4726, 45.2266]` | Compressor suction pressure |
| `in_p_dis` | `p_dis` | `bar` | `[2.1003, 95.1423]` | Compressor discharge pressure |
| `in_T_suc` | `T_suc` | `degC` | `[3.45, 102.09]` | Suction gas temperature at compressor inlet |
| **`out_eta_vol`** | `eta_vol` | `1` | *(output)* | Measured compressor volumetric efficiency |

## 3. Per-Asset Latent Parameters (`kappa_<field>`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 4. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`1`) | 32-bit Output (`1`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_cl=0.0237747` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.607843798` | `0.6078438` |
| **K_MIN_P50** | `c_cl=0.0237747` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.822880503` | `0.8228805` |
| **K_MIN_P90** | `c_cl=0.0237747` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.833394101` | `0.8333942` |
| **K_MED_P10** | `c_cl=0.0338438` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.528719715` | `0.5287197` |
| **K_MED_P50** | `c_cl=0.0338438` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.781938069` | `0.7819381` |
| **K_MED_P90** | `c_cl=0.0338438` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.80885086` | `0.8088509` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
