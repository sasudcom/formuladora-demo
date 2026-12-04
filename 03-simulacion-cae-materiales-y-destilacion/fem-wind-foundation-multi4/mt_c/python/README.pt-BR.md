**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_fem_wind_foundation_mt_c.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_c` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mt_c
- **Módulo:** `formuladora_fem_wind_foundation_mt_c.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `aa3dbeef963d17b25991d7a31eebc6b6d08fd3118a19ac947a59c8a65f3fa229`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diâmetro inferior da sapata circular |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espessura da borda perimetral da sapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura da zona tronco-cônica da sapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical da torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidade da carga de tombamento (M/N) |
| **`out_Mt_c`** | `Mt_c` | `MN*m/m` | *(saída)* | Momento fletor tangencial máximo por unidade de largura (face comprimida) |

## 3. Exemplo Rápido
```python
from formuladora_fem_wind_foundation_mt_c import evaluate, init_state, step

y_val, q_code = evaluate(in_Dbot=17, in_H1=1.6, in_H2=1, in_N=2000, in_ecc=18)
print(f"Resultado = {y_val:.9g} [MN*m/m] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | Saída `float` 64-bit (`MN*m/m`) | Referência 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.0272733346` | `0.02727334` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.06260238` | `1.062602` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.72831301` | `1.728313` |
