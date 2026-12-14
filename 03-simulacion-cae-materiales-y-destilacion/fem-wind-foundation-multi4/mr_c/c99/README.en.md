**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_fem_wind_foundation_mr_c.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mr_c` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mr_c
- **Header:** `formuladora_fem_wind_foundation_mr_c.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `6cce0cd49d212710b4f957856704d3eb1ca4f8cc14fcabc27b0456e0da64dfac`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[-1.03234e+06, 7.04803e+06] MN*m/m`, code `3`).
- Out-of-range policy: **extrapolate with warning** (`quality_code = 2` flags extrapolation while enforcing all FPU/domain and sanity guards under code `3`).
- Alongside the fault-holding `formuladora_fem_wind_foundation_mr_c_step` API, this static model also provides a pure stateless `formuladora_fem_wind_foundation_mr_c_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Circular foundation base diameter |
| `in_Econc` | `Econc` | `MPa` | `[29930, 37070]` | Reinforced concrete elastic modulus |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Foundation soil elastic modulus |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Foundation perimeter edge thickness |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Wind-turbine vertical axial load |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Overturning load eccentricity (M/N) |
| **`out_Mr_c`** | `Mr_c` | `MN*m/m` | *(output)* | Peak radial bending moment per unit width (compression face) |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_fem_wind_foundation_mr_c.h"

int main(void) {
    formuladora_fem_wind_foundation_mr_c_state_t st;
    int q = -1;
    formuladora_fem_wind_foundation_mr_c_init(&st, 1.56494);
    double y = formuladora_fem_wind_foundation_mr_c_step(&st, 20, 30000, 75, 1.6, 2000, 18, 1, false, &q);
    printf("y = %.9g [MN*m/m] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | `double` Output (64-bit) (`MN*m/m`) | `float` Output (32-bit) (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.09907415` | `0.09907416` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.67699433` | `1.676994` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.78955608` | `2.789556` |


### Stateless Ultra-Lean Variant (`formuladora_fem_wind_foundation_mr_c_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_fem_wind_foundation_mr_c_fast(..., int *q)` for inner FEM/CFD solver loops.
