**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración MATLAB / Simulink MEX — `mex_formuladora_combined_cycle_plant.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `combined_cycle_plant` — Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)
- **Archivos:** `mex_formuladora_combined_cycle_plant.c`, `formuladora_combined_cycle_plant_matlab.m`, `formuladora_combined_cycle_plant.h`
- **Huella SHA-256 del Expediente:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
Ejecute `formuladora_combined_cycle_plant_matlab.m` para compilar la pasarela C99 MEX y verificar automáticamente los cuantiles `P10 / P50 / P90` y el manejo seguro de arreglos vacíos `[]`:
```matlab
run('formuladora_combined_cycle_plant_matlab.m');
[y, q] = mex_formuladora_combined_cycle_plant(1012.89, 19.4, 75.53, 49.69);
```
Admite evaluación escalar (conservando estado dinámico en lazos Simulink) y evaluación vectorizada `N x 1`.

## 2. Entradas y Rango Validado
| Entrada MEX | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Presión atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura del aire ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Humedad relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Presión de vacío de escape de la turbina de vapor |
| **`out_PE`** | `PE` | `MW` | *(salida)* | Potencia eléctrica neta horaria generada |

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Salida `double` (`MW`) | Salida 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |