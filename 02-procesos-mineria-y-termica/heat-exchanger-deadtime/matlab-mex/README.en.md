**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_heat_exchanger_deadtime.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `heat_exchanger_deadtime` — Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)
- **Files:** `mex_formuladora_heat_exchanger_deadtime.c`, `formuladora_heat_exchanger_deadtime_matlab.m`, `formuladora_heat_exchanger_deadtime.h`
- **Dossier SHA-256 Fingerprint:** `26ce1db97af5c203168eb59dcd48a2acad762a289ee9751c2d3c39075716f1f2`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_heat_exchanger_deadtime_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_heat_exchanger_deadtime_matlab.m');
[y, q] = mex_formuladora_heat_exchanger_deadtime(24.6576, 126.7457, 6.04523, 4.89257);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_cold_in` | `T_cold_in` | `degC` | `[20.1187, 27.9085]` | Cold utility inlet temperature |
| `in_T_hot_in` | `T_hot_in` | `degC` | `[116.846, 158.879]` | Upstream hot process fluid temperature |
| `in_m_dot_cold` | `m_dot_cold` | `kg/s` | `[5.17085, 8.43991]` | Cold utility mass flow |
| `in_m_dot_hot` | `m_dot_hot` | `kg/s` | `[1.87058, 6.62816]` | Upstream hot process fluid mass flow |
| **`out_Q_duty`** | `Q_duty` | `kW` | *(output)* | Net exchanged thermal power duty |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | `double` Output (`kW`) | 32-bit Output (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1032.24784` | `1032.247` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1597.56572` | `1597.566` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2132.95845` | `2132.958` |