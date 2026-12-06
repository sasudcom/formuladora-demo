**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia da Ponte Nativa Python `ctypes` — `formuladora_centrifugal_pump_power_ctypes.py`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriais — Potência Elétrica de Acionamento
- **Arquivos:** `formuladora_centrifugal_pump_power_ctypes.py`, `formuladora_centrifugal_pump_power_ctypes.c` + biblioteca nativa compilada (`.dll` / `.so`)
- **Impressão Digital SHA-256 do Dossiê:** `a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa`

---

## 1. Avaliação Vetorial Nativa em C99 a partir do Python
```python
from formuladora_centrifugal_pump_power_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [0.27515807], [0.094909044], [142982.18], [0.0038454819], [53.736723], [945.28459])
print(ys, qs)
```
Valida automaticamente comprimentos iguais entre todas as colunas antes de invocar a rotina C99.

## 2. Vetores de Verificação Determinística
| Quantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | Saída `double` (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2251.98447` | `2251.984` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17270.7409` | `17270.74` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `115253.225` | `115253.2` |