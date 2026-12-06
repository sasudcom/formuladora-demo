**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_zema_hydraulic_testbench.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `zema_hydraulic_testbench` — ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation
- **Module:** `formuladora_zema_hydraulic_testbench.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `7aae53bd0a8130122868e2d9aa2e3fcbdf74c7cdfae07fa2bf6156e526d686f4`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Primary hydraulic pump discharge pressure (PS1) |
| `in_Q_cool` | `Q_cool` | `L/min` | `[8.9998, 10.2288]` | Secondary cooling-filtration volumetric flow rate (FS2) |
| **`out_P_elec`** | `P_elec` | `W` | *(output)* | Active electrical power of main pump drive motor (EPS1) |

## 3. Quick Start
```python
from formuladora_zema_hydraulic_testbench import evaluate, init_state, step

y_val, q_code = evaluate(in_P_pump=156.2591, in_Q_cool=10.17257)
print(f"Output = {y_val:.9g} [W] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_P_pump` [bar], `in_Q_cool` [L/min]) | 64-bit `float` Output (`W`) | 32-bit Reference (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_cool=9.71975` | `2339.38024` | `2339.38` |
| **P50** | `in_P_pump=156.2591`, `in_Q_cool=10.17257` | `2483.85246` | `2483.852` |
| **P90** | `in_P_pump=191.4866`, `in_Q_cool=10.16547` | `2950.73574` | `2950.735` |
