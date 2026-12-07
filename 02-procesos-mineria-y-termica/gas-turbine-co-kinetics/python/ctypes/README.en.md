**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_gas_turbine_co_kinetics_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Files:** `formuladora_gas_turbine_co_kinetics_ctypes.py`, `formuladora_gas_turbine_co_kinetics_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `ca2959ab3eaf1943593cd09ff425a76a4a66dbb665826b4b629f802eefba809f`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_gas_turbine_co_kinetics_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [95.714], [1084.7])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_AH` [percent], `in_TIT` [degC]) | `double` Output (`mg/m3`) | 32-bit Output (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.939930137` | `0.9399289` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.88520772` | `1.885208` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `5.52250232` | `5.522491` |