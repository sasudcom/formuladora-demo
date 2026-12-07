**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_fem_wind_foundation_mt_c.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_c` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mt_c
- **Paquete:** `formuladora_fem_wind_foundation_mt_c.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `7700d64c39b9f7bf18072a3ca2398379d9b0bd3dab18dd383dee304088da8091`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diámetro inferior de la zapata circular |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espesor de borde perimetral de zapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura de la zona troncocónica de zapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical de torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidad de carga de vuelco (M/N) |
| **`out_Mt_c`** | `Mt_c` | `MN*m/m` | *(salida)* | Momento flector tangencial máximo por unidad de ancho (cara comprimida) |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fem_wind_foundation_mt_c.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | Salida `fmi2Real` (64-bit) (`MN*m/m`) | Salida 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.033358655` | `0.03335865` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.03718085` | `1.037181` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.75638066` | `1.756381` |
