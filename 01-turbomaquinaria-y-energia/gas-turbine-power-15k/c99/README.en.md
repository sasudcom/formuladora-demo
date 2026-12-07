**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_gas_turbine_power_15k.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_power_15k` — Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)
- **Header:** `formuladora_gas_turbine_power_15k.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `d4d12c733413997be08933a2baa3dc356e621194257ccd1a0124299494aadb82`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 546.81] MWh`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- Alongside the fault-holding `formuladora_gas_turbine_power_15k_step` API, this static model also provides a pure stateless `formuladora_gas_turbine_power_15k_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Ambient atmospheric pressure |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Ambient air temperature |
| `in_CDP` | `CDP` | `bar` | `[9.82334, 15.1331]` | Compressor discharge pressure |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Turbine inlet temperature |
| **`out_TEY`** | `TEY` | `MWh` | *(output)* | Hourly electrical energy output |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_gas_turbine_power_15k.h"

int main(void) {
    formuladora_gas_turbine_power_15k_state_t st;
    int q = -1;
    formuladora_gas_turbine_power_15k_init(&st, 133.77);
    double y = formuladora_gas_turbine_power_15k_step(&st, 1016, 27.628, 12.274, 1094, 3600, false, &q);
    printf("y = %.9g [MWh] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | `double` Output (64-bit) (`MWh`) | `float` Output (32-bit) (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.730753` | `110.7308` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.754867` | `134.7549` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.215091` | `159.2151` |


### Stateless Ultra-Lean Variant (`formuladora_gas_turbine_power_15k_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_gas_turbine_power_15k_fast(..., int *q)` for inner FEM/CFD solver loops.
