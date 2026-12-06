**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_combined_cycle_plant_excel.txt` / `formuladora_combined_cycle_plant.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `combined_cycle_plant` — Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)
- **Arquivos:** `formuladora_combined_cycle_plant_excel.txt` (Excel 365 sem macros) e `formuladora_combined_cycle_plant.bas` (módulo VBA `ModFrm_CombinedCyclePlant`, função `Formuladora_CombinedCyclePlant`)
- **Impressão Digital SHA-256 do Dossiê:** `d49e798b5d12da4c44db8c3338164aea5ad29909656c01556eed1d522ae36932`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_combined_cycle_plant_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_CombinedCyclePlant`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_combined_cycle_plant.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_combined_cycle_plant.bas` (módulo `ModFrm_CombinedCyclePlant`, distinto da função `Formuladora_CombinedCyclePlant` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Excel / VBA (64-bit) (`MW`) | 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |