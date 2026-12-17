**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo C99 Python `ctypes` (Flota) — `formuladora_fleet_r2_br_pvgen_solar_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Archivos / Files:** `formuladora_fleet_r2_br_pvgen_solar_ctypes.py`, `formuladora_fleet_r2_br_pvgen_solar_ctypes.c` + native shared library (`.dll` / `.so`)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Evaluación Escalar y por Lotes en C99 desde Python
```python
from formuladora_fleet_r2_br_pvgen_solar_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs, sh = eval_batch(lib, [631.778], [15525.5], [2.5e+06], y_meas_plant=None)
print(ys, qs, sh)
```
- Cada `kappa_<campo>` acepta un escalar `float` (un solo activo) o una secuencia de longitud `N` (evaluación multi-activo vectorizada en C99).

## 2. Parámetros Latentes por Activo (`kappa_m`)
*Ley homogénea universal (`p_s = 0`): sin parámetros locales por activo; todas las máquinas comparten las constantes universales de clase.*

## 3. Vectores Deterministas Producto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Salida 64-bit (`W`) | Salida 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Comisionamiento de Activos Nuevos (`kappa_m`)
Calibre `kappa_m` para una máquina nueva (few-shot SCADA o zero-shot de placa) y obtenga los bloques listos para pegar:
```bash
el flujo de comisionamiento de flota de Formuladora
```
