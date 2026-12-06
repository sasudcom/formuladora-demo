**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_concrete_strength_uci165.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `concrete_strength_uci165` — Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)
- **Header:** `formuladora_concrete_strength_uci165.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `fcc860b1bd638c4b32d957db0d05580d706b2a990dee7a9d18a39915d05c816e`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 8.275e+07] MPa`, code `3`).
- Out-of-range policy: **extrapolate with warning** (`quality_code = 2` flags extrapolation while enforcing all FPU/domain and sanity guards under code `3`).
- Alongside the fault-holding `formuladora_concrete_strength_uci165_step` API, this static model also provides a pure stateless `formuladora_concrete_strength_uci165_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Age` | `Age` | `d` | `[0.5, 368.64]` | Curing age at compression test |
| `in_Cement` | `Cement` | `kg/m**3` | `[97.74, 532.26]` | Portland cement dosage |
| `in_Fly_Ash` | `Fly Ash` | `kg/m**3` | `[0, 202.101]` | Fly ash dosage |
| `in_Slag` | `Blast Furnace Slag` | `kg/m**3` | `[0, 362.994]` | Blast furnace slag dosage |
| `in_Water` | `Water` | `kg/m**3` | `[120.548, 248.252]` | Mixing water dosage |
| **`out_Strength`** | `Strength` | `MPa` | *(output)* | Uniaxial compressive strength |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_concrete_strength_uci165.h"

int main(void) {
    formuladora_concrete_strength_uci165_state_t st;
    int q = -1;
    formuladora_concrete_strength_uci165_init(&st, 32.96);
    double y = formuladora_concrete_strength_uci165_step(&st, 28, 149, 0, 236, 176, 1, false, &q);
    printf("y = %.9g [MPa] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | `double` Output (64-bit) (`MPa`) | `float` Output (32-bit) (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727525` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604846` | `37.36049` |


### Stateless Ultra-Lean Variant (`formuladora_concrete_strength_uci165_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_concrete_strength_uci165_fast(..., int *q)` for inner FEM/CFD solver loops.
