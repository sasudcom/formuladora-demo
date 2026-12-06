**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_electric_motor_thermal.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `electric_motor_thermal` — Electrical Machines — Steady-State Winding Temperature Under Forced Convection
- **Module:** `formuladora_electric_motor_thermal.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_base` | `G_base` | `W/K` | `[13.3088, 30.045]` | Natural basal thermal conductance |
| `in_G_forced` | `G_forced` | `W/K` | `[8.84845, 24.0596]` | Nominal forced-air thermal conductance |
| `in_I` | `I` | `A` | `[19.0632, 107.292]` | RMS winding electrical current |
| `in_P_other` | `P_other` | `W` | `[32.3918, 285]` | Auxiliary iron and mechanical heat dissipation |
| `in_R_amb` | `R_amb` | `ohm` | `[0.100579, 0.343439]` | Winding electrical resistance at ambient temperature |
| `in_T_amb` | `T_amb` | `K` | `[277.151, 316.627]` | Ambient cooling air temperature |
| `in_alpha_R` | `alpha_R` | `1/K` | `[0.00376093, 0.00408973]` | Temperature coefficient of winding resistance |
| `in_v_air` | `v_air` | `m/s` | `[0.376148, 6.12306]` | Measured cooling air velocity |
| `in_v_rated` | `v_rated` | `m/s` | `[1.98594, 5.09963]` | Rated reference cooling air velocity |
| **`out_T_w`** | `T_w` | `K` | *(output)* | Steady-state stator winding temperature |

## 3. Quick Start
```python
from formuladora_electric_motor_thermal import evaluate, init_state, step

y_val, q_code = evaluate(in_G_base=18.562168, in_G_forced=15.859757, in_I=51.179722, in_P_other=114.2631, in_R_amb=0.16297017, in_T_amb=309.00746, in_alpha_R=0.0039378816, in_v_air=1.4011417, in_v_rated=2.5833302)
print(f"Output = {y_val:.9g} [K] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | 64-bit `float` Output (`K`) | 32-bit Reference (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.073612` | `301.0736` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `327.946864` | `327.9468` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.776377` | `374.7764` |
