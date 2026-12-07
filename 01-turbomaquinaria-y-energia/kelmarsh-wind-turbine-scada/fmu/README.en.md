**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_kelmarsh_wind_scada.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `kelmarsh_wind_scada` — Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve
- **Package:** `formuladora_kelmarsh_wind_scada.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `ccc113ab043311e77d404a92410eb43750772e9bc42d42bfe32f31aef757cbad`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | External ambient air temperature at nacelle |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Nacelle anemometer horizontal wind speed |
| **`out_P_act`** | `P_act` | `kW` | *(output)* | Active electrical power output at turbine terminals |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_kelmarsh_wind_scada.fmu", stop_time=3000, step_size=600)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_amb` [degC], `in_v_wind` [m/s]) | `fmi2Real` Output (64-bit) (`kW`) | 32-bit Output (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `112.144922` | `112.1449` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `454.838531` | `454.8385` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1291.07362` | `1291.074` |
