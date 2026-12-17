**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Fleet Integration Guide — `formuladora_fleet_r1_heatpump_arotherm.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Case:** `r1_heatpump_arotherm` — Flota de bombas de calor aire-agua R290 en operación (15 unidades)
- **Header:** `formuladora_fleet_r1_heatpump_arotherm.h` (ISO C99, `extern "C"`, zero `malloc`)
- **Out-of-Range Policy:** `hold`
- **SHA-256:** `36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de`

---

## 1. Input & Output Ports
| C Arg | Variable | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_heat` | `Q_heat` | `W` | `[560.9, 7279]` | Mean thermal heating power delivered to hydronic circuit |
| `in_T_flow` | `T_flow` | `degC` | `[17.3, 54.18]` | Mean supply water flow temperature |
| `in_T_outside` | `T_outside` | `degC` | `[-8.48, 19.18]` | Mean outdoor ambient air temperature |
| `in_P_nom` | `P_nom` | `W` | `[5000, 10000]` | Nameplate rated thermal capacity of the heat pump unit |
| **`out_P_elec`** | `P_elec` | `W` | *(output)* | Mean electrical power consumed by the heat pump unit |

## 2. Per-Asset Latent Parameters (`formuladora_fleet_r1_heatpump_arotherm_asset_params_t`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_comp` | `c_comp` | `1` | `[0.231005, 0.40035]` | `[0.183531, 0.40035]` | `0.270047` |

## 3. Minimal Usage & Build Example
```c
#include <stdio.h>
#include "formuladora_fleet_r1_heatpump_arotherm.h"

int main(void) {
    formuladora_fleet_r1_heatpump_arotherm_state_t st;
    formuladora_fleet_r1_heatpump_arotherm_asset_params_t ap = formuladora_fleet_r1_heatpump_arotherm_default_params();
    ap.c_comp = 0.27004734;
    int q = -1;
    formuladora_fleet_r1_heatpump_arotherm_init(&st, 596.15);
    double y = formuladora_fleet_r1_heatpump_arotherm_step(&st, &ap, 3561.4, 28.81, 10.59, 7000, false, 0.0, &q);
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
| `3` | `DOMAIN_GUARD_HOLD` | FPU/relational guard triggered or output outside `[0, 8120.42] W`; holds last valid output. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Asset parameter `kappa_m` outside credible prior band; holds last valid output. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | *continuous residual discrepancy monitoring* monitor (`mse`, `> 2.2 * sigma`, warmup `20` scans): structural anomaly detected. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` outside historically observed fleet band yet inside authorized band; evaluates with warning. |

## 5. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`W`) | 32-bit Output (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_comp=0.231005` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `436.633048` | `436.6331` |
| **K_MIN_P50** | `c_comp=0.231005` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `577.26194` | `577.2621` |
| **K_MIN_P90** | `c_comp=0.231005` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `872.080283` | `872.0811` |
| **K_MED_P10** | `c_comp=0.270047` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `473.22607` | `473.2261` |
| **K_MED_P50** | `c_comp=0.270047` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `628.018128` | `628.0183` |
| **K_MED_P90** | `c_comp=0.270047` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `958.326705` | `958.3276` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
