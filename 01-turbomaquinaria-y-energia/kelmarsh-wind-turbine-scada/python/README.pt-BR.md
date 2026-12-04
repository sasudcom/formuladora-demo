**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_kelmarsh_wind_scada.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Módulo:** `formuladora_kelmarsh_wind_scada.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `ead4c400cba0b16f50f80e5931d5b5d64dc0d887cd8fe38a7697edfc5ddac8d0`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | Temperatura do ar ambiente externo na nacele |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Velocidade horizontal do vento no anemômetro da nacele |
| **`out_P_act`** | `P_act` | `kW` | *(saída)* | Potência elétrica ativa nos terminais do aerogerador |

## 3. Exemplo Rápido
```python
from formuladora_kelmarsh_wind_scada import evaluate, init_state, step

y_val, q_code = evaluate(in_T_amb=15.04, in_v_wind=6.06016)
print(f"Resultado = {y_val:.9g} [kW] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Saída `float` 64-bit (`kW`) | Referência 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |
