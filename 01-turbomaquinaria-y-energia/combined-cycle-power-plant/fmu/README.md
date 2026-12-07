**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_combined_cycle_plant.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `combined_cycle_plant` — Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)
- **Paquete:** `formuladora_combined_cycle_plant.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Presión atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura del aire ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Humedad relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Presión de vacío de escape de la turbina de vapor |
| **`out_PE`** | `PE` | `MW` | *(salida)* | Potencia eléctrica neta horaria generada |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_combined_cycle_plant.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Salida `fmi2Real` (64-bit) (`MW`) | Salida 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |
