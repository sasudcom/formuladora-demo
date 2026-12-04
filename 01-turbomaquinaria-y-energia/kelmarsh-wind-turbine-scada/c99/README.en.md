**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_kelmarsh_wind_scada.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `kelmarsh_wind_scada` — Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve
- **Header:** `formuladora_kelmarsh_wind_scada.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `ead4c400cba0b16f50f80e5931d5b5d64dc0d887cd8fe38a7697edfc5ddac8d0`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 11012.5] kW`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- Alongside the fault-holding `formuladora_kelmarsh_wind_scada_step` API, this static model also provides a pure stateless `formuladora_kelmarsh_wind_scada_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | External ambient air temperature at nacelle |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Nacelle anemometer horizontal wind speed |
| **`out_P_act`** | `P_act` | `kW` | *(output)* | Active electrical power output at turbine terminals |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_kelmarsh_wind_scada.h"

int main(void) {
    formuladora_kelmarsh_wind_scada_state_t st;
    int q = -1;
    formuladora_kelmarsh_wind_scada_init(&st, 494.45598);
    double y = formuladora_kelmarsh_wind_scada_step(&st, 15.04, 6.06016, 600, false, &q);
    printf("y = %.9g [kW] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_amb` [degC], `in_v_wind` [m/s]) | `double` Output (64-bit) (`kW`) | `float` Output (32-bit) (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |


### Stateless Ultra-Lean Variant (`formuladora_kelmarsh_wind_scada_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_kelmarsh_wind_scada_fast(..., int *q)` for inner FEM/CFD solver loops.
