**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Fleet Integration Guide — `formuladora_fleet_r2_br_pvgen_solar.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Header:** `formuladora_fleet_r2_br_pvgen_solar.h` (ISO C99, `extern "C"`, zero `malloc`)
- **Out-of-Range Policy:** `hold`
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Input & Output Ports
| C Arg | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_poa` | `G_poa` | `W/m**2` | `[80.0734, 1384.43]` | Plane-of-array solar irradiance |
| `in_A_array` | `A_array` | `m2` | `[6150.58, 31040.8]` | Total active PV module area of the plant |
| `in_P_nom` | `P_nom` | `W` | `[1e+06, 5e+06]` | Nameplate installed active AC power capacity of the plant |
| **`out_P_ac`** | `P_ac` | `W` | *(output)* | Total plant active AC power output |

## 2. Per-Asset Latent Parameters (`formuladora_fleet_r2_br_pvgen_solar_asset_params_t`)
*Universal homogeneous law (`p_s = 0`): no per-asset latent parameters; all units share frozen universal class constants.*

## 3. Minimal Usage & Build Example
```c
#include <stdio.h>
#include "formuladora_fleet_r2_br_pvgen_solar.h"

int main(void) {
    formuladora_fleet_r2_br_pvgen_solar_state_t st;
    formuladora_fleet_r2_br_pvgen_solar_asset_params_t ap = formuladora_fleet_r2_br_pvgen_solar_default_params();
    /* Homogeneous law (p_s = 0) */
    int q = -1;
    formuladora_fleet_r2_br_pvgen_solar_init(&st, 1379505.1);
    double y = formuladora_fleet_r2_br_pvgen_solar_step(&st, &ap, 961.27995, 24602.308, 4000000, false, 0.0, &q);
    printf("y = %.9g [W] (quality = %d)\n", y, q);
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
| `3` | `DOMAIN_GUARD_HOLD` | FPU/relational guard triggered or output outside `[0, 2.89543e+07] W`; holds last valid output. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Asset parameter `kappa_m` outside credible prior band; holds last valid output. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | *continuous residual discrepancy monitoring* monitor (`log_relative`, `> 2.2 * sigma`, warmup `20` scans): structural anomaly detected. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` outside historically observed fleet band yet inside authorized band; evaluates with warning. |

## 5. Deterministic Product Check Vectors (`X x kappa`)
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
