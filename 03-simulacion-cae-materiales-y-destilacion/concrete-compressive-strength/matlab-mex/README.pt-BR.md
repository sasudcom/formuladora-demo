**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX — `mex_formuladora_concrete_strength_uci165.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `concrete_strength_uci165` — Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)
- **Arquivos:** `mex_formuladora_concrete_strength_uci165.c`, `formuladora_concrete_strength_uci165_matlab.m`, `formuladora_concrete_strength_uci165.h`
- **Impressão Digital SHA-256 do Dossiê:** `07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03`

---

## 1. Compilação e Execução no MATLAB / GNU Octave
Execute diretamente o script `formuladora_concrete_strength_uci165_matlab.m` para compilar o binário MEX e validar automaticamente os vetores `P10 / P50 / P90` e matrizes vazias `[]`:
```matlab
run('formuladora_concrete_strength_uci165_matlab.m');
[y, q] = mex_formuladora_concrete_strength_uci165(28, 149, 0, 236, 176);
```
Suporta entradas escalares (com estado persistente em malhas Simulink) e vetoriais `N x 1`.

## 2. Argumentos e Unidades
| Entrada MEX | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Age` | `Age` | `d` | `[0.5, 368.64]` | Idade de cura no ensaio de compressão |
| `in_Cement` | `Cement` | `kg/m**3` | `[97.74, 532.26]` | Dosagem de cimento Portland |
| `in_Fly_Ash` | `Fly Ash` | `kg/m**3` | `[0, 202.101]` | Dosagem de cinza volante |
| `in_Slag` | `Blast Furnace Slag` | `kg/m**3` | `[0, 362.994]` | Dosagem de escória de alto-forno |
| `in_Water` | `Water` | `kg/m**3` | `[120.548, 248.252]` | Dosagem de água de amassamento |
| **`out_Strength`** | `Strength` | `MPa` | *(saída)* | Resistência à compressão uniaxial |

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Saída `double` (`MPa`) | Saída 32-bit (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727526` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604841` | `37.36048` |