**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_pipe_pressure_drop.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `pipe_pressure_drop` — Industrial Piping — Frictional Pressure Drop Across Process Lines
- **Package:** `formuladora_pipe_pressure_drop.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `e0e076a1b397c950cc660d6b7b4135e547cd24c5599c75910138b8c76ed678b5`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.0820927, 0.199319]` | Pipe internal diameter |
| `in_L` | `L` | `m` | `[59.8831, 236.807]` | Pipe length |
| `in_Q` | `Q` | `m**3/s` | `[0.00236067, 0.124064]` | Volumetric flow rate |
| `in_epsilon` | `epsilon` | `m` | `[4.96346e-06, 0.000401615]` | Pipe wall roughness height |
| `in_mu` | `mu` | `Pa*s` | `[0.000526163, 0.00536211]` | Fluid dynamic viscosity |
| `in_rho` | `rho` | `kg/m**3` | `[876.771, 1065.91]` | Fluid density |
| **`out_delta_p`** | `delta_p` | `Pa` | *(output)* | Pressure drop along pipe |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_pipe_pressure_drop.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | `fmi2Real` Output (64-bit) (`Pa`) | 32-bit Output (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |
