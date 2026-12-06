**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_transient_thermal_inertia.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `transient_thermal_inertia` — Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia
- **Header:** `formuladora_transient_thermal_inertia.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `d2a69325204168a5c656be0a4107eb5fb323b38918630eb6ebccbb46fe45796c`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 738.104] K`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- For compile-time safety, because this model carries causal dynamic state (`FIFO`/`ZOH`), **only** the stateful API (`formuladora_transient_thermal_inertia_init` + `formuladora_transient_thermal_inertia_step`) is emitted.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(output)* | Objetivo anónimo y |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_transient_thermal_inertia.h"

int main(void) {
    formuladora_transient_thermal_inertia_state_t st;
    int q = -1;
    formuladora_transient_thermal_inertia_init(&st, 331.57845);
    double y = formuladora_transient_thermal_inertia_step(&st, 294.31427, 14694.587, 200.5837, 5, false, &q);
    printf("y = %.9g [K] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | `double` Output (64-bit) (`K`) | `float` Output (32-bit) (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |

### Multi-Step Dynamic Commissioning Sequence (`P10 -> P90` Step, `dt = 5 s`)
| Step `k` | `reset` | Input Profile | Expected 64-bit Output (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.543315` |
| `1` | `FALSE` | `P90` | `304.623899` |
| `2` | `FALSE` | `P90` | `307.543288` |
| `3` | `FALSE` | `P90` | `310.293974` |
| `4` | `FALSE` | `P90` | `312.885707` |
