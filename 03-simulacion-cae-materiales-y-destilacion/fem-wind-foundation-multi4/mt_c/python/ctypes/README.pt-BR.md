**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_fem_wind_foundation_mt_c_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_c` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mt_c
- **Arquivos:** `formuladora_fem_wind_foundation_mt_c_ctypes.py`, `formuladora_fem_wind_foundation_mt_c_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `7700d64c39b9f7bf18072a3ca2398379d9b0bd3dab18dd383dee304088da8091`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_fem_wind_foundation_mt_c_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [17], [1.6], [1], [2000], [18])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | Saída `double` (`MN*m/m`) | Saída 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.033358655` | `0.03335865` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.03718085` | `1.037181` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.75638066` | `1.756381` |