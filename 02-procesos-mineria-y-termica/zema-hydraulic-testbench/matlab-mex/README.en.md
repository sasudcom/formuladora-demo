**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_zema_hydraulic_testbench.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `zema_hydraulic_testbench` — ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation
- **Files:** `mex_formuladora_zema_hydraulic_testbench.c`, `formuladora_zema_hydraulic_testbench_matlab.m`, `formuladora_zema_hydraulic_testbench.h`
- **Dossier SHA-256 Fingerprint:** `980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_zema_hydraulic_testbench_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_zema_hydraulic_testbench_matlab.m');
[y, q] = mex_formuladora_zema_hydraulic_testbench(156.2591, 7.83765, 36.2562);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Primary hydraulic pump discharge pressure (PS1) |
| `in_Q_work` | `Q_work` | `L/min` | `[0, 8.03066]` | Working-line volumetric oil flow rate (FS1) |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Hydraulic oil tank temperature (TS1) |
| **`out_P_elec`** | `P_elec` | `W` | *(output)* | Active electrical power of main pump drive motor (EPS1) |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_P_pump` [bar], `in_Q_work` [L/min], `in_T_oil` [degC]) | `double` Output (`W`) | 32-bit Output (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_work=7.82873`, `in_T_oil=44.5547` | `2337.74524` | `2337.746` |
| **P50** | `in_P_pump=156.2591`, `in_Q_work=7.83765`, `in_T_oil=36.2562` | `2481.01632` | `2481.017` |
| **P90** | `in_P_pump=191.4866`, `in_Q_work=0.0013`, `in_T_oil=35.3358` | `2951.85363` | `2951.854` |