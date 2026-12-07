**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_kelmarsh_wind_scada.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `kelmarsh_wind_scada` — Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve
- **Module:** `formuladora_kelmarsh_wind_scada.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `ccc113ab043311e77d404a92410eb43750772e9bc42d42bfe32f31aef757cbad`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | External ambient air temperature at nacelle |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Nacelle anemometer horizontal wind speed |
| **`out_P_act`** | `P_act` | `kW` | *(output)* | Active electrical power output at turbine terminals |

## 3. Quick Start
```python
from formuladora_kelmarsh_wind_scada import evaluate, init_state, step

y_val, q_code = evaluate(in_T_amb=15.04, in_v_wind=6.06016)
print(f"Output = {y_val:.9g} [kW] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_amb` [degC], `in_v_wind` [m/s]) | 64-bit `float` Output (`kW`) | 32-bit Reference (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `112.144922` | `112.1449` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `454.838531` | `454.8385` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1291.07362` | `1291.074` |
