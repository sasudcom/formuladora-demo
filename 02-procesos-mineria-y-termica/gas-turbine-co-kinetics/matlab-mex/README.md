**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración MATLAB / Simulink MEX — `mex_formuladora_gas_turbine_co_kinetics.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape
- **Archivos:** `mex_formuladora_gas_turbine_co_kinetics.c`, `formuladora_gas_turbine_co_kinetics_matlab.m`, `formuladora_gas_turbine_co_kinetics.h`
- **Huella SHA-256 del Expediente:** `7ddfbb2fc5925baae3ab92bfe783f1847c3376b894e8bf873b4c871f1c24ac49`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
Ejecute `formuladora_gas_turbine_co_kinetics_matlab.m` para compilar la pasarela C99 MEX y verificar automáticamente los cuantiles `P10 / P50 / P90` y el manejo seguro de arreglos vacíos `[]`:
```matlab
run('formuladora_gas_turbine_co_kinetics_matlab.m');
[y, q] = mex_formuladora_gas_turbine_co_kinetics(1084.7);
```
Admite evaluación escalar (conservando estado dinámico en lazos Simulink) y evaluación vectorizada `N x 1`.

## 2. Entradas y Rango Validado
| Entrada MEX | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustión a la entrada de turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(salida)* | Concentración másica de monóxido de carbono (CO) en escape |

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_TIT` [degC]) | Salida `double` (`mg/m3`) | Salida 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_TIT=1099.9` | `1.06544425` | `1.06544` |
| **P50** | `in_TIT=1084.7` | `1.75163797` | `1.751636` |
| **P90** | `in_TIT=1047.3` | `6.24983041` | `6.249823` |