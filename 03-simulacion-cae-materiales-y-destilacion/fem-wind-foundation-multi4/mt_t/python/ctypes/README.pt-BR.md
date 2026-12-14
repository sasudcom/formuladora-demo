**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_fem_wind_foundation_mt_t_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_t` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mt_t
- **Arquivos:** `formuladora_fem_wind_foundation_mt_t_ctypes.py`, `formuladora_fem_wind_foundation_mt_t_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `8f0b4d627c45a0d9328e37573c515ed89f0b93aa475f7e7a234809a4816efe64`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_fem_wind_foundation_mt_t_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [17], [1.6], [1], [0.8], [2000], [18])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_H3` [m], `in_N` [kN], `in_ecc` [m]) | Saída `double` (`MN*m/m`) | Saída 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20`, `in_H1=1.2`, `in_H2=2`, `in_H3=1.6`, `in_N=2000`, `in_ecc=26` | `-1.06982335` | `-1.069823` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_H3=0.8`, `in_N=2000`, `in_ecc=18` | `-0.563595848` | `-0.5635959` |
| **P90** | `in_Dbot=19.52819`, `in_H1=0.87827`, `in_H2=1.37375`, `in_H3=1.16383`, `in_N=2071.3077`, `in_ecc=0` | `0.046601789` | `0.04660179` |