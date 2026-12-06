**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_zema_hydraulic_testbench.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `zema_hydraulic_testbench` — ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation
- **Package:** `formuladora_zema_hydraulic_testbench.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `87321ea68afee7145b5ef9b170b1b020cfefe7cf11d3b18b5d661c2158f5d956`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Primary hydraulic pump discharge pressure (PS1) |
| `in_Q_cool` | `Q_cool` | `L/min` | `[8.9998, 10.2288]` | Secondary cooling-filtration volumetric flow rate (FS2) |
| **`out_P_elec`** | `P_elec` | `W` | *(output)* | Active electrical power of main pump drive motor (EPS1) |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_zema_hydraulic_testbench.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_P_pump` [bar], `in_Q_cool` [L/min]) | `fmi2Real` Output (64-bit) (`W`) | 32-bit Output (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_cool=9.71975` | `2339.38024` | `2339.38` |
| **P50** | `in_P_pump=156.2591`, `in_Q_cool=10.17257` | `2483.85246` | `2483.852` |
| **P90** | `in_P_pump=191.4866`, `in_Q_cool=10.16547` | `2950.73574` | `2950.735` |
