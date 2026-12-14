**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_gas_turbine_co_kinetics.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão
- **Arquivos:** `mex_formuladora_gas_turbine_co_kinetics.c`, `formuladora_gas_turbine_co_kinetics_matlab.m`, `formuladora_gas_turbine_co_kinetics.h`
- **Impressão Digital SHA-256 do Dossiê:** `7ddfbb2fc5925baae3ab92bfe783f1847c3376b894e8bf873b4c871f1c24ac49`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_gas_turbine_co_kinetics_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_gas_turbine_co_kinetics_matlab.m');
[y, q] = mex_formuladora_gas_turbine_co_kinetics(1084.7);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustão na entrada da turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(saída)* | Concentração mássica de monóxido de carbono (CO) na exaustão |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_TIT` [degC]) | Saída `double` (`mg/m3`) | Saída 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_TIT=1099.9` | `1.06544425` | `1.06544` |
| **P50** | `in_TIT=1084.7` | `1.75163797` | `1.751636` |
| **P90** | `in_TIT=1047.3` | `6.24983041` | `6.249823` |