**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_stodola_steam_turbine.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `stodola_steam_turbine` — Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)
- **Header:** `formuladora_stodola_steam_turbine.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `4873be0d6c73f2f1af99db3e055f5686e4dbe28d29e3b6bc167b91bf3db386d2`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 69.8608] kg/s`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- Alongside the fault-holding `formuladora_stodola_steam_turbine_step` API, this static model also provides a pure stateless `formuladora_stodola_steam_turbine_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `Pa` | `[390042, 1.6048e+06]` | Canal anónimo x1 |
| `in_x2` | `x2` | `Pa` | `[43859.5, 1.26563e+06]` | Canal anónimo x2 |
| `in_x3` | `x3` | `kg/m3` | `[3.4013, 14.1031]` | Canal anónimo x3 |
| `in_x4` | `x4` | `m2` | `[0.000765893, 0.00452802]` | Canal anónimo x4 |
| **`out_y`** | `y` | `kg/s` | *(output)* | Objetivo anónimo y |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_stodola_steam_turbine.h"

int main(void) {
    formuladora_stodola_steam_turbine_state_t st;
    int q = -1;
    formuladora_stodola_steam_turbine_init(&st, 3.4436868);
    double y = formuladora_stodola_steam_turbine_step(&st, 436297.43, 351468.01, 9.7164864, 0.0041355656, 1, false, &q);
    printf("y = %.9g [kg/s] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | `double` Output (64-bit) (`kg/s`) | `float` Output (32-bit) (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |


### Stateless Ultra-Lean Variant (`formuladora_stodola_steam_turbine_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_stodola_steam_turbine_fast(..., int *q)` for inner FEM/CFD solver loops.
