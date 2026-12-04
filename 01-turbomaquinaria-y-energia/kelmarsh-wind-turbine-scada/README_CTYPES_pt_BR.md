# Guia da Ponte Nativa Python `ctypes` — `formuladora_kelmarsh_wind_scada_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Arquivos:** `formuladora_kelmarsh_wind_scada_ctypes.py`, `formuladora_kelmarsh_wind_scada_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `4c24b208e52c81a540140e0215d785c7711af28e4c9b8ca63ffe928271610800`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_kelmarsh_wind_scada_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [15.04], [6.06016])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Saída `double` (`kW`) | Saída 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |