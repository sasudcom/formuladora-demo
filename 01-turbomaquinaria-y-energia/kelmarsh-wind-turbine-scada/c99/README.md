**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_kelmarsh_wind_scada.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Cabecera:** `formuladora_kelmarsh_wind_scada.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `bf9690737b95c2c60a21fc0ca7340a96ae9c662f7f949e0c9c71c789bf112b58`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 11012.5] kW`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_kelmarsh_wind_scada_step`, este modelo estático incluye la función sin estado `formuladora_kelmarsh_wind_scada_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | Temperatura del aire ambiente exterior en góndola |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Velocidad horizontal de viento en anemómetro de góndola |
| **`out_P_act`** | `P_act` | `kW` | *(salida)* | Potencia eléctrica activa en bornes del aerogenerador |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_kelmarsh_wind_scada.h"

int main(void) {
    formuladora_kelmarsh_wind_scada_state_t st;
    int q = -1;
    formuladora_kelmarsh_wind_scada_init(&st, 494.45598);
    double y = formuladora_kelmarsh_wind_scada_step(&st, 15.04, 6.06016, 600, false, &q);
    printf("y = %.9g [kW] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Salida `double` (64-bit) (`kW`) | Salida `float` (32-bit) (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |


### Variante Ultra-Compacta Sin Estado (`formuladora_kelmarsh_wind_scada_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_kelmarsh_wind_scada_fast(..., int *q)` para bucles internos FEM/CFD.
