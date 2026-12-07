**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_zema_hydraulic_testbench.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica
- **Módulo:** `formuladora_zema_hydraulic_testbench.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `75cc9e58d6bcb861f9babe615e5a9f5669c1f13aed6079af53f70a22e60509fb`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Pressão de recalque da bomba hidráulica principal |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Temperatura do reservatório de óleo hidráulico |
| **`out_P_elec`** | `P_elec` | `W` | *(saída)* | Potência elétrica ativa do motor de acionamento da bomba |

## 3. Exemplo Rápido
```python
from formuladora_zema_hydraulic_testbench import evaluate, init_state, step

y_val, q_code = evaluate(in_P_pump=156.2591, in_T_oil=36.2562)
print(f"Resultado = {y_val:.9g} [W] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_P_pump` [bar], `in_T_oil` [degC]) | Saída `float` 64-bit (`W`) | Referência 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_T_oil=44.5547` | `2338.53822` | `2338.538` |
| **P50** | `in_P_pump=156.2591`, `in_T_oil=36.2562` | `2480.46368` | `2480.463` |
| **P90** | `in_P_pump=191.4866`, `in_T_oil=35.3358` | `2953.24728` | `2953.247` |
