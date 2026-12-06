**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_centrifugal_pump_power.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento
- **Paquete:** `formuladora_centrifugal_pump_power.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `d0408d6dd1bfb7719aae2a439dfb003c8b249f1f575acf0ff6b80dbacc842640`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.227449, 0.480383]` | Diámetro del impulsor |
| `in_Q` | `Q` | `m**3/s` | `[0.00429272, 0.709234]` | Caudal volumétrico impulsado |
| `in_delta_p` | `delta_p` | `Pa` | `[8062.97, 583181]` | Incremento de presión a través de la bomba |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Frecuencia de rotación del eje |
| **`out_P_el`** | `P_el` | `W` | *(salida)* | Potencia eléctrica de accionamiento |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_centrifugal_pump_power.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_n` [1/s]) | Salida `fmi2Real` (64-bit) (`W`) | Salida 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_n=27.160059` | `2228.43763` | `2228.438` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_n=53.736723` | `16982.4755` | `16982.47` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_n=56.312182` | `117242.544` | `117242.5` |
