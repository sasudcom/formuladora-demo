**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_chemical_reactor_cstr.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `chemical_reactor_cstr` — Chemical Processing — Continuous CSTR Molar Production Rate
- **Files:** `mex_formuladora_chemical_reactor_cstr.c`, `formuladora_chemical_reactor_cstr_matlab.m`, `formuladora_chemical_reactor_cstr.h`
- **Dossier SHA-256 Fingerprint:** `fd001d852146d408f2fa77eac223d7e2afa6e080b656d47239f830357354e9ff`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_chemical_reactor_cstr_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_chemical_reactor_cstr_matlab.m');
[y, q] = mex_formuladora_chemical_reactor_cstr(249.312, 64.1818, 109.429, 1.0688);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Inlet reactant molar concentration |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Volumetric liquid feed flow rate |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Reactor internal liquid temperature |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Active liquid holdup volume in vessel |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(output)* | Net product molar generation rate |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | `double` Output (`mol/s`) | 32-bit Output (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234068` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122798` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625737` | `0.5126257` |