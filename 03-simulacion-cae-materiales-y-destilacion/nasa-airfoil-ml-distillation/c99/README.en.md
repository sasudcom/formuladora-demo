**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_nasa_airfoil_ml_distilled.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `nasa_airfoil_ml_distilled` — ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Header:** `formuladora_nasa_airfoil_ml_distilled.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `5c512f234511052026d628685d703ecd9479834b664d2df956aca5fe3babf976`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[-1.04556e+08, 1.40468e+08] dB`, code `3`).
- Out-of-range policy: **extrapolate with warning** (`quality_code = 2` flags extrapolation while enforcing all FPU/domain and sanity guards under code `3`).
- Alongside the fault-holding `formuladora_nasa_airfoil_ml_distilled_step` API, this static model also provides a pure stateless `formuladora_nasa_airfoil_ml_distilled_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_U_inf` | `U_inf` | `m/s` | `[31.304, 71.696]` | Velocidad de corriente libre de aire |
| `in_alpha` | `alpha` | `deg` | `[-0.222, 22.422]` | Ángulo de ataque del perfil aerodinámico |
| `in_c` | `c` | `m` | `[0.023368, 0.230632]` | Longitud de cuerda del perfil NACA 0012 |
| `in_delta_star` | `delta_star` | `m` | `[0.000200341, 0.0589914]` | Espesor de desplazamiento de capa límite (succión) |
| `in_f` | `f` | `Hz` | `[100, 20198]` | Frecuencia central acústica de tercio de octava |
| **`out_SSPL`** | `SSPL` | `dB` | *(output)* | Nivel escalado de presión sonora (SPL) |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_nasa_airfoil_ml_distilled.h"

int main(void) {
    formuladora_nasa_airfoil_ml_distilled_state_t st;
    int q = -1;
    formuladora_nasa_airfoil_ml_distilled_init(&st, 126.37366);
    double y = formuladora_nasa_airfoil_ml_distilled_step(&st, 71.3, 4, 0.2286, 0.00400603, 500, 1, false, &q);
    printf("y = %.9g [dB] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | `double` Output (64-bit) (`dB`) | `float` Output (32-bit) (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.614797` | `121.6148` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `131.024885` | `131.0249` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `127.574563` | `127.5746` |


### Stateless Ultra-Lean Variant (`formuladora_nasa_airfoil_ml_distilled_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_nasa_airfoil_ml_distilled_fast(..., int *q)` for inner FEM/CFD solver loops.
