**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_kelmarsh_wind_scada_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `kelmarsh_wind_scada` — Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve
- **Files:** `formuladora_kelmarsh_wind_scada_ctypes.py`, `formuladora_kelmarsh_wind_scada_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `bf9690737b95c2c60a21fc0ca7340a96ae9c662f7f949e0c9c71c789bf112b58`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_kelmarsh_wind_scada_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [15.04], [6.06016])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_amb` [degC], `in_v_wind` [m/s]) | `double` Output (`kW`) | 32-bit Output (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |