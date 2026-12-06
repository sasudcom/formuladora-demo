**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_chemical_reactor_cstr.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR
- **Cabecera:** `formuladora_chemical_reactor_cstr.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `fd001d852146d408f2fa77eac223d7e2afa6e080b656d47239f830357354e9ff`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 5.89815] mol/s`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_chemical_reactor_cstr_step`, este modelo estático incluye la función sin estado `formuladora_chemical_reactor_cstr_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Concentración molar de reactivo a la entrada |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Caudal volumétrico de alimentación líquida |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Temperatura interna del líquido en reactor |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Volumen activo de retención líquida en el reactor |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(salida)* | Tasa molar neta de generación de producto |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_chemical_reactor_cstr.h"

int main(void) {
    formuladora_chemical_reactor_cstr_state_t st;
    int q = -1;
    formuladora_chemical_reactor_cstr_init(&st, 0.2433);
    double y = formuladora_chemical_reactor_cstr_step(&st, 249.312, 64.1818, 109.429, 1.0688, 1, false, &q);
    printf("y = %.9g [mol/s] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Salida `double` (64-bit) (`mol/s`) | Salida `float` (32-bit) (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234068` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122798` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625737` | `0.5126257` |


### Variante Ultra-Compacta Sin Estado (`formuladora_chemical_reactor_cstr_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_chemical_reactor_cstr_fast(..., int *q)` para bucles internos FEM/CFD.
