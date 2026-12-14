**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_gas_turbine_power_15k_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_power_15k` — Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)
- **Files:** `formuladora_gas_turbine_power_15k_ctypes.py`, `formuladora_gas_turbine_power_15k_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `7f9a3f1bd366ec8e16d76f2624688a5c25e8244e0226cc7b4cde8564770bc73f`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_gas_turbine_power_15k_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [1016], [27.628], [12.274], [1094])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | `double` Output (`MWh`) | 32-bit Output (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.395724` | `110.3957` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.684421` | `134.6844` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.661751` | `159.6618` |