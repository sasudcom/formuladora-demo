**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_centrifugal_pump_power.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `centrifugal_pump_power` — Industrial Centrifugal Pumps — Drive Electrical Power
- **Files:** `mex_formuladora_centrifugal_pump_power.c`, `formuladora_centrifugal_pump_power_matlab.m`, `formuladora_centrifugal_pump_power.h`
- **Dossier SHA-256 Fingerprint:** `d0408d6dd1bfb7719aae2a439dfb003c8b249f1f575acf0ff6b80dbacc842640`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_centrifugal_pump_power_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_centrifugal_pump_power_matlab.m');
[y, q] = mex_formuladora_centrifugal_pump_power(0.27515807, 0.094909044, 142982.18, 53.736723);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.227449, 0.480383]` | Impeller diameter |
| `in_Q` | `Q` | `m**3/s` | `[0.00429272, 0.709234]` | Volumetric flow through pump |
| `in_delta_p` | `delta_p` | `Pa` | `[8062.97, 583181]` | Pressure increase across pump |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Shaft rotation frequency |
| **`out_P_el`** | `P_el` | `W` | *(output)* | Electrical input power |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_n` [1/s]) | `double` Output (`W`) | 32-bit Output (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_n=27.160059` | `2228.43763` | `2228.438` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_n=53.736723` | `16982.4755` | `16982.47` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_n=56.312182` | `117242.544` | `117242.5` |