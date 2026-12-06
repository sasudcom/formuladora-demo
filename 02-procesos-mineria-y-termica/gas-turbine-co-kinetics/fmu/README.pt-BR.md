**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation — `formuladora_gas_turbine_co_kinetics.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão
- **Pacote:** `formuladora_gas_turbine_co_kinetics.fmu` (Padrão FMI 2.0 Co-Simulation, código C99 embarcado + binários compilados)
- **Impressão Digital SHA-256 do Dossiê:** `160f60ef9d91d1a9c7eb36d3ddaf50bfa1c3e0d06cdbb5db3c0bfab3821bbf38`

---

## 1. Compatibilidade CAE e Simulação
- Compatível diretamente com **MATLAB/Simulink (FMU Import)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola** e **FMPy** (`fmpy.simulate_fmu`).
- Exporta todos os 34 símbolos C exigidos pela especificação FMI 2.0 Co-Simulation, incluindo serialização completa de estado (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), `<InitialUnknowns>` validado e saída inteira de diagnóstico `quality_code`.

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura do ar ambiente na admissão do compressor |
| `in_TAT` | `TAT` | `degC` | `[512.068, 550.992]` | Temperatura de exaustão da turbina após expansão |
| `in_TEY` | `TEY` | `MWh` | `[99.4256, 175.354]` | Energia elétrica horária líquida gerada |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustão na entrada da turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(saída)* | Concentração mássica de monóxido de carbono (CO) na exaustão |

## 3. Exemplo Rápido com Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_gas_turbine_co_kinetics.fmu", stop_time=18000, step_size=3600)
print(res[-1])
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | Saída `fmi2Real` (64-bit) (`mg/m3`) | Saída 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |
