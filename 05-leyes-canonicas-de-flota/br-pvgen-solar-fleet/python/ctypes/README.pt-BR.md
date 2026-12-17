**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa C99 Python `ctypes` (Frota) — `formuladora_fleet_r2_br_pvgen_solar_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Archivos / Files:** `formuladora_fleet_r2_br_pvgen_solar_ctypes.py`, `formuladora_fleet_r2_br_pvgen_solar_ctypes.c` + native shared library (`.dll` / `.so`)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Avaliação Escalar e em Lote em C99 a partir do Python
```python
from formuladora_fleet_r2_br_pvgen_solar_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs, sh = eval_batch(lib, [631.778], [15525.5], [2.5e+06], y_meas_plant=None)
print(ys, qs, sh)
```
- Cada `kappa_<campo>` aceita um escalar `float` (um único ativo) ou uma sequência de comprimento `N` (avaliação multi-ativo vetorizada em C99).

## 2. Parâmetros Latentes por Ativo (`kappa_m`)
*Lei homogênea universal (`p_s = 0`): não há parâmetros locais por ativo; todas as unidades compartilham as constantes universais de classe.*

## 3. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
