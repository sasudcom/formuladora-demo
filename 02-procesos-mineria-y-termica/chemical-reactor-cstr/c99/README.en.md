**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_chemical_reactor_cstr.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `chemical_reactor_cstr` — Chemical Processing — Continuous CSTR Molar Production Rate
- **Header:** `formuladora_chemical_reactor_cstr.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `fd001d852146d408f2fa77eac223d7e2afa6e080b656d47239f830357354e9ff`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 5.89815] mol/s`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- Alongside the fault-holding `formuladora_chemical_reactor_cstr_step` API, this static model also provides a pure stateless `formuladora_chemical_reactor_cstr_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Inlet reactant molar concentration |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Volumetric liquid feed flow rate |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Reactor internal liquid temperature |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Active liquid holdup volume in vessel |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(output)* | Net product molar generation rate |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_chemical_reactor_cstr.h"

int main(void) {
    formuladora_chemical_reactor_cstr_state_t st;
    int q = -1;
    formuladora_chemical_reactor_cstr_init(&st, 0.2433);
    double y = formuladora_chemical_reactor_cstr_step(&st, 249.312, 64.1818, 109.429, 1.0688, 1, false, &q);
    printf("y = %.9g [mol/s] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | `double` Output (64-bit) (`mol/s`) | `float` Output (32-bit) (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234068` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122798` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625737` | `0.5126257` |


### Stateless Ultra-Lean Variant (`formuladora_chemical_reactor_cstr_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_chemical_reactor_cstr_fast(..., int *q)` for inner FEM/CFD solver loops.
