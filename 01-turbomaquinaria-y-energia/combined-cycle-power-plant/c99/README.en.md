**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_combined_cycle_plant.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `combined_cycle_plant` — Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)
- **Header:** `formuladora_combined_cycle_plant.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `d49e798b5d12da4c44db8c3338164aea5ad29909656c01556eed1d522ae36932`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 873.26] MW`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- Alongside the fault-holding `formuladora_combined_cycle_plant_step` API, this static model also provides a pure stateless `formuladora_combined_cycle_plant_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Ambient atmospheric pressure |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Ambient air temperature |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Ambient relative humidity |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Steam turbine exhaust vacuum pressure |
| **`out_PE`** | `PE` | `MW` | *(output)* | Net hourly electrical power output |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_combined_cycle_plant.h"

int main(void) {
    formuladora_combined_cycle_plant_state_t st;
    int q = -1;
    formuladora_combined_cycle_plant_init(&st, 455.6);
    double y = formuladora_combined_cycle_plant_step(&st, 1012.89, 19.4, 75.53, 49.69, 1, false, &q);
    printf("y = %.9g [MW] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | `double` Output (64-bit) (`MW`) | `float` Output (32-bit) (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |


### Stateless Ultra-Lean Variant (`formuladora_combined_cycle_plant_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_combined_cycle_plant_fast(..., int *q)` for inner FEM/CFD solver loops.
