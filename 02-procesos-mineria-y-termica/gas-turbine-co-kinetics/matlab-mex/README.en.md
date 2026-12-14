**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_gas_turbine_co_kinetics.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Files:** `mex_formuladora_gas_turbine_co_kinetics.c`, `formuladora_gas_turbine_co_kinetics_matlab.m`, `formuladora_gas_turbine_co_kinetics.h`
- **Dossier SHA-256 Fingerprint:** `7ddfbb2fc5925baae3ab92bfe783f1847c3376b894e8bf873b4c871f1c24ac49`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_gas_turbine_co_kinetics_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_gas_turbine_co_kinetics_matlab.m');
[y, q] = mex_formuladora_gas_turbine_co_kinetics(1084.7);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Turbine inlet combustion temperature |
| **`out_CO`** | `CO` | `mg/m3` | *(output)* | Exhaust Carbon Monoxide mass concentration |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_TIT` [degC]) | `double` Output (`mg/m3`) | 32-bit Output (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_TIT=1099.9` | `1.06544425` | `1.06544` |
| **P50** | `in_TIT=1084.7` | `1.75163797` | `1.751636` |
| **P90** | `in_TIT=1047.3` | `6.24983041` | `6.249823` |