**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_combined_cycle_plant_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `combined_cycle_plant` — Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)
- **Files:** `formuladora_combined_cycle_plant_ctypes.py`, `formuladora_combined_cycle_plant_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `7d2731df812c3ed252751db22bd9cb598d67f3658c7be8ba856501d888efa51f`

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
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |