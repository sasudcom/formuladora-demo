**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_heat_exchanger_deadtime_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `heat_exchanger_deadtime` — Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)
- **Files:** `formuladora_heat_exchanger_deadtime_ctypes.py`, `formuladora_heat_exchanger_deadtime_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `81401064f933b426ce34ba6c20ea42b42da1d8fbc5f95e5c2c796571c3ca53b6`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_heat_exchanger_deadtime_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [24.6576], [126.7457], [6.04523], [4.89257])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | `double` Output (`kW`) | 32-bit Output (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1032.24784` | `1032.247` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1597.56572` | `1597.566` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2132.95845` | `2132.958` |