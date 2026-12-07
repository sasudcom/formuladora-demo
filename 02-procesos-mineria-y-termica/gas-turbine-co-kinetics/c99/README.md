**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_gas_turbine_co_kinetics.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape
- **Cabecera:** `formuladora_gas_turbine_co_kinetics.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `ca2959ab3eaf1943593cd09ff425a76a4a66dbb665826b4b629f802eefba809f`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 264.616] mg/m3`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_gas_turbine_co_kinetics_step`, este modelo estático incluye la función sin estado `formuladora_gas_turbine_co_kinetics_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AH` | `AH` | `percent` | `[26.777, 100.2]` | Humedad relativa ambiente |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustión a la entrada de turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(salida)* | Concentración másica de monóxido de carbono (CO) en escape |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_gas_turbine_co_kinetics.h"

int main(void) {
    formuladora_gas_turbine_co_kinetics_state_t st;
    int q = -1;
    formuladora_gas_turbine_co_kinetics_init(&st, 1.5242);
    double y = formuladora_gas_turbine_co_kinetics_step(&st, 95.714, 1084.7, 3600, false, &q);
    printf("y = %.9g [mg/m3] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AH` [percent], `in_TIT` [degC]) | Salida `double` (64-bit) (`mg/m3`) | Salida `float` (32-bit) (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.939930137` | `0.9399289` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.88520772` | `1.885208` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `5.52250232` | `5.522491` |


### Variante Ultra-Compacta Sin Estado (`formuladora_gas_turbine_co_kinetics_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_gas_turbine_co_kinetics_fast(..., int *q)` para bucles internos FEM/CFD.
