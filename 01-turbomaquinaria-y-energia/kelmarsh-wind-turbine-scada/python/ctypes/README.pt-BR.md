**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_kelmarsh_wind_scada_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Arquivos:** `formuladora_kelmarsh_wind_scada_ctypes.py`, `formuladora_kelmarsh_wind_scada_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `ccc113ab043311e77d404a92410eb43750772e9bc42d42bfe32f31aef757cbad`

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
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `112.144922` | `112.1449` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `454.838531` | `454.8385` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1291.07362` | `1291.074` |