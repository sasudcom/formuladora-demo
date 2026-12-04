**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_nasa_airfoil_ml_distilled_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `nasa_airfoil_ml_distilled` — ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Files:** `formuladora_nasa_airfoil_ml_distilled_ctypes.py`, `formuladora_nasa_airfoil_ml_distilled_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `fe2eba06be826bcdbda067602acc190a650fc90475390ead2584f5198ff16756`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_nasa_airfoil_ml_distilled_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [71.3], [4], [0.2286], [0.00400603], [500])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | `double` Output (`dB`) | 32-bit Output (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.992097` | `121.9921` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `130.986371` | `130.9864` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `128.337103` | `128.3371` |