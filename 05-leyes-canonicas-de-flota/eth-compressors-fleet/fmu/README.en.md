**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Fleet Integration Guide — `formuladora_fleet_r5_eth_exp_compressors.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Paquete / Package:** `formuladora_fleet_r5_eth_exp_compressors.fmu` + `modelDescription_r5_eth_exp_compressors.xml` (FMI 2.0 Co-Simulation, 34 C symbols)
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. CAE Co-Simulation Compatibility (`Simulink`, `ANSYS Twin Builder`, `OpenModelica`, `FMPy`)
- Universal class constants (`class_frozen.*`) are declared with `variability="fixed"`.
- Per-asset latent parameters (`asset.*`) are declared with `variability="tunable"`, enabling multi-machine instantiation from a single `.fmu`.
- Includes online monitoring inputs `shadow_enable` and `shadow_y_meas`, plus `quality_code` and `shadow_rmse_ratio` outputs.

```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fleet_r5_eth_exp_compressors.fmu", start_values={'asset.c_cl': 0.0338438}, stop_time=5.0, step_size=1.0)
print(res[-1])
```

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_p_suc` | `p_suc` | `bar` | `[0.4726, 45.2266]` | Compressor suction pressure |
| `in_p_dis` | `p_dis` | `bar` | `[2.1003, 95.1423]` | Compressor discharge pressure |
| `in_T_suc` | `T_suc` | `degC` | `[3.45, 102.09]` | Suction gas temperature at compressor inlet |
| **`out_eta_vol`** | `eta_vol` | `1` | *(output)* | Measured compressor volumetric efficiency |

## 3. Tunable `asset.*` Parameters (`kappa_m`)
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
