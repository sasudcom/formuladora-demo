**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Fleet Integration Guide — `formuladora_fleet_r5_eth_exp_compressors.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Case:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Header:** `formuladora_fleet_r5_eth_exp_compressors.h` (ISO C99, `extern "C"`, zero `malloc`)
- **Out-of-Range Policy:** `hold`
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Input & Output Ports
| C Arg | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_p_suc` | `p_suc` | `bar` | `[0.4726, 45.2266]` | Compressor suction pressure |
| `in_p_dis` | `p_dis` | `bar` | `[2.1003, 95.1423]` | Compressor discharge pressure |
| `in_T_suc` | `T_suc` | `degC` | `[3.45, 102.09]` | Suction gas temperature at compressor inlet |
| **`out_eta_vol`** | `eta_vol` | `1` | *(output)* | Measured compressor volumetric efficiency |

## 2. Per-Asset Latent Parameters (`formuladora_fleet_r5_eth_exp_compressors_asset_params_t`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 3. Minimal Usage & Build Example
```c
#include <stdio.h>
#include "formuladora_fleet_r5_eth_exp_compressors.h"

int main(void) {
    formuladora_fleet_r5_eth_exp_compressors_state_t st;
    formuladora_fleet_r5_eth_exp_compressors_asset_params_t ap = formuladora_fleet_r5_eth_exp_compressors_default_params();
    ap.c_cl = 0.033843767;
    int q = -1;
    formuladora_fleet_r5_eth_exp_compressors_init(&st, 0.774);
    double y = formuladora_fleet_r5_eth_exp_compressors_step(&st, &ap, 3.0789, 16.1168, 86.27, false, 0.0, &q);
    printf("y = %.9g [1] (quality = %d)\n", y, q);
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
| `3` | `DOMAIN_GUARD_HOLD` | FPU/relational guard triggered or output outside `[-1.4922, 2.549] 1`; holds last valid output. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Asset parameter `kappa_m` outside credible prior band; holds last valid output. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | *continuous residual discrepancy monitoring* monitor (`mse`, `> 2.2 * sigma`, warmup `20` scans): structural anomaly detected. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` outside historically observed fleet band yet inside authorized band; evaluates with warning. |

## 5. Deterministic Product Check Vectors (`X x kappa`)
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
