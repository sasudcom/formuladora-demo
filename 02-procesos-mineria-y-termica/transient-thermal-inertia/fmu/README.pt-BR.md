**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation — `formuladora_transient_thermal_inertia.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `transient_thermal_inertia` — Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica
- **Pacote:** `formuladora_transient_thermal_inertia.fmu` (Padrão FMI 2.0 Co-Simulation, código C99 embarcado + binários compilados)
- **Impressão Digital SHA-256 do Dossiê:** `d2a69325204168a5c656be0a4107eb5fb323b38918630eb6ebccbb46fe45796c`

---

## 1. Compatibilidade CAE e Simulação
- Compatível diretamente com **MATLAB/Simulink (FMU Import)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** e **FMPy** (`fmpy.simulate_fmu`).
- Exporta todos os 34 símbolos C exigidos pela especificação FMI 2.0 Co-Simulation, incluindo serialização completa de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), `<InitialUnknowns>` validado e saída inteira de diagnóstico `quality_code`.

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(saída)* | Objetivo anónimo y |

## 3. Exemplo Rápido com Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_transient_thermal_inertia.fmu", stop_time=25, step_size=5)
print(res[-1])
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | Saída `fmi2Real` (64-bit) (`K`) | Saída 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |

### Sequência Dinâmica de Comissionamento (Degrau `P10 -> P90`, `dt = 5 s`)
| Ciclo `k` | `reset` | Perfil de Entrada | Saída Esperada 64-bit (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.543315` |
| `1` | `FALSE` | `P90` | `304.623899` |
| `2` | `FALSE` | `P90` | `307.543288` |
| `3` | `FALSE` | `P90` | `310.293974` |
| `4` | `FALSE` | `P90` | `312.885707` |
