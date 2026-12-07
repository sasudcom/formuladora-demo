**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_transient_thermal_inertia_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `transient_thermal_inertia` — Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica
- **Archivos:** `formuladora_transient_thermal_inertia_ctypes.py`, `formuladora_transient_thermal_inertia_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `0867f18cabab5f20a4140721498aaca5d5a9bcc957272774ba8bc2cd2e642ca2`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_transient_thermal_inertia_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [294.31427], [14694.587], [200.5837])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | Salida `double` (`K`) | Salida 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.509171` | `302.5092` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.476557` | `367.4766` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.152912` | `355.1529` |