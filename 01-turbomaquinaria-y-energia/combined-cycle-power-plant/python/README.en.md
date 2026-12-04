**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_combined_cycle_plant.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `combined_cycle_plant` — Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)
- **Module:** `formuladora_combined_cycle_plant.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `7d2731df812c3ed252751db22bd9cb598d67f3658c7be8ba856501d888efa51f`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Ambient atmospheric pressure |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Ambient air temperature |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Ambient relative humidity |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Steam turbine exhaust vacuum pressure |
| **`out_PE`** | `PE` | `MW` | *(output)* | Net hourly electrical power output |

## 3. Quick Start
```python
from formuladora_combined_cycle_plant import evaluate, init_state, step

y_val, q_code = evaluate(in_AP=1012.89, in_AT=19.4, in_RH=75.53, in_V=49.69)
print(f"Output = {y_val:.9g} [MW] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | 64-bit `float` Output (`MW`) | 32-bit Reference (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |
