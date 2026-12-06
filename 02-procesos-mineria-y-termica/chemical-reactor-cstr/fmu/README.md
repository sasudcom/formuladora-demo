**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_chemical_reactor_cstr.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR
- **Paquete:** `formuladora_chemical_reactor_cstr.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `fd001d852146d408f2fa77eac223d7e2afa6e080b656d47239f830357354e9ff`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Concentración molar de reactivo a la entrada |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Caudal volumétrico de alimentación líquida |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Temperatura interna del líquido en reactor |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Volumen activo de retención líquida en el reactor |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(salida)* | Tasa molar neta de generación de producto |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_chemical_reactor_cstr.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Salida `fmi2Real` (64-bit) (`mol/s`) | Salida 32-bit (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234068` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122798` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625737` | `0.5126257` |
