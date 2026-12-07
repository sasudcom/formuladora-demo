**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración MATLAB / Simulink MEX — `mex_formuladora_fem_wind_foundation_mr_t.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_t` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mr_t
- **Archivos:** `mex_formuladora_fem_wind_foundation_mr_t.c`, `formuladora_fem_wind_foundation_mr_t_matlab.m`, `formuladora_fem_wind_foundation_mr_t.h`
- **Huella SHA-256 del Expediente:** `04cadd92bee01b8d1c23a84566a4ded9ce0596db552cdb103b72a93e2851545a`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
Ejecute `formuladora_fem_wind_foundation_mr_t_matlab.m` para compilar la pasarela C99 MEX y verificar automáticamente los cuantiles `P10 / P50 / P90` y el manejo seguro de arreglos vacíos `[]`:
```matlab
run('formuladora_fem_wind_foundation_mr_t_matlab.m');
[y, q] = mex_formuladora_fem_wind_foundation_mr_t(23, 25, 0.8, 1.5, 2000, 18, 0.9);
```
Admite evaluación escalar (conservando estado dinámico en lazos Simulink) y evaluación vectorizada `N x 1`.

## 2. Entradas y Rango Validado
| Entrada MEX | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diámetro inferior de la zapata circular |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Módulo elástico del suelo de cimentación |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espesor de borde perimetral de zapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura de la zona troncocónica de zapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical de torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidad de carga de vuelco (M/N) |
| `in_gammaG` | `gammaG` | `1` | `[0.898, 1.102]` | Factor parcial de peso propio permanente |
| **`out_Mr_t`** | `Mr_t` | `MN*m/m` | *(salida)* | Momento flector radial máximo por unidad de ancho (cara traccionada) |

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Salida `double` (`MN*m/m`) | Salida 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.49592693` | `-2.495927` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.54975739` | `-1.549757` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.170208278` | `0.1702083` |