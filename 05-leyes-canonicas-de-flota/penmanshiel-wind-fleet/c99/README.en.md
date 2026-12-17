**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Fleet Integration Guide — `formuladora_fleet_r4_penmanshiel_full.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Case:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Header:** `formuladora_fleet_r4_penmanshiel_full.h` (ISO C99, `extern "C"`, zero `malloc`)
- **Out-of-Range Policy:** `hold`
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Input & Output Ports
| C Arg | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_v_wind` | `v_wind` | `m/s` | `[3.5, 21.81]` | Nacelle anemometer horizontal wind speed |
| `in_T_amb` | `T_amb` | `degC` | `[-2.99, 28.24]` | External ambient air temperature at nacelle |
| **`out_P_act`** | `P_act` | `kW` | *(output)* | Active electrical power output at turbine terminals |

## 2. Per-Asset Latent Parameters (`formuladora_fleet_r4_penmanshiel_full_asset_params_t`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 3. Minimal Usage & Build Example
```c
#include <stdio.h>
#include "formuladora_fleet_r4_penmanshiel_full.h"

int main(void) {
    formuladora_fleet_r4_penmanshiel_full_state_t st;
    formuladora_fleet_r4_penmanshiel_full_asset_params_t ap = formuladora_fleet_r4_penmanshiel_full_default_params();
    ap.c_2 = -0.48176929;
    int q = -1;
    formuladora_fleet_r4_penmanshiel_full_init(&st, 594.59003);
    double y = formuladora_fleet_r4_penmanshiel_full_step(&st, &ap, 7.16, 3.07, false, 0.0, &q);
    printf("y = %.9g [kW] (quality = %d)\n", y, q);
    return 0;
}
```
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o fleet_app
```

## 4. Quality Codes & continuous residual discrepancy monitoring (`quality_code`)
| Code | Status | Behavior |
| :---: | :--- | :--- |
| `0` | `OK` | Nominal valid evaluation. |
| `1` | `NAN_OR_INF_HOLD` | Non-finite input or `kappa_m` (`NaN`/`Inf`); holds last valid output. |
| `2` | `OUT_OF_RANGE` | Input outside validated range; holds last valid output. |
| `3` | `DOMAIN_GUARD_HOLD` | FPU/relational guard triggered or output outside `[0, 5122.74] kW`; holds last valid output. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Asset parameter `kappa_m` outside credible prior band; holds last valid output. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | *continuous residual discrepancy monitoring* monitor (`mse`, `> 2.2 * sigma`, warmup `20` scans): structural anomaly detected. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` outside historically observed fleet band yet inside authorized band; evaluates with warning. |

## 5. Deterministic Product Check Vectors (`X x kappa`)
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
