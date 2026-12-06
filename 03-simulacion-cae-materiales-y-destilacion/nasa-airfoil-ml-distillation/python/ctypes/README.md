**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_nasa_airfoil_ml_distilled_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `nasa_airfoil_ml_distilled` — Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Archivos:** `formuladora_nasa_airfoil_ml_distilled_ctypes.py`, `formuladora_nasa_airfoil_ml_distilled_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `ad193d5037a0699cb7a12c12492e54fe40e8f23f19ba7ffe8535aaba9bbc578f`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_nasa_airfoil_ml_distilled_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [71.3], [4], [0.2286], [0.00400603], [500])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | Salida `double` (`dB`) | Salida 32-bit (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.992097` | `121.9921` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `130.986371` | `130.9864` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `128.337103` | `128.3371` |