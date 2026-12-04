**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_transient_thermal_inertia_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `transient_thermal_inertia` — Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia
- **Files:** `formuladora_transient_thermal_inertia_ctypes.py`, `formuladora_transient_thermal_inertia_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `8e92c1c4ce184573c6bb61bfcc1e13d2ece46708cc7cae913209e6b7c4e3cd5b`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_transient_thermal_inertia_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [294.31427], [14694.587], [200.5837])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | `double` Output (`K`) | 32-bit Output (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |