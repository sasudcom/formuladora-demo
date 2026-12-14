**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_nasa_airfoil_ml_distilled.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `nasa_airfoil_ml_distilled` — Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Paquete:** `formuladora_nasa_airfoil_ml_distilled.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `5c512f234511052026d628685d703ecd9479834b664d2df956aca5fe3babf976`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_U_inf` | `U_inf` | `m/s` | `[31.304, 71.696]` | Velocidad de corriente libre de aire |
| `in_alpha` | `alpha` | `deg` | `[-0.222, 22.422]` | Ángulo de ataque del perfil aerodinámico |
| `in_c` | `c` | `m` | `[0.023368, 0.230632]` | Longitud de cuerda del perfil NACA 0012 |
| `in_delta_star` | `delta_star` | `m` | `[0.000200341, 0.0589914]` | Espesor de desplazamiento de capa límite (succión) |
| `in_f` | `f` | `Hz` | `[100, 20198]` | Frecuencia central acústica de tercio de octava |
| **`out_SSPL`** | `SSPL` | `dB` | *(salida)* | Nivel escalado de presión sonora (SPL) |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_nasa_airfoil_ml_distilled.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | Salida `fmi2Real` (64-bit) (`dB`) | Salida 32-bit (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.614797` | `121.6148` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `131.024885` | `131.0249` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `127.574563` | `127.5746` |
