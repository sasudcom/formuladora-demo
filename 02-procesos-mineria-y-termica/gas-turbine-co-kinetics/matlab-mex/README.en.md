**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_gas_turbine_co_kinetics.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Files:** `mex_formuladora_gas_turbine_co_kinetics.c`, `formuladora_gas_turbine_co_kinetics_matlab.m`, `formuladora_gas_turbine_co_kinetics.h`
- **Dossier SHA-256 Fingerprint:** `160f60ef9d91d1a9c7eb36d3ddaf50bfa1c3e0d06cdbb5db3c0bfab3821bbf38`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_gas_turbine_co_kinetics_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_gas_turbine_co_kinetics_matlab.m');
[y, q] = mex_formuladora_gas_turbine_co_kinetics(1016.4, 13.615, 550.16, 132.57, 1084.7);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Ambient atmospheric pressure |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Ambient air temperature at compressor intake |
| `in_TAT` | `TAT` | `degC` | `[512.068, 550.992]` | Turbine exhaust temperature after expansion |
| `in_TEY` | `TEY` | `MWh` | `[99.4256, 175.354]` | Hourly net electrical energy yield |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Turbine inlet combustion temperature |
| **`out_CO`** | `CO` | `mg/m3` | *(output)* | Exhaust Carbon Monoxide mass concentration |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | `double` Output (`mg/m3`) | 32-bit Output (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |