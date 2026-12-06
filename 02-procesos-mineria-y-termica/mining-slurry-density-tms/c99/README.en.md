**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_mining_slurry_tms.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `mining_slurry_tms` — Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)
- **Header:** `formuladora_mining_slurry_tms.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `f345828231bca4052594ed63c864a56c9d98b26c18232faed864a631bb9db343`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 6408.56] t/h`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- Alongside the fault-holding `formuladora_mining_slurry_tms_step` API, this static model also provides a pure stateless `formuladora_mining_slurry_tms_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Volumetric slurry flow rate |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Water-compensated vertical loop differential pressure |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Horizontal straight-pipe frictional pressure drop |
| **`out_TMS`** | `TMS` | `t/h` | *(output)* | Dry solids mass tonnage rate |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_mining_slurry_tms.h"

int main(void) {
    formuladora_mining_slurry_tms_state_t st;
    int q = -1;
    formuladora_mining_slurry_tms_init(&st, 398.32575);
    double y = formuladora_mining_slurry_tms_step(&st, 1077.472, 7.41057, 5.19248, 1, false, &q);
    printf("y = %.9g [t/h] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | `double` Output (64-bit) (`t/h`) | `float` Output (32-bit) (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |


### Stateless Ultra-Lean Variant (`formuladora_mining_slurry_tms_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_mining_slurry_tms_fast(..., int *q)` for inner FEM/CFD solver loops.
