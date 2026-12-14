**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_nasa_airfoil_ml_distilled.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `nasa_airfoil_ml_distilled` — Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Cabecera:** `formuladora_nasa_airfoil_ml_distilled.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `5c512f234511052026d628685d703ecd9479834b664d2df956aca5fe3babf976`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[-1.04556e+08, 1.40468e+08] dB`, código `3`).
- Política fuera de rango: **extrapolación evaluada con advertencia** (`quality_code = 2` marca extrapolación manteniendo activas todas las guardas FPU/dominio y sanidad en código `3`).
- Además de la función con retención `formuladora_nasa_airfoil_ml_distilled_step`, este modelo estático incluye la función sin estado `formuladora_nasa_airfoil_ml_distilled_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_U_inf` | `U_inf` | `m/s` | `[31.304, 71.696]` | Velocidad de corriente libre de aire |
| `in_alpha` | `alpha` | `deg` | `[-0.222, 22.422]` | Ángulo de ataque del perfil aerodinámico |
| `in_c` | `c` | `m` | `[0.023368, 0.230632]` | Longitud de cuerda del perfil NACA 0012 |
| `in_delta_star` | `delta_star` | `m` | `[0.000200341, 0.0589914]` | Espesor de desplazamiento de capa límite (succión) |
| `in_f` | `f` | `Hz` | `[100, 20198]` | Frecuencia central acústica de tercio de octava |
| **`out_SSPL`** | `SSPL` | `dB` | *(salida)* | Nivel escalado de presión sonora (SPL) |

## 3. Ejemplo Mínimo de Uso y Compilación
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
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | Salida `double` (64-bit) (`dB`) | Salida `float` (32-bit) (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.614797` | `121.6148` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `131.024885` | `131.0249` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `127.574563` | `127.5746` |


### Variante Ultra-Compacta Sin Estado (`formuladora_nasa_airfoil_ml_distilled_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_nasa_airfoil_ml_distilled_fast(..., int *q)` para bucles internos FEM/CFD.
