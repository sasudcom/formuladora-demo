**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_transient_thermal_inertia.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `transient_thermal_inertia` — Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia
- **Module:** `formuladora_transient_thermal_inertia.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `8e92c1c4ce184573c6bb61bfcc1e13d2ece46708cc7cae913209e6b7c4e3cd5b`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(output)* | Objetivo anónimo y |

## 3. Quick Start
```python
from formuladora_transient_thermal_inertia import init_state, step

st = init_state()
y_val, q_code = step(st, in_x1=294.31427, in_x2=14694.587, in_x3=200.5837, dt_scan_s=5)
print(f"Output = {y_val:.9g} [K] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | 64-bit `float` Output (`K`) | 32-bit Reference (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |

### Multi-Step Dynamic Commissioning Sequence (`P10 -> P90` Step, `dt = 5 s`)
| Step `k` | `reset` | Input Profile | Expected 64-bit Output (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.543315` |
| `1` | `FALSE` | `P90` | `304.623899` |
| `2` | `FALSE` | `P90` | `307.543288` |
| `3` | `FALSE` | `P90` | `310.293974` |
| `4` | `FALSE` | `P90` | `312.885707` |
