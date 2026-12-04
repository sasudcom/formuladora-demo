**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_centrifugal_pump_power.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `centrifugal_pump_power` — Industrial Centrifugal Pumps — Drive Electrical Power
- **Package:** `formuladora_centrifugal_pump_power.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `926c4a274fd96ac94f327e10616019acc96e769d4daf6fa68d8f1570b41fc919`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.227449, 0.480383]` | Impeller diameter |
| `in_Q` | `Q` | `m**3/s` | `[0.00429272, 0.709234]` | Volumetric flow through pump |
| `in_delta_p` | `delta_p` | `Pa` | `[8062.97, 583181]` | Pressure increase across pump |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Shaft rotation frequency |
| **`out_P_el`** | `P_el` | `W` | *(output)* | Electrical input power |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_centrifugal_pump_power.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_n` [1/s]) | `fmi2Real` Output (64-bit) (`W`) | 32-bit Output (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_n=27.160059` | `2228.43763` | `2228.438` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_n=53.736723` | `16982.4755` | `16982.47` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_n=56.312182` | `117242.544` | `117242.5` |
