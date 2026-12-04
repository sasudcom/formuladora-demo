**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_fem_wind_foundation_mt_c.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mt_c` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mt_c
- **Files:** `mex_formuladora_fem_wind_foundation_mt_c.c`, `formuladora_fem_wind_foundation_mt_c_matlab.m`, `formuladora_fem_wind_foundation_mt_c.h`
- **Dossier SHA-256 Fingerprint:** `aa3dbeef963d17b25991d7a31eebc6b6d08fd3118a19ac947a59c8a65f3fa229`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_fem_wind_foundation_mt_c_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_fem_wind_foundation_mt_c_matlab.m');
[y, q] = mex_formuladora_fem_wind_foundation_mt_c(17, 1.6, 1, 2000, 18);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Circular foundation base diameter |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Foundation perimeter edge thickness |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Foundation frustum zone height |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Wind-turbine vertical axial load |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Overturning load eccentricity (M/N) |
| **`out_Mt_c`** | `Mt_c` | `MN*m/m` | *(output)* | Peak tangential bending moment per unit width (compression face) |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | `double` Output (`MN*m/m`) | 32-bit Output (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.0272733346` | `0.02727334` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.06260238` | `1.062602` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.72831301` | `1.728313` |