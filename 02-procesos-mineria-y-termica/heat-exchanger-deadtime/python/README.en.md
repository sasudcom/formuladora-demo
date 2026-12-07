**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_heat_exchanger_deadtime.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `heat_exchanger_deadtime` — Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)
- **Module:** `formuladora_heat_exchanger_deadtime.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `4e17782752405ba8b617e5deaa8d48f6460d5e81416396a8d176c929f87b86e8`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_cold_in` | `T_cold_in` | `degC` | `[20.1187, 27.9085]` | Cold utility inlet temperature |
| `in_T_hot_in` | `T_hot_in` | `degC` | `[116.846, 158.879]` | Upstream hot process fluid temperature |
| `in_m_dot_cold` | `m_dot_cold` | `kg/s` | `[5.17085, 8.43991]` | Cold utility mass flow |
| `in_m_dot_hot` | `m_dot_hot` | `kg/s` | `[1.87058, 6.62816]` | Upstream hot process fluid mass flow |
| **`out_Q_duty`** | `Q_duty` | `kW` | *(output)* | Net exchanged thermal power duty |

## 3. Quick Start
```python
from formuladora_heat_exchanger_deadtime import init_state, step

st = init_state()
y_val, q_code = step(st, in_T_cold_in=24.6576, in_T_hot_in=126.7457, in_m_dot_cold=6.04523, in_m_dot_hot=4.89257, dt_scan_s=10)
print(f"Output = {y_val:.9g} [kW] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | 64-bit `float` Output (`kW`) | 32-bit Reference (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1022.77803` | `1022.778` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1595.41024` | `1595.41` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2127.9379` | `2127.938` |

### Multi-Step Dynamic Commissioning Sequence (`P10 -> P90` Step, `dt = 10 s`)
| Step `k` | `reset` | Input Profile | Expected 64-bit Output (`kW`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `1022.77803` |
| `1` | `FALSE` | `P90` | `992.36011` |
| `2` | `FALSE` | `P90` | `992.36011` |
| `3` | `FALSE` | `P90` | `992.36011` |
| `4` | `FALSE` | `P90` | `992.36011` |
| `5` | `FALSE` | `P90` | `992.36011` |
| `6` | `FALSE` | `P90` | `992.36011` |
| `7` | `FALSE` | `P90` | `2125.21395` |
| `8` | `FALSE` | `P90` | `2127.9379` |
| `9` | `FALSE` | `P90` | `2127.9379` |
