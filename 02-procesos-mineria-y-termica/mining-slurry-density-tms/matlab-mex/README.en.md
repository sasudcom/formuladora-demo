**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_mining_slurry_tms.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `mining_slurry_tms` — Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)
- **Files:** `mex_formuladora_mining_slurry_tms.c`, `formuladora_mining_slurry_tms_matlab.m`, `formuladora_mining_slurry_tms.h`
- **Dossier SHA-256 Fingerprint:** `f345828231bca4052594ed63c864a56c9d98b26c18232faed864a631bb9db343`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_mining_slurry_tms_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_mining_slurry_tms_matlab.m');
[y, q] = mex_formuladora_mining_slurry_tms(1077.472, 7.41057, 5.19248);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Volumetric slurry flow rate |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Water-compensated vertical loop differential pressure |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Horizontal straight-pipe frictional pressure drop |
| **`out_TMS`** | `TMS` | `t/h` | *(output)* | Dry solids mass tonnage rate |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | `double` Output (`t/h`) | 32-bit Output (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |