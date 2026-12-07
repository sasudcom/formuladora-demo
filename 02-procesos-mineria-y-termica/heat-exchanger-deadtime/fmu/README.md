**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_heat_exchanger_deadtime.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `heat_exchanger_deadtime` — Procesos Térmicos — Intercambiador de Calor con Tiempo Muerto en Cañería (τ_d = 60 s)
- **Paquete:** `formuladora_heat_exchanger_deadtime.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `4e17782752405ba8b617e5deaa8d48f6460d5e81416396a8d176c929f87b86e8`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_cold_in` | `T_cold_in` | `degC` | `[20.1187, 27.9085]` | Temperatura de entrada de fluido frío de servicio |
| `in_T_hot_in` | `T_hot_in` | `degC` | `[116.846, 158.879]` | Temperatura de entrada de fluido de proceso caliente aguas arriba |
| `in_m_dot_cold` | `m_dot_cold` | `kg/s` | `[5.17085, 8.43991]` | Flujo másico de fluido frío de servicio |
| `in_m_dot_hot` | `m_dot_hot` | `kg/s` | `[1.87058, 6.62816]` | Flujo másico de fluido de proceso caliente aguas arriba |
| **`out_Q_duty`** | `Q_duty` | `kW` | *(salida)* | Potencia térmica neta intercambiada |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_heat_exchanger_deadtime.fmu", stop_time=50, step_size=10)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | Salida `fmi2Real` (64-bit) (`kW`) | Salida 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1022.77803` | `1022.778` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1595.41024` | `1595.41` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2127.9379` | `2127.938` |

### Secuencia Dinámica de Comisionamiento (Escalón `P10 -> P90`, `dt = 10 s`)
| Ciclo `k` | `reset` | Perfil de Entrada | Salida Esperada 64-bit (`kW`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `1022.77803` |
| `1` | `FALSE` | `P90` | `992.36011` |
| `2` | `FALSE` | `P90` | `992.36011` |
| `3` | `FALSE` | `P90` | `992.36011` |
| `4` | `FALSE` | `P90` | `992.36011` |
| `5` | `FALSE` | `P90` | `992.36011` |
| `6` | `FALSE` | `P90` | `992.36011` |
| `7` | `FALSE` | `P90` | `2125.21395` |
| `8` | `FALSE` | `P90` | `2127.9379` |
| `9` | `FALSE` | `P90` | `2127.9379` |
