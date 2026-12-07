**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation — `formuladora_pipe_pressure_drop.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `pipe_pressure_drop` — Tubulações Industriais — Perda de Carga em Linhas de Processo
- **Pacote:** `formuladora_pipe_pressure_drop.fmu` (Padrão FMI 2.0 Co-Simulation, código C99 embarcado + binários compilados)
- **Impressão Digital SHA-256 do Dossiê:** `e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4`

---

## 1. Compatibilidade CAE e Simulação
- Compatível diretamente com **MATLAB/Simulink (FMU Import)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** e **FMPy** (`fmpy.simulate_fmu`).
- Exporta todos os 34 símbolos C exigidos pela especificação FMI 2.0 Co-Simulation, incluindo serialização completa de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), `<InitialUnknowns>` validado e saída inteira de diagnóstico `quality_code`.

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.0820927, 0.199319]` | Diâmetro interno da tubulação |
| `in_L` | `L` | `m` | `[59.8831, 236.807]` | Comprimento do trecho de tubulação |
| `in_Q` | `Q` | `m**3/s` | `[0.00236067, 0.124064]` | Vazão volumétrica |
| `in_epsilon` | `epsilon` | `m` | `[4.96346e-06, 0.000401615]` | Altura de rugosidade absoluta da parede da tubulação |
| `in_mu` | `mu` | `Pa*s` | `[0.000526163, 0.00536211]` | Viscosidade dinâmica do fluido |
| `in_rho` | `rho` | `kg/m**3` | `[876.771, 1065.91]` | Massa específica do fluido |
| **`out_delta_p`** | `delta_p` | `Pa` | *(saída)* | Perda de carga ao longo da tubulação |

## 3. Exemplo Rápido com Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_pipe_pressure_drop.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | Saída `fmi2Real` (64-bit) (`Pa`) | Saída 32-bit (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |
