**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_combined_cycle_plant.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `combined_cycle_plant` — Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)
- **Arquivos:** `mex_formuladora_combined_cycle_plant.c`, `formuladora_combined_cycle_plant_matlab.m`, `formuladora_combined_cycle_plant.h`
- **Impressão Digital SHA-256 do Dossiê:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_combined_cycle_plant_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_combined_cycle_plant_matlab.m');
[y, q] = mex_formuladora_combined_cycle_plant(1012.89, 19.4, 75.53, 49.69);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura do ar ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Umidade relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Pressão de vácuo de exaustão da turbina a vapor |
| **`out_PE`** | `PE` | `MW` | *(saída)* | Potência elétrica líquida horária gerada |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Saída `double` (`MW`) | Saída 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |