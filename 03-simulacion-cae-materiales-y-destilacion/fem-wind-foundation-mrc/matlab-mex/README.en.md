**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_fem_wind_foundation_mrc.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mrc` — CAE / 3D Finite Element Simulation — Circular Wind Foundation Radial Bending Moment
- **Files:** `mex_formuladora_fem_wind_foundation_mrc.c`, `formuladora_fem_wind_foundation_mrc_matlab.m`, `formuladora_fem_wind_foundation_mrc.h`
- **Dossier SHA-256 Fingerprint:** `7f3142f84da2f63961e396dcfbe84bf07b653232aef146d1d41f5553cc7c31f9`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_fem_wind_foundation_mrc_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_fem_wind_foundation_mrc_matlab.m');
[y, q] = mex_formuladora_fem_wind_foundation_mrc(20, 30000, 75, 1.6, 2000, 18);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Circular foundation base diameter |
| `in_Econc` | `Econc` | `MPa` | `[29930, 37070]` | Reinforced concrete elastic modulus |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Foundation soil elastic modulus |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Foundation perimeter edge thickness |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Wind-turbine vertical axial load |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Overturning load eccentricity (M/N) |
| **`out_Mr_c`** | `Mr_c` | `MN*m/m` | *(output)* | Peak radial bending moment per unit width (compression face) |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | `double` Output (`MN*m/m`) | 32-bit Output (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.0872119373` | `0.08721194` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.68454711` | `1.684547` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.77415425` | `2.774154` |