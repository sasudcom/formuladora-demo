**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_centrifugal_pump_power.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento
- **Paquete:** `formuladora_centrifugal_pump_power.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa`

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
| `in_mu` | `mu` | `Pa*s` | `[0.000486265, 0.00775513]` | Viscosidad dinámica del fluido |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Frecuencia de rotación del eje |
| `in_rho` | `rho` | `kg/m**3` | `[846.54, 1083.83]` | Densidad del fluido |
| **`out_P_el`** | `P_el` | `W` | *(salida)* | Potencia eléctrica de accionamiento |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_centrifugal_pump_power.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | Salida `fmi2Real` (64-bit) (`W`) | Salida 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2251.98447` | `2251.984` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17270.7409` | `17270.74` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `115253.225` | `115253.2` |
