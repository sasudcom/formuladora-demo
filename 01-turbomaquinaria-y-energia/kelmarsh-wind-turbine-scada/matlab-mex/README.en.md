**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# MATLAB / Simulink MEX Integration Guide — `mex_formuladora_kelmarsh_wind_scada.c`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `kelmarsh_wind_scada` — Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve
- **Files:** `mex_formuladora_kelmarsh_wind_scada.c`, `formuladora_kelmarsh_wind_scada_matlab.m`, `formuladora_kelmarsh_wind_scada.h`
- **Dossier SHA-256 Fingerprint:** `bf9690737b95c2c60a21fc0ca7340a96ae9c662f7f949e0c9c71c789bf112b58`

---

## 1. Build & Self-Test in MATLAB / GNU Octave
Run `formuladora_kelmarsh_wind_scada_matlab.m` to compile the C99 MEX gateway and verify `P10 / P50 / P90` check vectors as well as empty `[]` array safety:
```matlab
run('formuladora_kelmarsh_wind_scada_matlab.m');
[y, q] = mex_formuladora_kelmarsh_wind_scada(15.04, 6.06016);
```
Supports both scalar stepping (preserving internal state in Simulink loops) and vectorized `N x 1` array evaluation.

## 2. Inputs & Validated Range
| MEX Input | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | External ambient air temperature at nacelle |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Nacelle anemometer horizontal wind speed |
| **`out_P_act`** | `P_act` | `kW` | *(output)* | Active electrical power output at turbine terminals |

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_amb` [degC], `in_v_wind` [m/s]) | `double` Output (`kW`) | 32-bit Output (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |