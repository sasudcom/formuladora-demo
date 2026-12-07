**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_fem_wind_foundation_mr_t.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mr_t` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mr_t
- **Files:** `mex_formuladora_fem_wind_foundation_mr_t.c`, `formuladora_fem_wind_foundation_mr_t_matlab.m`, `formuladora_fem_wind_foundation_mr_t.h`
- **Dossier SHA-256 Fingerprint:** `04cadd92bee01b8d1c23a84566a4ded9ce0596db552cdb103b72a93e2851545a`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_fem_wind_foundation_mr_t_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_fem_wind_foundation_mr_t_matlab.m');
[y, q] = mex_formuladora_fem_wind_foundation_mr_t(23, 25, 0.8, 1.5, 2000, 18, 0.9);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Circular foundation base diameter |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Foundation soil elastic modulus |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Foundation perimeter edge thickness |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Foundation frustum zone height |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Wind-turbine vertical axial load |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Overturning load eccentricity (M/N) |
| `in_gammaG` | `gammaG` | `1` | `[0.898, 1.102]` | Permanent self-weight partial safety factor |
| **`out_Mr_t`** | `Mr_t` | `MN*m/m` | *(output)* | Peak radial bending moment per unit width (tension face) |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | `double` Output (`MN*m/m`) | 32-bit Output (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.49592693` | `-2.495927` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.54975739` | `-1.549757` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.170208278` | `0.1702083` |