**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_fem_wind_foundation_mt_t_excel.txt` / `formuladora_fem_wind_foundation_mt_t.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_t` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mt_t
- **Arquivos:** `formuladora_fem_wind_foundation_mt_t_excel.txt` (Excel 365 sem macros) e `formuladora_fem_wind_foundation_mt_t.bas` (módulo VBA `ModFrm_FemWindFoundationMtT`, função `Formuladora_FemWindFoundationMtT`)
- **Impressão Digital SHA-256 do Dossiê:** `36c8bf8d8683531f781c0839f7086afdbd8f748ab62b18851714c5cd6a9f9ec8`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_fem_wind_foundation_mt_t_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_FemWindFoundationMtT`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_fem_wind_foundation_mt_t.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_fem_wind_foundation_mt_t.bas` (módulo `ModFrm_FemWindFoundationMtT`, distinto da função `Formuladora_FemWindFoundationMtT` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `-1.00141415` | `-1.001414` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `-0.584143729` | `-0.5841439` |
| **P90** | `in_Dbot=19.52819`, `in_H1=0.87827`, `in_H2=1.37375`, `in_N=2071.3077`, `in_ecc=0` | `0.0441755603` | `0.04417555` |