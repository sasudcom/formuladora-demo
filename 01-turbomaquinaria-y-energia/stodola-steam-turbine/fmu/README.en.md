**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_stodola_steam_turbine.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `stodola_steam_turbine` — Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)
- **Package:** `formuladora_stodola_steam_turbine.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `6bdca9c28dcabed91cc2473fd0a68c3563ac95ab30fd414c8f3b794e04a6e5c2`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `Pa` | `[390042, 1.6048e+06]` | Canal anónimo x1 |
| `in_x2` | `x2` | `Pa` | `[43859.5, 1.26563e+06]` | Canal anónimo x2 |
| `in_x3` | `x3` | `kg/m3` | `[3.4013, 14.1031]` | Canal anónimo x3 |
| `in_x4` | `x4` | `m2` | `[0.000765893, 0.00452802]` | Canal anónimo x4 |
| **`out_y`** | `y` | `kg/s` | *(output)* | Objetivo anónimo y |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_stodola_steam_turbine.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | `fmi2Real` Output (64-bit) (`kg/s`) | 32-bit Output (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36457746` | `1.364578` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42848937` | `3.42849` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35418074` | `6.354181` |
