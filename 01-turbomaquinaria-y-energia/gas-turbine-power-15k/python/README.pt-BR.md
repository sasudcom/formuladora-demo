**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_gas_turbine_power_15k.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)
- **Módulo:** `formuladora_gas_turbine_power_15k.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `b3a95deab4ea7b79b1d75d4c0e97dd90add06df0bbc85fee5734f13ae57a5de1`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura do ar ambiente |
| `in_CDP` | `CDP` | `bar` | `[9.82334, 15.1331]` | Pressão de descarga do compressor |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de entrada da turbina |
| **`out_TEY`** | `TEY` | `MWh` | *(saída)* | Energia elétrica horária gerada |

## 3. Exemplo Rápido
```python
from formuladora_gas_turbine_power_15k import evaluate, init_state, step

y_val, q_code = evaluate(in_AP=1016, in_AT=27.628, in_CDP=12.274, in_TIT=1094)
print(f"Resultado = {y_val:.9g} [MWh] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Saída `float` 64-bit (`MWh`) | Referência 32-bit (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.381476` | `110.3815` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.716863` | `134.7169` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.189008` | `159.189` |
