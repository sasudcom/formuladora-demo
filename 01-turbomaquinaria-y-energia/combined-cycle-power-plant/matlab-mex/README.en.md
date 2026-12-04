**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_combined_cycle_plant.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `combined_cycle_plant` — Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)
- **Files:** `mex_formuladora_combined_cycle_plant.c`, `formuladora_combined_cycle_plant_matlab.m`, `formuladora_combined_cycle_plant.h`
- **Dossier SHA-256 Fingerprint:** `7d2731df812c3ed252751db22bd9cb598d67f3658c7be8ba856501d888efa51f`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_combined_cycle_plant_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_combined_cycle_plant_matlab.m');
[y, q] = mex_formuladora_combined_cycle_plant(1012.89, 19.4, 75.53, 49.69);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Ambient atmospheric pressure |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Ambient air temperature |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Ambient relative humidity |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Steam turbine exhaust vacuum pressure |
| **`out_PE`** | `PE` | `MW` | *(output)* | Net hourly electrical power output |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | `double` Output (`MW`) | 32-bit Output (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |