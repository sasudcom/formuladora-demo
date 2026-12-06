**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_stodola_steam_turbine.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `stodola_steam_turbine` — Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)
- **Cabecera:** `formuladora_stodola_steam_turbine.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `4873be0d6c73f2f1af99db3e055f5686e4dbe28d29e3b6bc167b91bf3db386d2`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 69.8608] kg/s`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_stodola_steam_turbine_step`, este modelo estático incluye la función sin estado `formuladora_stodola_steam_turbine_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `Pa` | `[390042, 1.6048e+06]` | Canal anónimo x1 |
| `in_x2` | `x2` | `Pa` | `[43859.5, 1.26563e+06]` | Canal anónimo x2 |
| `in_x3` | `x3` | `kg/m3` | `[3.4013, 14.1031]` | Canal anónimo x3 |
| `in_x4` | `x4` | `m2` | `[0.000765893, 0.00452802]` | Canal anónimo x4 |
| **`out_y`** | `y` | `kg/s` | *(salida)* | Objetivo anónimo y |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_stodola_steam_turbine.h"

int main(void) {
    formuladora_stodola_steam_turbine_state_t st;
    int q = -1;
    formuladora_stodola_steam_turbine_init(&st, 3.4436868);
    double y = formuladora_stodola_steam_turbine_step(&st, 436297.43, 351468.01, 9.7164864, 0.0041355656, 1, false, &q);
    printf("y = %.9g [kg/s] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | Salida `double` (64-bit) (`kg/s`) | Salida `float` (32-bit) (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |


### Variante Ultra-Compacta Sin Estado (`formuladora_stodola_steam_turbine_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_stodola_steam_turbine_fast(..., int *q)` para bucles internos FEM/CFD.
