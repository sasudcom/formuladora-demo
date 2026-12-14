**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_kelmarsh_wind_scada_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Archivos:** `formuladora_kelmarsh_wind_scada_ctypes.py`, `formuladora_kelmarsh_wind_scada_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `68e7b435dfe88bb8773f58e108051afebf42c41c7b019a5050acf172e6bfe5bb`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_kelmarsh_wind_scada_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [15.04], [6.06016])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Salida `double` (`kW`) | Salida 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `113.097161` | `113.0972` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `453.350393` | `453.3504` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1303.10696` | `1303.107` |