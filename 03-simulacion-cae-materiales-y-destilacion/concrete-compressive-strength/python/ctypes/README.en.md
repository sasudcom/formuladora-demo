**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_concrete_strength_uci165_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `concrete_strength_uci165` — Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)
- **Files:** `formuladora_concrete_strength_uci165_ctypes.py`, `formuladora_concrete_strength_uci165_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_concrete_strength_uci165_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [28], [149], [0], [236], [176])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | `double` Output (`MPa`) | 32-bit Output (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727526` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604841` | `37.36048` |