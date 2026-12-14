**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración FMI 2.0 Co-Simulation — `formuladora_fem_wind_foundation_mr_c.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_c` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mr_c
- **Paquete:** `formuladora_fem_wind_foundation_mr_c.fmu` (Estándar FMI 2.0 Co-Simulation con fuentes C99 + binarios compilados)
- **Huella SHA-256 del Expediente:** `6cce0cd49d212710b4f957856704d3eb1ca4f8cc14fcabc27b0456e0da64dfac`

---

## 1. Compatibilidad CAE y Simulación de Sistemas
- Importación directa en **MATLAB/Simulink (bloque FMU)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** y **FMPy** (`fmpy.simulate_fmu`).
- Exporta los 34 símbolos C exigidos por el estándar FMI 2.0 Co-Simulation, incluyendo serialización exacta de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), bloque `<InitialUnknowns>` verificado y código entero de diagnóstico `quality_code`.

## 2. Puertos FMI (`modelDescription.xml`)
| Variable FMI | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diámetro inferior de la zapata circular |
| `in_Econc` | `Econc` | `MPa` | `[29930, 37070]` | Módulo elástico del hormigón armado |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Módulo elástico del suelo de cimentación |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espesor de borde perimetral de zapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical de torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidad de carga de vuelco (M/N) |
| **`out_Mr_c`** | `Mr_c` | `MN*m/m` | *(salida)* | Momento flector radial máximo por unidad de ancho (cara comprimida) |

## 3. Ejemplo Rápido con Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fem_wind_foundation_mr_c.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Salida `fmi2Real` (64-bit) (`MN*m/m`) | Salida 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.09907415` | `0.09907416` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.67699433` | `1.676994` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.78955608` | `2.789556` |
