**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_mining_slurry_tms.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `mining_slurry_tms` — Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)
- **Cabecera:** `formuladora_mining_slurry_tms.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `3734a8a38924f0383e94d95208882167b9ce6e1116245999f87e60cb0499155f`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 6408.56] t/h`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_mining_slurry_tms_step`, este modelo estático incluye la función sin estado `formuladora_mining_slurry_tms_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Caudal volumétrico de pulpa |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Presión diferencial en lazo vertical compensada por agua |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Pérdida de carga friccional en tramo horizontal |
| **`out_TMS`** | `TMS` | `t/h` | *(salida)* | Tonelaje másico horario de sólidos secos |

## 3. Ejemplo Mínimo de Uso y Compilación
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
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Salida `double` (64-bit) (`t/h`) | Salida `float` (32-bit) (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |


### Variante Ultra-Compacta Sin Estado (`formuladora_mining_slurry_tms_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_mining_slurry_tms_fast(..., int *q)` para bucles internos FEM/CFD.
