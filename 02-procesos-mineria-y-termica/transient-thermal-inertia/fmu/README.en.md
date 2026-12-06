**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_transient_thermal_inertia.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `transient_thermal_inertia` — Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia
- **Package:** `formuladora_transient_thermal_inertia.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `dae8c65804392de60cbf54cdf0a8234b43030d5bb69b3fe56bdaeb421726ddf2`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(output)* | Objetivo anónimo y |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_transient_thermal_inertia.fmu", stop_time=25, step_size=5)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | `fmi2Real` Output (64-bit) (`K`) | 32-bit Output (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |

### Multi-Step Dynamic Commissioning Sequence (`P10 -> P90` Step, `dt = 5 s`)
| Step `k` | `reset` | Input Profile | Expected 64-bit Output (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.543315` |
| `1` | `FALSE` | `P90` | `304.623899` |
| `2` | `FALSE` | `P90` | `307.543288` |
| `3` | `FALSE` | `P90` | `310.293974` |
| `4` | `FALSE` | `P90` | `312.885707` |
