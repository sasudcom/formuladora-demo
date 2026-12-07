**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_concrete_strength_uci165.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `concrete_strength_uci165` — Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)
- **Cabecera:** `formuladora_concrete_strength_uci165.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 8.275e+07] MPa`, código `3`).
- Política fuera de rango: **extrapolación evaluada con advertencia** (`quality_code = 2` marca extrapolación manteniendo activas todas las guardas FPU/dominio y sanidad en código `3`).
- Además de la función con retención `formuladora_concrete_strength_uci165_step`, este modelo estático incluye la función sin estado `formuladora_concrete_strength_uci165_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Age` | `Age` | `d` | `[0.5, 368.64]` | Edad de curado al ensayo de compresión |
| `in_Cement` | `Cement` | `kg/m**3` | `[97.74, 532.26]` | Dosificación de cemento Portland |
| `in_Fly_Ash` | `Fly Ash` | `kg/m**3` | `[0, 202.101]` | Dosificación de ceniza volante |
| `in_Slag` | `Blast Furnace Slag` | `kg/m**3` | `[0, 362.994]` | Dosificación de escoria de alto horno |
| `in_Water` | `Water` | `kg/m**3` | `[120.548, 248.252]` | Dosificación de agua de amasado |
| **`out_Strength`** | `Strength` | `MPa` | *(salida)* | Resistencia a la compresión uniaxial |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_concrete_strength_uci165.h"

int main(void) {
    formuladora_concrete_strength_uci165_state_t st;
    int q = -1;
    formuladora_concrete_strength_uci165_init(&st, 32.96);
    double y = formuladora_concrete_strength_uci165_step(&st, 28, 149, 0, 236, 176, 1, false, &q);
    printf("y = %.9g [MPa] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Salida `double` (64-bit) (`MPa`) | Salida `float` (32-bit) (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727526` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604841` | `37.36048` |


### Variante Ultra-Compacta Sin Estado (`formuladora_concrete_strength_uci165_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_concrete_strength_uci165_fast(..., int *q)` para bucles internos FEM/CFD.
