**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_mining_slurry_tms.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `mining_slurry_tms` — Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)
- **Module:** `formuladora_mining_slurry_tms.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `ed5a3071f0a74f52f43ca274dd6453d02f74ed0fabb08f1909b330d66ff85e73`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Volumetric slurry flow rate |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Water-compensated vertical loop differential pressure |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Horizontal straight-pipe frictional pressure drop |
| **`out_TMS`** | `TMS` | `t/h` | *(output)* | Dry solids mass tonnage rate |

## 3. Quick Start
```python
from formuladora_mining_slurry_tms import evaluate, init_state, step

y_val, q_code = evaluate(in_Q_pulp=1077.472, in_dP_exc=7.41057, in_dP_fric=5.19248)
print(f"Output = {y_val:.9g} [t/h] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | 64-bit `float` Output (`t/h`) | 32-bit Reference (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423573` | `395.4236` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165763` | `730.1658` |
