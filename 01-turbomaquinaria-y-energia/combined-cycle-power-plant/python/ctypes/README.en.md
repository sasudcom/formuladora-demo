**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_combined_cycle_plant_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `combined_cycle_plant` — Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)
- **Files:** `formuladora_combined_cycle_plant_ctypes.py`, `formuladora_combined_cycle_plant_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_combined_cycle_plant_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [1012.89], [19.4], [75.53], [49.69])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | `double` Output (`MW`) | 32-bit Output (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |