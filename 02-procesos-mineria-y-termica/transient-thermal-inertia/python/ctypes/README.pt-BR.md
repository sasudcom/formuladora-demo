**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_transient_thermal_inertia_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `transient_thermal_inertia` — Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica
- **Arquivos:** `formuladora_transient_thermal_inertia_ctypes.py`, `formuladora_transient_thermal_inertia_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `dae8c65804392de60cbf54cdf0a8234b43030d5bb69b3fe56bdaeb421726ddf2`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_transient_thermal_inertia_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [294.31427], [14694.587], [200.5837])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | Saída `double` (`K`) | Saída 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |