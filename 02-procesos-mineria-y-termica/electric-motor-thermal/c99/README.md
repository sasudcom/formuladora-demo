**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_electric_motor_thermal.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `electric_motor_thermal` — Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada
- **Cabecera:** `formuladora_electric_motor_thermal.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 1161.5] K`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_electric_motor_thermal_step`, este modelo estático incluye la función sin estado `formuladora_electric_motor_thermal_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_base` | `G_base` | `W/K` | `[13.3088, 30.045]` | Conductancia térmica basal por convección natural |
| `in_G_forced` | `G_forced` | `W/K` | `[8.84845, 24.0596]` | Conductancia térmica nominal por convección forzada |
| `in_I` | `I` | `A` | `[19.0632, 107.292]` | Corriente eléctrica eficaz del devanado |
| `in_P_other` | `P_other` | `W` | `[32.3918, 285]` | Disipación térmica auxiliar en núcleo y pérdidas mecánicas |
| `in_R_amb` | `R_amb` | `ohm` | `[0.100579, 0.343439]` | Resistencia eléctrica del devanado a temperatura ambiente |
| `in_T_amb` | `T_amb` | `K` | `[277.151, 316.627]` | Temperatura del aire ambiente de enfriamiento |
| `in_alpha_R` | `alpha_R` | `1/K` | `[0.00376093, 0.00408973]` | Coeficiente térmico de resistencia del devanado |
| `in_v_air` | `v_air` | `m/s` | `[0.376148, 6.12306]` | Velocidad medida del aire de enfriamiento |
| `in_v_rated` | `v_rated` | `m/s` | `[1.98594, 5.09963]` | Velocidad nominal de referencia del aire de enfriamiento |
| **`out_T_w`** | `T_w` | `K` | *(salida)* | Temperatura estacionaria del devanado del estator |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_electric_motor_thermal.h"

int main(void) {
    formuladora_electric_motor_thermal_state_t st;
    int q = -1;
    formuladora_electric_motor_thermal_init(&st, 328.24051);
    double y = formuladora_electric_motor_thermal_step(&st, 18.562168, 15.859757, 51.179722, 114.2631, 0.16297017, 309.00746, 0.0039378816, 1.4011417, 2.5833302, 1, false, &q);
    printf("y = %.9g [K] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | Salida `double` (64-bit) (`K`) | Salida `float` (32-bit) (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.073612` | `301.0736` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `327.946864` | `327.9468` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.776377` | `374.7764` |


### Variante Ultra-Compacta Sin Estado (`formuladora_electric_motor_thermal_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_electric_motor_thermal_fast(..., int *q)` para bucles internos FEM/CFD.
