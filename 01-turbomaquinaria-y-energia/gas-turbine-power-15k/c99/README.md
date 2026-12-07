**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_gas_turbine_power_15k.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)
- **Cabecera:** `formuladora_gas_turbine_power_15k.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `d4d12c733413997be08933a2baa3dc356e621194257ccd1a0124299494aadb82`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 546.81] MWh`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_gas_turbine_power_15k_step`, este modelo estático incluye la función sin estado `formuladora_gas_turbine_power_15k_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Presión atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura del aire ambiente |
| `in_CDP` | `CDP` | `bar` | `[9.82334, 15.1331]` | Presión de descarga del compresor |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de entrada a turbina |
| **`out_TEY`** | `TEY` | `MWh` | *(salida)* | Energía eléctrica horaria generada |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_gas_turbine_power_15k.h"

int main(void) {
    formuladora_gas_turbine_power_15k_state_t st;
    int q = -1;
    formuladora_gas_turbine_power_15k_init(&st, 133.77);
    double y = formuladora_gas_turbine_power_15k_step(&st, 1016, 27.628, 12.274, 1094, 3600, false, &q);
    printf("y = %.9g [MWh] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Salida `double` (64-bit) (`MWh`) | Salida `float` (32-bit) (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.730753` | `110.7308` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.754867` | `134.7549` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.215091` | `159.2151` |


### Variante Ultra-Compacta Sin Estado (`formuladora_gas_turbine_power_15k_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_gas_turbine_power_15k_fast(..., int *q)` para bucles internos FEM/CFD.
