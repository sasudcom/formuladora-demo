**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_zema_hydraulic_testbench.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `zema_hydraulic_testbench` — ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation
- **Header:** `formuladora_zema_hydraulic_testbench.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 6944.41] W`, code `3`).
- Out-of-range policy: **strict hold** (`quality_code = 2` holds `last_valid_out`).
- Alongside the fault-holding `formuladora_zema_hydraulic_testbench_step` API, this static model also provides a pure stateless `formuladora_zema_hydraulic_testbench_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Primary hydraulic pump discharge pressure (PS1) |
| `in_Q_work` | `Q_work` | `L/min` | `[0, 8.03066]` | Working-line volumetric oil flow rate (FS1) |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Hydraulic oil tank temperature (TS1) |
| **`out_P_elec`** | `P_elec` | `W` | *(output)* | Active electrical power of main pump drive motor (EPS1) |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_zema_hydraulic_testbench.h"

int main(void) {
    formuladora_zema_hydraulic_testbench_state_t st;
    int q = -1;
    formuladora_zema_hydraulic_testbench_init(&st, 2477.497);
    double y = formuladora_zema_hydraulic_testbench_step(&st, 156.2591, 7.83765, 36.2562, 1, false, &q);
    printf("y = %.9g [W] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_P_pump` [bar], `in_Q_work` [L/min], `in_T_oil` [degC]) | `double` Output (64-bit) (`W`) | `float` Output (32-bit) (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_work=7.82873`, `in_T_oil=44.5547` | `2337.74524` | `2337.746` |
| **P50** | `in_P_pump=156.2591`, `in_Q_work=7.83765`, `in_T_oil=36.2562` | `2481.01632` | `2481.017` |
| **P90** | `in_P_pump=191.4866`, `in_Q_work=0.0013`, `in_T_oil=35.3358` | `2951.85363` | `2951.854` |


### Stateless Ultra-Lean Variant (`formuladora_zema_hydraulic_testbench_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_zema_hydraulic_testbench_fast(..., int *q)` for inner FEM/CFD solver loops.
