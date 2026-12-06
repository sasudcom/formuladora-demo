**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_gas_turbine_co_kinetics.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão
- **Arquivos:** `mex_formuladora_gas_turbine_co_kinetics.c`, `formuladora_gas_turbine_co_kinetics_matlab.m`, `formuladora_gas_turbine_co_kinetics.h`
- **Impressão Digital SHA-256 do Dossiê:** `b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_gas_turbine_co_kinetics_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_gas_turbine_co_kinetics_matlab.m');
[y, q] = mex_formuladora_gas_turbine_co_kinetics(95.714, 1084.7);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AH` | `AH` | `percent` | `[26.777, 100.2]` | Umidade relativa ambiente |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustão na entrada da turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(saída)* | Concentração mássica de monóxido de carbono (CO) na exaustão |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AH` [percent], `in_TIT` [degC]) | Saída `double` (`mg/m3`) | Saída 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.844944719` | `0.8449454` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.97949542` | `1.979497` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `4.99301621` | `4.992998` |