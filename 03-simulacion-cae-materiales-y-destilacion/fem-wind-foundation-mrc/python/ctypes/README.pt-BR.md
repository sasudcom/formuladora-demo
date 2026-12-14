**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_fem_wind_foundation_mrc_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mrc` — Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular
- **Arquivos:** `formuladora_fem_wind_foundation_mrc_ctypes.py`, `formuladora_fem_wind_foundation_mrc_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `7f3142f84da2f63961e396dcfbe84bf07b653232aef146d1d41f5553cc7c31f9`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_fem_wind_foundation_mrc_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [20], [30000], [75], [1.6], [2000], [18])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Saída `double` (`MN*m/m`) | Saída 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.0872119373` | `0.08721194` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.68454711` | `1.684547` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.77415425` | `2.774154` |