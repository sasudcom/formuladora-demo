**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Fleet Integration Guide — `mex_formuladora_fleet_r4_penmanshiel_full.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Archivos / Files:** `mex_formuladora_fleet_r4_penmanshiel_full.c`, `formuladora_fleet_r4_penmanshiel_full_matlab.m` (`../c99/formuladora_fleet_r4_penmanshiel_full.h`)
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
```matlab
run('formuladora_fleet_r4_penmanshiel_full_matlab.m');
[y, q, shadow_ratio] = mex_formuladora_fleet_r4_penmanshiel_full(7.34, 10.04, -0.481769);
% Optional online continuous residual discrepancy monitoring:
% [y, q, shadow_ratio] = mex_formuladora_fleet_r4_penmanshiel_full(7.34, 10.04, -0.481769, y_meas_plant);
```
- Supports both scalar stepping (persistent Simulink loop state) and `N x 1` vectorized fleet evaluation (scalar `kappa_m` for one asset or per-row vector across a fleet), safely handling empty `[]` arrays.

## 2. Inputs & Output
| MEX Input | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_v_wind` | `v_wind` | `m/s` | `[3.5, 21.81]` | Nacelle anemometer horizontal wind speed |
| `in_T_amb` | `T_amb` | `degC` | `[-2.99, 28.24]` | External ambient air temperature at nacelle |
| **`out_P_act`** | `P_act` | `kW` | *(output)* | Active electrical power output at turbine terminals |

## 3. Per-Asset Latent Parameters (`kappa_<field>`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 4. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`kW`) | 32-bit Output (`kW`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_2=-0.493313` | `in_v_wind=4.82`, `in_T_amb=10.72` | `127.439333` | `127.4393` |
| **K_MIN_P50** | `c_2=-0.493313` | `in_v_wind=7.16`, `in_T_amb=3.07` | `551.972457` | `551.9724` |
| **K_MIN_P90** | `c_2=-0.493313` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1803.94344` | `1803.943` |
| **K_MED_P10** | `c_2=-0.481769` | `in_v_wind=4.82`, `in_T_amb=10.72` | `132.928212` | `132.9282` |
| **K_MED_P50** | `c_2=-0.481769` | `in_v_wind=7.16`, `in_T_amb=3.07` | `571.633243` | `571.6331` |
| **K_MED_P90** | `c_2=-0.481769` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1820.64064` | `1820.64` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
