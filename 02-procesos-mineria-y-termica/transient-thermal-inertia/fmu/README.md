**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_transient_thermal_inertia.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `transient_thermal_inertia` — Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica
- **Paquete:** `formuladora_transient_thermal_inertia.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `0119e7f4c407f911c18bb2fd62cbeb15e9b317e6f021c653ff9269446104afab`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(salida)* | Objetivo anónimo y |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_transient_thermal_inertia.fmu", stop_time=25, step_size=5)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | Salida `fmi2Real` (64-bit) (`K`) | Salida 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.644166` | `302.6442` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.45995` | `367.46` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.171791` | `355.1718` |

### Secuencia Dinámica de Comisionamiento (Escalón `P10 -> P90`, `dt = 5 s`)
| Ciclo `k` | `reset` | Perfil de Entrada | Salida Esperada 64-bit (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.644166` |
| `1` | `FALSE` | `P90` | `304.752897` |
| `2` | `FALSE` | `P90` | `307.666449` |
| `3` | `FALSE` | `P90` | `310.411635` |
| `4` | `FALSE` | `P90` | `312.998186` |
