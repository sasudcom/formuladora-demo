**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_combined_cycle_plant.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `combined_cycle_plant` — Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)
- **Módulo:** `formuladora_combined_cycle_plant.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura do ar ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Umidade relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Pressão de vácuo de exaustão da turbina a vapor |
| **`out_PE`** | `PE` | `MW` | *(saída)* | Potência elétrica líquida horária gerada |

## 3. Exemplo Rápido
```python
from formuladora_combined_cycle_plant import evaluate, init_state, step

y_val, q_code = evaluate(in_AP=1012.89, in_AT=19.4, in_RH=75.53, in_V=49.69)
print(f"Resultado = {y_val:.9g} [MW] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Saída `float` 64-bit (`MW`) | Referência 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |
