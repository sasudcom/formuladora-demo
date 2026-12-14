**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_gas_turbine_power_15k.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_power_15k` — Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)
- **Files:** `mex_formuladora_gas_turbine_power_15k.c`, `formuladora_gas_turbine_power_15k_matlab.m`, `formuladora_gas_turbine_power_15k.h`
- **Dossier SHA-256 Fingerprint:** `7f9a3f1bd366ec8e16d76f2624688a5c25e8244e0226cc7b4cde8564770bc73f`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_gas_turbine_power_15k_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_gas_turbine_power_15k_matlab.m');
[y, q] = mex_formuladora_gas_turbine_power_15k(1016, 27.628, 12.274, 1094);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Ambient atmospheric pressure |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Ambient air temperature |
| `in_CDP` | `CDP` | `bar` | `[9.82334, 15.1331]` | Compressor discharge pressure |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Turbine inlet temperature |
| **`out_TEY`** | `TEY` | `MWh` | *(output)* | Hourly electrical energy output |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | `double` Output (`MWh`) | 32-bit Output (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.395724` | `110.3957` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.684421` | `134.6844` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.661751` | `159.6618` |