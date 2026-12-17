**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Fleet Integration Guide — `formuladora_fleet_r4_penmanshiel_full.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Paquete / Package:** `formuladora_fleet_r4_penmanshiel_full.fmu` + `modelDescription_r4_penmanshiel_full.xml` (FMI 2.0 Co-Simulation, 34 C symbols)
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. CAE Co-Simulation Compatibility (`Simulink`, `ANSYS Twin Builder`, `OpenModelica`, `FMPy`)
- Universal class constants (`class_frozen.*`) are declared with `variability="fixed"`.
- Per-asset latent parameters (`asset.*`) are declared with `variability="tunable"`, enabling multi-machine instantiation from a single `.fmu`.
- Includes online monitoring inputs `shadow_enable` and `shadow_y_meas`, plus `quality_code` and `shadow_rmse_ratio` outputs.

```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fleet_r4_penmanshiel_full.fmu", start_values={'asset.c_2': -0.481769}, stop_time=5.0, step_size=1.0)
print(res[-1])
```

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_v_wind` | `v_wind` | `m/s` | `[3.5, 21.81]` | Nacelle anemometer horizontal wind speed |
| `in_T_amb` | `T_amb` | `degC` | `[-2.99, 28.24]` | External ambient air temperature at nacelle |
| **`out_P_act`** | `P_act` | `kW` | *(output)* | Active electrical power output at turbine terminals |

## 3. Tunable `asset.*` Parameters (`kappa_m`)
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
