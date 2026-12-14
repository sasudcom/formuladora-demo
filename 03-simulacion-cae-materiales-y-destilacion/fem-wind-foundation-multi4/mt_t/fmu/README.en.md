**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_fem_wind_foundation_mt_t.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mt_t` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mt_t
- **Package:** `formuladora_fem_wind_foundation_mt_t.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `8f0b4d627c45a0d9328e37573c515ed89f0b93aa475f7e7a234809a4816efe64`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Circular foundation base diameter |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Foundation perimeter edge thickness |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Foundation frustum zone height |
| `in_H3` | `H3` | `m` | `[0.792, 1.608]` | Foundation central pedestal height |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Wind-turbine vertical axial load |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Overturning load eccentricity (M/N) |
| **`out_Mt_t`** | `Mt_t` | `MN*m/m` | *(output)* | Peak tangential bending moment per unit width (tension face) |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fem_wind_foundation_mt_t.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_H3` [m], `in_N` [kN], `in_ecc` [m]) | `fmi2Real` Output (64-bit) (`MN*m/m`) | 32-bit Output (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20`, `in_H1=1.2`, `in_H2=2`, `in_H3=1.6`, `in_N=2000`, `in_ecc=26` | `-1.06982335` | `-1.069823` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_H3=0.8`, `in_N=2000`, `in_ecc=18` | `-0.563595848` | `-0.5635959` |
| **P90** | `in_Dbot=19.52819`, `in_H1=0.87827`, `in_H2=1.37375`, `in_H3=1.16383`, `in_N=2071.3077`, `in_ecc=0` | `0.046601789` | `0.04660179` |
