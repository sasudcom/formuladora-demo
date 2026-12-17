**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa C99 Python `ctypes` (Frota) — `formuladora_fleet_r5_eth_exp_compressors_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Archivos / Files:** `formuladora_fleet_r5_eth_exp_compressors_ctypes.py`, `formuladora_fleet_r5_eth_exp_compressors_ctypes.c` + native shared library (`.dll` / `.so`)
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Avaliação Escalar e em Lote em C99 a partir do Python
```python
from formuladora_fleet_r5_eth_exp_compressors_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs, sh = eval_batch(lib, [3.0131], [15.6339], [56.725], kappa_c_cl=0.0338438, y_meas_plant=None)
print(ys, qs, sh)
```
- Cada `kappa_<campo>` aceita um escalar `float` (um único ativo) ou uma sequência de comprimento `N` (avaliação multi-ativo vetorizada em C99).

## 2. Parâmetros Latentes por Ativo (`kappa_m`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 3. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`1`) | Saída 32-bit (`1`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_cl=0.0237747` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.607843798` | `0.6078438` |
| **K_MIN_P50** | `c_cl=0.0237747` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.822880503` | `0.8228805` |
| **K_MIN_P90** | `c_cl=0.0237747` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.833394101` | `0.8333942` |
| **K_MED_P10** | `c_cl=0.0338438` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.528719715` | `0.5287197` |
| **K_MED_P50** | `c_cl=0.0338438` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.781938069` | `0.7819381` |
| **K_MED_P90** | `c_cl=0.0338438` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.80885086` | `0.8088509` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
