**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_pipe_pressure_drop.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `pipe_pressure_drop` — Tuberías Industriales — Pérdida de Carga en Líneas de Proceso
- **Cabecera:** `formuladora_pipe_pressure_drop.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 3.38374e+11] Pa`, código `3`).
- Política fuera de rango: **extrapolación evaluada con advertencia** (`quality_code = 2` marca extrapolación manteniendo activas todas las guardas FPU/dominio y sanidad en código `3`).
- Además de la función con retención `formuladora_pipe_pressure_drop_step`, este modelo estático incluye la función sin estado `formuladora_pipe_pressure_drop_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.0820927, 0.199319]` | Diámetro interno de tubería |
| `in_L` | `L` | `m` | `[59.8831, 236.807]` | Longitud del tramo de tubería |
| `in_Q` | `Q` | `m**3/s` | `[0.00236067, 0.124064]` | Caudal volumétrico |
| `in_epsilon` | `epsilon` | `m` | `[4.96346e-06, 0.000401615]` | Altura de rugosidad absoluta de pared de tubería |
| `in_mu` | `mu` | `Pa*s` | `[0.000526163, 0.00536211]` | Viscosidad dinámica del fluido |
| `in_rho` | `rho` | `kg/m**3` | `[876.771, 1065.91]` | Densidad del fluido |
| **`out_delta_p`** | `delta_p` | `Pa` | *(salida)* | Pérdida de carga a lo largo de la tubería |

## 3. Ejemplo Mínimo de Uso y Compilación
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
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | Salida `double` (64-bit) (`Pa`) | Salida `float` (32-bit) (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |


### Variante Ultra-Compacta Sin Estado (`formuladora_pipe_pressure_drop_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_pipe_pressure_drop_fast(..., int *q)` para bucles internos FEM/CFD.
