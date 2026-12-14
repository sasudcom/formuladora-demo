**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_zema_hydraulic_testbench.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico
- **Cabecera:** `formuladora_zema_hydraulic_testbench.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[0, 6944.41] W`, código `3`).
- Política fuera de rango: **retención segura** (`quality_code = 2` congela `last_valid_out`).
- Además de la función con retención `formuladora_zema_hydraulic_testbench_step`, este modelo estático incluye la función sin estado `formuladora_zema_hydraulic_testbench_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Presión de descarga de la bomba hidráulica principal |
| `in_Q_work` | `Q_work` | `L/min` | `[0, 8.03066]` | Caudal volumétrico de aceite en línea de trabajo |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Temperatura del estanque de aceite hidráulico |
| **`out_P_elec`** | `P_elec` | `W` | *(salida)* | Potencia eléctrica activa del motor de accionamiento de bomba |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_zema_hydraulic_testbench.h"

int main(void) {
    formuladora_zema_hydraulic_testbench_state_t st;
    int q = -1;
    formuladora_zema_hydraulic_testbench_init(&st, 2477.497);
    double y = formuladora_zema_hydraulic_testbench_step(&st, 156.2591, 7.83765, 36.2562, 1, false, &q);
    printf("y = %.9g [W] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_P_pump` [bar], `in_Q_work` [L/min], `in_T_oil` [degC]) | Salida `double` (64-bit) (`W`) | Salida `float` (32-bit) (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_work=7.82873`, `in_T_oil=44.5547` | `2337.74524` | `2337.746` |
| **P50** | `in_P_pump=156.2591`, `in_Q_work=7.83765`, `in_T_oil=36.2562` | `2481.01632` | `2481.017` |
| **P90** | `in_P_pump=191.4866`, `in_Q_work=0.0013`, `in_T_oil=35.3358` | `2951.85363` | `2951.854` |


### Variante Ultra-Compacta Sin Estado (`formuladora_zema_hydraulic_testbench_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_zema_hydraulic_testbench_fast(..., int *q)` para bucles internos FEM/CFD.
