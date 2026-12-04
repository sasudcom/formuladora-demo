**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_centrifugal_pump_power.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento
- **Cabecera:** `formuladora_centrifugal_pump_power.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `926c4a274fd96ac94f327e10616019acc96e769d4daf6fa68d8f1570b41fc919`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 4.60542e+11] W`, código `3`).
- Política fuera de rango: **extrapolación evaluada con advertencia** (`quality_code = 2` marca extrapolación manteniendo activas todas las guardas FPU/dominio y sanidad en código `3`).
- Además de la función con retención `formuladora_centrifugal_pump_power_step`, este modelo estático incluye la función sin estado `formuladora_centrifugal_pump_power_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.227449, 0.480383]` | Diámetro del impulsor |
| `in_Q` | `Q` | `m**3/s` | `[0.00429272, 0.709234]` | Caudal volumétrico impulsado |
| `in_delta_p` | `delta_p` | `Pa` | `[8062.97, 583181]` | Incremento de presión a través de la bomba |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Frecuencia de rotación del eje |
| **`out_P_el`** | `P_el` | `W` | *(salida)* | Potencia eléctrica de accionamiento |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_centrifugal_pump_power.h"

int main(void) {
    formuladora_centrifugal_pump_power_state_t st;
    int q = -1;
    formuladora_centrifugal_pump_power_init(&st, 16724.667);
    double y = formuladora_centrifugal_pump_power_step(&st, 0.27515807, 0.094909044, 142982.18, 53.736723, 1, false, &q);
    printf("y = %.9g [W] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_n` [1/s]) | Salida `double` (64-bit) (`W`) | Salida `float` (32-bit) (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_n=27.160059` | `2228.43763` | `2228.438` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_n=53.736723` | `16982.4755` | `16982.47` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_n=56.312182` | `117242.544` | `117242.5` |


### Variante Ultra-Compacta Sin Estado (`formuladora_centrifugal_pump_power_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_centrifugal_pump_power_fast(..., int *q)` para bucles internos FEM/CFD.
