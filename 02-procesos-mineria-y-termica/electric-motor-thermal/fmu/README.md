**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_electric_motor_thermal.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `electric_motor_thermal` — Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada
- **Paquete:** `formuladora_electric_motor_thermal.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_base` | `G_base` | `W/K` | `[13.3088, 30.045]` | Conductancia térmica basal por convección natural |
| `in_G_forced` | `G_forced` | `W/K` | `[8.84845, 24.0596]` | Conductancia térmica nominal por convección forzada |
| `in_I` | `I` | `A` | `[19.0632, 107.292]` | Corriente eléctrica eficaz del devanado |
| `in_P_other` | `P_other` | `W` | `[32.3918, 285]` | Disipación térmica auxiliar en núcleo y pérdidas mecánicas |
| `in_R_amb` | `R_amb` | `ohm` | `[0.100579, 0.343439]` | Resistencia eléctrica del devanado a temperatura ambiente |
| `in_T_amb` | `T_amb` | `K` | `[277.151, 316.627]` | Temperatura del aire ambiente de enfriamiento |
| `in_alpha_R` | `alpha_R` | `1/K` | `[0.00376093, 0.00408973]` | Coeficiente térmico de resistencia del devanado |
| `in_v_air` | `v_air` | `m/s` | `[0.376148, 6.12306]` | Velocidad medida del aire de enfriamiento |
| `in_v_rated` | `v_rated` | `m/s` | `[1.98594, 5.09963]` | Velocidad nominal de referencia del aire de enfriamiento |
| **`out_T_w`** | `T_w` | `K` | *(salida)* | Temperatura estacionaria del devanado del estator |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_electric_motor_thermal.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | Salida `fmi2Real` (64-bit) (`K`) | Salida 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.073612` | `301.0736` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `327.946864` | `327.9468` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.776377` | `374.7764` |
