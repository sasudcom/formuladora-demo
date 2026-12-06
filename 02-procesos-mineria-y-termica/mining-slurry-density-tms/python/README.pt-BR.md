**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_mining_slurry_tms.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `mining_slurry_tms` — Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)
- **Módulo:** `formuladora_mining_slurry_tms.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `f345828231bca4052594ed63c864a56c9d98b26c18232faed864a631bb9db343`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Vazão volumétrica de polpa |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Pressão diferencial em laço vertical compensada por água |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Perda de carga por atrito em trecho horizontal |
| **`out_TMS`** | `TMS` | `t/h` | *(saída)* | Tonelagem mássica horária de sólidos secos |

## 3. Exemplo Rápido
```python
from formuladora_mining_slurry_tms import evaluate, init_state, step

y_val, q_code = evaluate(in_Q_pulp=1077.472, in_dP_exc=7.41057, in_dP_fric=5.19248)
print(f"Resultado = {y_val:.9g} [t/h] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Saída `float` 64-bit (`t/h`) | Referência 32-bit (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |
