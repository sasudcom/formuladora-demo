**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_fem_wind_foundation_mt_c_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mt_c` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mt_c
- **Files:** `formuladora_fem_wind_foundation_mt_c_ctypes.py`, `formuladora_fem_wind_foundation_mt_c_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `aa3dbeef963d17b25991d7a31eebc6b6d08fd3118a19ac947a59c8a65f3fa229`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_fem_wind_foundation_mt_c_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [17], [1.6], [1], [2000], [18])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | `double` Output (`MN*m/m`) | 32-bit Output (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.0272733346` | `0.02727334` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.06260238` | `1.062602` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.72831301` | `1.728313` |