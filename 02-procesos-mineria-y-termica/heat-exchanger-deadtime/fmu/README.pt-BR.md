**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation — `formuladora_heat_exchanger_deadtime.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `heat_exchanger_deadtime` — Processos Térmicos — Trocador de Calor com Tempo Morto em Tubulação (τ_d = 60 s)
- **Pacote:** `formuladora_heat_exchanger_deadtime.fmu` (Padrão FMI 2.0 Co-Simulation, código C99 embarcado + binários compilados)
- **Impressão Digital SHA-256 do Dossiê:** `ec67aa6ccae437cc0ca85a7f3ab67e15fa41bef8365648a715338e2ac88bd07c`

---

## 1. Compatibilidade CAE e Simulação
- Compatível diretamente com **MATLAB/Simulink (FMU Import)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** e **FMPy** (`fmpy.simulate_fmu`).
- Exporta todos os 34 símbolos C exigidos pela especificação FMI 2.0 Co-Simulation, incluindo serialização completa de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), `<InitialUnknowns>` validado e saída inteira de diagnóstico `quality_code`.

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_cold_in` | `T_cold_in` | `degC` | `[20.1187, 27.9085]` | Temperatura de entrada do fluido frio de utilidade |
| `in_T_hot_in` | `T_hot_in` | `degC` | `[116.846, 158.879]` | Temperatura de entrada do fluido de processo quente a montante |
| `in_m_dot_cold` | `m_dot_cold` | `kg/s` | `[5.17085, 8.43991]` | Vazão mássica do fluido frio de utilidade |
| `in_m_dot_hot` | `m_dot_hot` | `kg/s` | `[1.87058, 6.62816]` | Vazão mássica do fluido de processo quente a montante |
| **`out_Q_duty`** | `Q_duty` | `kW` | *(saída)* | Carga térmica líquida trocada |

## 3. Exemplo Rápido com Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_heat_exchanger_deadtime.fmu", stop_time=50, step_size=10)
print(res[-1])
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | Saída `fmi2Real` (64-bit) (`kW`) | Saída 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1026.5215` | `1026.521` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1596.70568` | `1596.706` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2128.04576` | `2128.046` |

### Sequência Dinâmica de Comissionamento (Degrau `P10 -> P90`, `dt = 10 s`)
| Ciclo `k` | `reset` | Perfil de Entrada | Saída Esperada 64-bit (`kW`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `1026.5215` |
| `1` | `FALSE` | `P90` | `994.089488` |
| `2` | `FALSE` | `P90` | `994.089488` |
| `3` | `FALSE` | `P90` | `994.089488` |
| `4` | `FALSE` | `P90` | `994.089488` |
| `5` | `FALSE` | `P90` | `994.089488` |
| `6` | `FALSE` | `P90` | `994.089488` |
| `7` | `FALSE` | `P90` | `2125.32168` |
| `8` | `FALSE` | `P90` | `2128.04576` |
| `9` | `FALSE` | `P90` | `2128.04576` |
