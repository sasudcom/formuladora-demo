**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_gas_turbine_co_kinetics_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão
- **Arquivos:** `formuladora_gas_turbine_co_kinetics_ctypes.py`, `formuladora_gas_turbine_co_kinetics_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_gas_turbine_co_kinetics_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [95.714], [1084.7])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AH` [percent], `in_TIT` [degC]) | Saída `double` (`mg/m3`) | Saída 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.844944719` | `0.8449454` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.97949542` | `1.979497` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `4.99301621` | `4.992998` |