**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_mining_slurry_tms_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `mining_slurry_tms` — Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)
- **Archivos:** `formuladora_mining_slurry_tms_ctypes.py`, `formuladora_mining_slurry_tms_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `d2a2ac134fb80d413904bfc4f007b602a0200179072b071330717859f70f4b52`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_mining_slurry_tms_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [1077.472], [7.41057], [5.19248])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Salida `double` (`t/h`) | Salida 32-bit (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1658` |