**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ — `formuladora_fem_wind_foundation_mr_t.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_t` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mr_t
- **Cabecera:** `formuladora_fem_wind_foundation_mr_t.h` (autocontenida ISO C99, compatible `extern "C"` para C++, cero memoria dinámica)
- **Huella SHA-256 del Expediente:** `0618fa77eebee0dfc6740d7938c5c51bdfd2a5b9532f781c15fc9548cb325c2e`

---

## 1. Garantías de Memoria y Seguridad
- Sin reserva dinámica en *heap* (`malloc`); apta para microcontroladores, *gateways* Linux industriales, bloques MATLAB/Simulink (MEX / C Caller) y envolturas Python `ctypes`.
- Protección completa frente a punteros nulos en todas las ramas (`state == NULL` devuelve el valor seguro con código `5`; `quality_code == NULL` es siempre seguro) y envolvente de sanidad en salida (`[-5.36615e+06, 1.25165e+06] MN*m/m`, código `3`).
- Política fuera de rango: **extrapolación evaluada con advertencia** (`quality_code = 2` marca extrapolación manteniendo activas todas las guardas FPU/dominio y sanidad en código `3`).
- Además de la función con retención `formuladora_fem_wind_foundation_mr_t_step`, este modelo estático incluye la función sin estado `formuladora_fem_wind_foundation_mr_t_eval(...)`.

## 2. Parámetros y Rango Validado
| Parámetro C | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diámetro inferior de la zapata circular |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Módulo elástico del suelo de cimentación |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espesor de borde perimetral de zapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura de la zona troncocónica de zapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical de torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidad de carga de vuelco (M/N) |
| `in_gammaG` | `gammaG` | `1` | `[0.898, 1.102]` | Factor parcial de peso propio permanente |
| **`out_Mr_t`** | `Mr_t` | `MN*m/m` | *(salida)* | Momento flector radial máximo por unidad de ancho (cara traccionada) |

## 3. Ejemplo Mínimo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_fem_wind_foundation_mr_t.h"

int main(void) {
    formuladora_fem_wind_foundation_mr_t_state_t st;
    int q = -1;
    formuladora_fem_wind_foundation_mr_t_init(&st, -1.3497295);
    double y = formuladora_fem_wind_foundation_mr_t_step(&st, 23, 25, 0.8, 1.5, 2000, 18, 0.9, 1, false, &q);
    printf("y = %.9g [MN*m/m] (quality = %d)\n", y, q);
    return 0;
}
```
Compilación con GCC / Clang (también integrable directamente como S-Function / MEX en MATLAB-Simulink o librería compartida `ctypes` en Python):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Salida `double` (64-bit) (`MN*m/m`) | Salida `float` (32-bit) (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.48845363` | `-2.488454` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.56568809` | `-1.565688` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.185310338` | `0.1853103` |


### Variante Ultra-Compacta Sin Estado (`formuladora_fem_wind_foundation_mr_t_lean.h`)
Incluye además la cabecera minimalista `< 2 KB` con `formuladora_fem_wind_foundation_mr_t_fast(..., int *q)` para bucles internos FEM/CFD.
