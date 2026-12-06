**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_stodola_steam_turbine_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `stodola_steam_turbine` — Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)
- **Archivos:** `formuladora_stodola_steam_turbine_ctypes.py`, `formuladora_stodola_steam_turbine_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `c709965a4edf19608252e96f1de297091c58d3e5b1d75cd7ce6257ea57203aef`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_stodola_steam_turbine_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [436297.43], [351468.01], [9.7164864], [0.0041355656])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | Salida `double` (`kg/s`) | Salida 32-bit (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |