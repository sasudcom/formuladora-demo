**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_pipe_pressure_drop.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `pipe_pressure_drop` — Industrial Piping — Frictional Pressure Drop Across Process Lines
- **Header:** `formuladora_pipe_pressure_drop.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 3.38374e+11] Pa`, code `3`).
- Out-of-range policy: **extrapolate with warning** (`quality_code = 2` flags extrapolation while enforcing all FPU/domain and sanity guards under code `3`).
- Alongside the fault-holding `formuladora_pipe_pressure_drop_step` API, this static model also provides a pure stateless `formuladora_pipe_pressure_drop_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.0820927, 0.199319]` | Pipe internal diameter |
| `in_L` | `L` | `m` | `[59.8831, 236.807]` | Pipe length |
| `in_Q` | `Q` | `m**3/s` | `[0.00236067, 0.124064]` | Volumetric flow rate |
| `in_epsilon` | `epsilon` | `m` | `[4.96346e-06, 0.000401615]` | Pipe wall roughness height |
| `in_mu` | `mu` | `Pa*s` | `[0.000526163, 0.00536211]` | Fluid dynamic viscosity |
| `in_rho` | `rho` | `kg/m**3` | `[876.771, 1065.91]` | Fluid density |
| **`out_delta_p`** | `delta_p` | `Pa` | *(output)* | Pressure drop along pipe |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_pipe_pressure_drop.h"

int main(void) {
    formuladora_pipe_pressure_drop_state_t st;
    int q = -1;
    formuladora_pipe_pressure_drop_init(&st, 36191.179);
    double y = formuladora_pipe_pressure_drop_step(&st, 0.17214983, 80.546088, 0.072166053, 1.8515309e-05, 0.00411156, 899.96863, 1, false, &q);
    printf("y = %.9g [Pa] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | `double` Output (64-bit) (`Pa`) | `float` Output (32-bit) (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |


### Stateless Ultra-Lean Variant (`formuladora_pipe_pressure_drop_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_pipe_pressure_drop_fast(..., int *q)` for inner FEM/CFD solver loops.
