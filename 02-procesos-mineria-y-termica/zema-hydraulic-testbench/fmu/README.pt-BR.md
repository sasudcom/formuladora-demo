**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation — `formuladora_zema_hydraulic_testbench.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica
- **Pacote:** `formuladora_zema_hydraulic_testbench.fmu` (Padrão FMI 2.0 Co-Simulation, código C99 embarcado + binários compilados)
- **Impressão Digital SHA-256 do Dossiê:** `87321ea68afee7145b5ef9b170b1b020cfefe7cf11d3b18b5d661c2158f5d956`

---

## 1. Compatibilidade CAE e Simulação
- Compatível diretamente com **MATLAB/Simulink (FMU Import)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** e **FMPy** (`fmpy.simulate_fmu`).
- Exporta todos os 34 símbolos C exigidos pela especificação FMI 2.0 Co-Simulation, incluindo serialização completa de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), `<InitialUnknowns>` validado e saída inteira de diagnóstico `quality_code`.

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Pressão de recalque da bomba hidráulica principal |
| `in_Q_cool` | `Q_cool` | `L/min` | `[8.9998, 10.2288]` | Vazão volumétrica do circuito secundário de resfriamento |
| **`out_P_elec`** | `P_elec` | `W` | *(saída)* | Potência elétrica ativa do motor de acionamento da bomba |

## 3. Exemplo Rápido com Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_zema_hydraulic_testbench.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_P_pump` [bar], `in_Q_cool` [L/min]) | Saída `fmi2Real` (64-bit) (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_cool=9.71975` | `2339.38024` | `2339.38` |
| **P50** | `in_P_pump=156.2591`, `in_Q_cool=10.17257` | `2483.85246` | `2483.852` |
| **P90** | `in_P_pump=191.4866`, `in_Q_cool=10.16547` | `2950.73574` | `2950.735` |
