**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Uso do Módulo Python — `formuladora_fem_wind_foundation_mr_t.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_t` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mr_t
- **Módulo:** `formuladora_fem_wind_foundation_mr_t.py` (biblioteca padrão Python 3.10+, zero dependências externas)
- **Impressão Digital SHA-256 do Dossiê:** `f23bbbba7dcc7f2f35152367b0e7283037df784e5819d987bb66caf702919b67`

---

## 1. Aplicação Científica e Industrial
Ideal para planilhas e rotinas de caracterização laboratorial, análises de sensibilidade em lote, *notebooks* técnicos ou microsserviços em nuvem (Cloud Run / FastAPI).

## 2. Argumentos e Unidades
| Argumento Python | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diâmetro inferior da sapata circular |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Módulo de elasticidade do solo de fundação |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espessura da borda perimetral da sapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura da zona tronco-cônica da sapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical da torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidade da carga de tombamento (M/N) |
| `in_gammaG` | `gammaG` | `1` | `[0.898, 1.102]` | Fator parcial de peso próprio permanente |
| **`out_Mr_t`** | `Mr_t` | `MN*m/m` | *(saída)* | Momento fletor radial máximo por unidade de largura (face tracionada) |

## 3. Exemplo Rápido
```python
from formuladora_fem_wind_foundation_mr_t import evaluate, init_state, step

y_val, q_code = evaluate(in_Dbot=23, in_Esoil=25, in_H1=0.8, in_H2=1.5, in_N=2000, in_ecc=18, in_gammaG=0.9)
print(f"Resultado = {y_val:.9g} [MN*m/m] | quality_code = {q_code}")
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Saída `float` 64-bit (`MN*m/m`) | Referência 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.48845363` | `-2.488454` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.56568809` | `-1.565688` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.185310338` | `0.1853103` |
