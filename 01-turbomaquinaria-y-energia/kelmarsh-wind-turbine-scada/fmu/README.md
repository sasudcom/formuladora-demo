**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_kelmarsh_wind_scada.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Paquete:** `formuladora_kelmarsh_wind_scada.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `68e7b435dfe88bb8773f58e108051afebf42c41c7b019a5050acf172e6bfe5bb`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | Temperatura del aire ambiente exterior en góndola |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Velocidad horizontal de viento en anemómetro de góndola |
| **`out_P_act`** | `P_act` | `kW` | *(salida)* | Potencia eléctrica activa en bornes del aerogenerador |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_kelmarsh_wind_scada.fmu", stop_time=3000, step_size=600)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Salida `fmi2Real` (64-bit) (`kW`) | Salida 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `113.097161` | `113.0972` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `453.350393` | `453.3504` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1303.10696` | `1303.107` |
