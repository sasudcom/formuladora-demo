**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_heat_exchanger_deadtime_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `heat_exchanger_deadtime` — Processos Térmicos — Trocador de Calor com Tempo Morto em Tubulação (τ_d = 60 s)
- **Arquivos:** `formuladora_heat_exchanger_deadtime_ctypes.py`, `formuladora_heat_exchanger_deadtime_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `26ce1db97af5c203168eb59dcd48a2acad762a289ee9751c2d3c39075716f1f2`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_heat_exchanger_deadtime_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [24.6576], [126.7457], [6.04523], [4.89257])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | Saída `double` (`kW`) | Saída 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1032.24784` | `1032.247` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1597.56572` | `1597.566` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2132.95845` | `2132.958` |