**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_concrete_strength_uci165_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `concrete_strength_uci165` — Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)
- **Archivos:** `formuladora_concrete_strength_uci165_ctypes.py`, `formuladora_concrete_strength_uci165_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `fcc860b1bd638c4b32d957db0d05580d706b2a990dee7a9d18a39915d05c816e`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_concrete_strength_uci165_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [28], [149], [0], [236], [176])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Salida `double` (`MPa`) | Salida 32-bit (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727525` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604846` | `37.36049` |