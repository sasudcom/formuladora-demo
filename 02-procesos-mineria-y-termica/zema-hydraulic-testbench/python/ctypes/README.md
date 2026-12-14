**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_zema_hydraulic_testbench_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico
- **Archivos:** `formuladora_zema_hydraulic_testbench_ctypes.py`, `formuladora_zema_hydraulic_testbench_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_zema_hydraulic_testbench_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [156.2591], [7.83765], [36.2562])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_P_pump` [bar], `in_Q_work` [L/min], `in_T_oil` [degC]) | Salida `double` (`W`) | Salida 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_work=7.82873`, `in_T_oil=44.5547` | `2337.74524` | `2337.746` |
| **P50** | `in_P_pump=156.2591`, `in_Q_work=7.83765`, `in_T_oil=36.2562` | `2481.01632` | `2481.017` |
| **P90** | `in_P_pump=191.4866`, `in_Q_work=0.0013`, `in_T_oil=35.3358` | `2951.85363` | `2951.854` |