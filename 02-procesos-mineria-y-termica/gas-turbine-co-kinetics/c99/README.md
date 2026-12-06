**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_gas_turbine_co_kinetics.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape
- **Cabecera:** `formuladora_gas_turbine_co_kinetics.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `160f60ef9d91d1a9c7eb36d3ddaf50bfa1c3e0d06cdbb5db3c0bfab3821bbf38`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 264.616] mg/m3`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_gas_turbine_co_kinetics_step`, este modelo estático incluye la función sin estado `formuladora_gas_turbine_co_kinetics_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Presión atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura del aire ambiente en admisión del compresor |
| `in_TAT` | `TAT` | `degC` | `[512.068, 550.992]` | Temperatura de escape de turbina tras expansión |
| `in_TEY` | `TEY` | `MWh` | `[99.4256, 175.354]` | Energía eléctrica horaria neta entregada |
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
    double y = formuladora_gas_turbine_co_kinetics_step(&st, 1016.4, 13.615, 550.16, 132.57, 1084.7, 3600, false, &q);
    printf("y = %.9g [mg/m3] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | Salida `double` (64-bit) (`mg/m3`) | Salida `float` (32-bit) (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |


### Variante Ultra-Compacta Sin Estado (`formuladora_gas_turbine_co_kinetics_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_gas_turbine_co_kinetics_fast(..., int *q)` para bucles internos FEM/CFD.
