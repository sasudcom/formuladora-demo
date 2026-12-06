**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Bridge Guide — `formuladora_zema_hydraulic_testbench_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `zema_hydraulic_testbench` — ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation
- **Files:** `formuladora_zema_hydraulic_testbench_ctypes.py`, `formuladora_zema_hydraulic_testbench_ctypes.c` + precompiled shared library (`.dll` / `.so`)
- **Dossier SHA-256 Fingerprint:** `87321ea68afee7145b5ef9b170b1b020cfefe7cf11d3b18b5d661c2158f5d956`

---

## 1. High-Throughput C99 Evaluation from Python
```python
from formuladora_zema_hydraulic_testbench_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [156.2591], [10.17257])
print(ys, qs)
```
Validates equal column lengths strictly prior to crossing the C ABI boundary.

## 2. Deterministic Verification Vectors
| Quantile | Inputs (`in_P_pump` [bar], `in_Q_cool` [L/min]) | `double` Output (`W`) | 32-bit Output (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_cool=9.71975` | `2339.38024` | `2339.38` |
| **P50** | `in_P_pump=156.2591`, `in_Q_cool=10.17257` | `2483.85246` | `2483.852` |
| **P90** | `in_P_pump=191.4866`, `in_Q_cool=10.16547` | `2950.73574` | `2950.735` |