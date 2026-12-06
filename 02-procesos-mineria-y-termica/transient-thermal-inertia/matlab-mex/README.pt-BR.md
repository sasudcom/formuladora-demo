**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_transient_thermal_inertia.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `transient_thermal_inertia` — Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica
- **Arquivos:** `mex_formuladora_transient_thermal_inertia.c`, `formuladora_transient_thermal_inertia_matlab.m`, `formuladora_transient_thermal_inertia.h`
- **Impressão Digital SHA-256 do Dossiê:** `dae8c65804392de60cbf54cdf0a8234b43030d5bb69b3fe56bdaeb421726ddf2`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_transient_thermal_inertia_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_transient_thermal_inertia_matlab.m');
[y, q] = mex_formuladora_transient_thermal_inertia(294.31427, 14694.587, 200.5837);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(saída)* | Objetivo anónimo y |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | Saída `double` (`K`) | Saída 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |