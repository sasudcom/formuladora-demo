**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración MATLAB / Simulink MEX — `mex_formuladora_gas_turbine_power_15k.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)
- **Archivos:** `mex_formuladora_gas_turbine_power_15k.c`, `formuladora_gas_turbine_power_15k_matlab.m`, `formuladora_gas_turbine_power_15k.h`
- **Huella SHA-256 del Expediente:** `d4d12c733413997be08933a2baa3dc356e621194257ccd1a0124299494aadb82`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
Ejecute `formuladora_gas_turbine_power_15k_matlab.m` para compilar la pasarela C99 MEX y verificar automáticamente los cuantiles `P10 / P50 / P90` y el manejo seguro de arreglos vacíos `[]`:
```matlab
run('formuladora_gas_turbine_power_15k_matlab.m');
[y, q] = mex_formuladora_gas_turbine_power_15k(1016, 27.628, 12.274, 1094);
```
Admite evaluación escalar (conservando estado dinámico en lazos Simulink) y evaluación vectorizada `N x 1`.

## 2. Entradas y Rango Validado
| Entrada MEX | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Presión atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura del aire ambiente |
| `in_CDP` | `CDP` | `bar` | `[9.82334, 15.1331]` | Presión de descarga del compresor |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de entrada a turbina |
| **`out_TEY`** | `TEY` | `MWh` | *(salida)* | Energía eléctrica horaria generada |

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Salida `double` (`MWh`) | Salida 32-bit (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.730753` | `110.7308` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.754867` | `134.7549` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.215091` | `159.2151` |