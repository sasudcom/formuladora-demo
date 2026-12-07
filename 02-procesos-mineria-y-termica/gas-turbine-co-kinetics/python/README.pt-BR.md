**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_gas_turbine_co_kinetics.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão
- **Módulo:** `formuladora_gas_turbine_co_kinetics.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `ca2959ab3eaf1943593cd09ff425a76a4a66dbb665826b4b629f802eefba809f`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AH` | `AH` | `percent` | `[26.777, 100.2]` | Umidade relativa ambiente |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustão na entrada da turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(saída)* | Concentração mássica de monóxido de carbono (CO) na exaustão |

## 3. Exemplo Rápido
```python
from formuladora_gas_turbine_co_kinetics import evaluate, init_state, step

y_val, q_code = evaluate(in_AH=95.714, in_TIT=1084.7)
print(f"Resultado = {y_val:.9g} [mg/m3] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AH` [percent], `in_TIT` [degC]) | Saída `float` 64-bit (`mg/m3`) | Referência 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.939930137` | `0.9399289` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.88520772` | `1.885208` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `5.52250232` | `5.522491` |
