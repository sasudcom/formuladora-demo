**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_gas_turbine_co_kinetics_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape
- **Archivos:** `formuladora_gas_turbine_co_kinetics_ctypes.py`, `formuladora_gas_turbine_co_kinetics_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `ca2959ab3eaf1943593cd09ff425a76a4a66dbb665826b4b629f802eefba809f`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_gas_turbine_co_kinetics_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [95.714], [1084.7])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AH` [percent], `in_TIT` [degC]) | Salida `double` (`mg/m3`) | Salida 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.939930137` | `0.9399289` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.88520772` | `1.885208` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `5.52250232` | `5.522491` |