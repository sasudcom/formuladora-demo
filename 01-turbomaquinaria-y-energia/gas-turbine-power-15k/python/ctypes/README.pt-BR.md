**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_gas_turbine_power_15k_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)
- **Arquivos:** `formuladora_gas_turbine_power_15k_ctypes.py`, `formuladora_gas_turbine_power_15k_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `56e29a3dda225a40ae2f67930111b7fe4df41e56ef3e3f46687e7a2b82200530`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_gas_turbine_power_15k_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [1016], [27.628], [12.274], [1094])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Saída `double` (`MWh`) | Saída 32-bit (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.381476` | `110.3815` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.716863` | `134.7169` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.189008` | `159.189` |