**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation — `formuladora_zema_hydraulic_testbench.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica
- **Pacote:** `formuladora_zema_hydraulic_testbench.fmu` (Padrão FMI 2.0 Co-Simulation, código C99 embarcado + binários compilados)
- **Impressão Digital SHA-256 do Dossiê:** `75cc9e58d6bcb861f9babe615e5a9f5669c1f13aed6079af53f70a22e60509fb`

---

## 1. Compatibilidade CAE e Simulação
- Compatível diretamente com **MATLAB/Simulink (FMU Import)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** e **FMPy** (`fmpy.simulate_fmu`).
- Exporta todos os 34 símbolos C exigidos pela especificação FMI 2.0 Co-Simulation, incluindo serialização completa de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), `<InitialUnknowns>` validado e saída inteira de diagnóstico `quality_code`.

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Pressão de recalque da bomba hidráulica principal |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Temperatura do reservatório de óleo hidráulico |
| **`out_P_elec`** | `P_elec` | `W` | *(saída)* | Potência elétrica ativa do motor de acionamento da bomba |

## 3. Exemplo Rápido com Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_zema_hydraulic_testbench.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_P_pump` [bar], `in_T_oil` [degC]) | Saída `fmi2Real` (64-bit) (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_T_oil=44.5547` | `2338.53822` | `2338.538` |
| **P50** | `in_P_pump=156.2591`, `in_T_oil=36.2562` | `2480.46368` | `2480.463` |
| **P90** | `in_P_pump=191.4866`, `in_T_oil=35.3358` | `2953.24728` | `2953.247` |
