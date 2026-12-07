**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_concrete_strength_uci165_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `concrete_strength_uci165` — Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)
- **Arquivos:** `formuladora_concrete_strength_uci165_ctypes.py`, `formuladora_concrete_strength_uci165_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_concrete_strength_uci165_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [28], [149], [0], [236], [176])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Saída `double` (`MPa`) | Saída 32-bit (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727526` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604841` | `37.36048` |