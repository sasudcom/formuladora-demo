**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Native C99 Python `ctypes` Fleet Bridge Guide — `formuladora_fleet_r2_br_pvgen_solar_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Archivos / Files:** `formuladora_fleet_r2_br_pvgen_solar_ctypes.py`, `formuladora_fleet_r2_br_pvgen_solar_ctypes.c` + native shared library (`.dll` / `.so`)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Scalar & Batch C99 Evaluation from Python
```python
from formuladora_fleet_r2_br_pvgen_solar_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs, sh = eval_batch(lib, [631.778], [15525.5], [2.5e+06], y_meas_plant=None)
print(ys, qs, sh)
```
- Each `kappa_<field>` accepts either a scalar `float` (single asset) or a length-`N` sequence (vectorized multi-asset C99 evaluation).

## 2. Per-Asset Latent Parameters (`kappa_m`)
*Universal homogeneous law (`p_s = 0`): no per-asset latent parameters; all units share frozen universal class constants.*

## 3. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`W`) | 32-bit Output (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
