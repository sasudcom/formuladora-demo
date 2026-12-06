**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_gas_turbine_co_kinetics.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Module:** `formuladora_gas_turbine_co_kinetics.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AH` | `AH` | `percent` | `[26.777, 100.2]` | Ambient relative humidity |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Turbine inlet combustion temperature |
| **`out_CO`** | `CO` | `mg/m3` | *(output)* | Exhaust Carbon Monoxide mass concentration |

## 3. Quick Start
```python
from formuladora_gas_turbine_co_kinetics import evaluate, init_state, step

y_val, q_code = evaluate(in_AH=95.714, in_TIT=1084.7)
print(f"Output = {y_val:.9g} [mg/m3] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_AH` [percent], `in_TIT` [degC]) | 64-bit `float` Output (`mg/m3`) | 32-bit Reference (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.844944719` | `0.8449454` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.97949542` | `1.979497` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `4.99301621` | `4.992998` |
