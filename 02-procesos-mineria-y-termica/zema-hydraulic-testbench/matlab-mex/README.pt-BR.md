**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_zema_hydraulic_testbench.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica
- **Arquivos:** `mex_formuladora_zema_hydraulic_testbench.c`, `formuladora_zema_hydraulic_testbench_matlab.m`, `formuladora_zema_hydraulic_testbench.h`
- **Impressão Digital SHA-256 do Dossiê:** `980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_zema_hydraulic_testbench_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_zema_hydraulic_testbench_matlab.m');
[y, q] = mex_formuladora_zema_hydraulic_testbench(156.2591, 7.83765, 36.2562);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Pressão de recalque da bomba hidráulica principal |
| `in_Q_work` | `Q_work` | `L/min` | `[0, 8.03066]` | Vazão volumétrica de óleo na linha de trabalho |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Temperatura do reservatório de óleo hidráulico |
| **`out_P_elec`** | `P_elec` | `W` | *(saída)* | Potência elétrica ativa do motor de acionamento da bomba |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_P_pump` [bar], `in_Q_work` [L/min], `in_T_oil` [degC]) | Saída `double` (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_work=7.82873`, `in_T_oil=44.5547` | `2337.74524` | `2337.746` |
| **P50** | `in_P_pump=156.2591`, `in_Q_work=7.83765`, `in_T_oil=36.2562` | `2481.01632` | `2481.017` |
| **P90** | `in_P_pump=191.4866`, `in_Q_work=0.0013`, `in_T_oil=35.3358` | `2951.85363` | `2951.854` |