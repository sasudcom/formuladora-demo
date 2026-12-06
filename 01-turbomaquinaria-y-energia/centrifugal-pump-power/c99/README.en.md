**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# ISO C99 / C++ Integration Guide — `formuladora_centrifugal_pump_power.h`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `centrifugal_pump_power` — Industrial Centrifugal Pumps — Drive Electrical Power
- **Header:** `formuladora_centrifugal_pump_power.h` (header-only ISO C99, `extern "C"` C++ ready, zero heap allocation)
- **Dossier SHA-256 Fingerprint:** `a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa`

---

## 1. Safety & Memory Guarantees
- Zero dynamic memory allocation; suitable for hard real-time embedded controllers, edge gateways, MATLAB/Simulink MEX / C Caller blocks, and Python `ctypes` bindings.
- Null-pointer safe across every execution branch (`state == NULL` returns safe default with code `5`; `quality_code == NULL` is safely ignored), with an enforced output sanity envelope (`[0, 4.60542e+11] W`, code `3`).
- Out-of-range policy: **extrapolate with warning** (`quality_code = 2` flags extrapolation while enforcing all FPU/domain and sanity guards under code `3`).
- Alongside the fault-holding `formuladora_centrifugal_pump_power_step` API, this static model also provides a pure stateless `formuladora_centrifugal_pump_power_eval(...)` helper.

## 2. Parameters & Validated Operating Range
| C Parameter | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.227449, 0.480383]` | Impeller diameter |
| `in_Q` | `Q` | `m**3/s` | `[0.00429272, 0.709234]` | Volumetric flow through pump |
| `in_delta_p` | `delta_p` | `Pa` | `[8062.97, 583181]` | Pressure increase across pump |
| `in_mu` | `mu` | `Pa*s` | `[0.000486265, 0.00775513]` | Fluid dynamic viscosity |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Shaft rotation frequency |
| `in_rho` | `rho` | `kg/m**3` | `[846.54, 1083.83]` | Fluid density |
| **`out_P_el`** | `P_el` | `W` | *(output)* | Electrical input power |

## 3. Minimal Example & Compilation
```c
#include <stdio.h>
#include "formuladora_centrifugal_pump_power.h"

int main(void) {
    formuladora_centrifugal_pump_power_state_t st;
    int q = -1;
    formuladora_centrifugal_pump_power_init(&st, 16724.667);
    double y = formuladora_centrifugal_pump_power_step(&st, 0.27515807, 0.094909044, 142982.18, 0.0038454819, 53.736723, 945.28459, 1, false, &q);
    printf("y = %.9g [W] (quality = %d)\n", y, q);
    return 0;
}
```
Build with GCC / Clang (header can also be compiled directly into MATLAB MEX / Simulink C Caller or a shared library for Python `ctypes`):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | `double` Output (64-bit) (`W`) | `float` Output (32-bit) (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2251.98447` | `2251.984` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17270.7409` | `17270.74` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `115253.225` | `115253.2` |


### Stateless Ultra-Lean Variant (`formuladora_centrifugal_pump_power_lean.h`)
Also ships the `< 2 KB` single-function header `formuladora_centrifugal_pump_power_fast(..., int *q)` for inner FEM/CFD solver loops.
