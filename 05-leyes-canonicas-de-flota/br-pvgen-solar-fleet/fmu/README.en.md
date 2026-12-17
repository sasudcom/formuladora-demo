**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Fleet Integration Guide — `formuladora_fleet_r2_br_pvgen_solar.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Paquete / Package:** `formuladora_fleet_r2_br_pvgen_solar.fmu` + `modelDescription_r2_br_pvgen_solar.xml` (FMI 2.0 Co-Simulation, 34 C symbols)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. CAE Co-Simulation Compatibility (`Simulink`, `ANSYS Twin Builder`, `OpenModelica`, `FMPy`)
- Universal class constants (`class_frozen.*`) are declared with `variability="fixed"`.
- Per-asset latent parameters (`asset.*`) are declared with `variability="tunable"`, enabling multi-machine instantiation from a single `.fmu`.
- Includes online monitoring inputs `shadow_enable` and `shadow_y_meas`, plus `quality_code` and `shadow_rmse_ratio` outputs.

```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fleet_r2_br_pvgen_solar.fmu", start_values={}, stop_time=5.0, step_size=1.0)
print(res[-1])
```

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_poa` | `G_poa` | `W/m**2` | `[80.0734, 1384.43]` | Plane-of-array solar irradiance |
| `in_A_array` | `A_array` | `m2` | `[6150.58, 31040.8]` | Total active PV module area of the plant |
| `in_P_nom` | `P_nom` | `W` | `[1e+06, 5e+06]` | Nameplate installed active AC power capacity of the plant |
| **`out_P_ac`** | `P_ac` | `W` | *(output)* | Total plant active AC power output |

## 3. Tunable `asset.*` Parameters (`kappa_m`)
*Universal homogeneous law (`p_s = 0`): no per-asset latent parameters; all units share frozen universal class constants.*

## 4. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`W`) | 32-bit Output (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
