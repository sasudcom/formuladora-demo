**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_fem_wind_foundation_mr_c_excel.txt` / `formuladora_fem_wind_foundation_mr_c.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_c` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mr_c
- **Arquivos:** `formuladora_fem_wind_foundation_mr_c_excel.txt` (Excel 365 sem macros) e `formuladora_fem_wind_foundation_mr_c.bas` (módulo VBA `ModFrm_FemWindFoundationMrC`, função `Formuladora_FemWindFoundationMrC`)
- **Impressão Digital SHA-256 do Dossiê:** `bdf6f77e79789a5ca07e8545d9a3e4a1d4b64a2401a3185f1e2d8c514a2806d8`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_fem_wind_foundation_mr_c_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_FemWindFoundationMrC`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_fem_wind_foundation_mr_c.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_fem_wind_foundation_mr_c.bas` (módulo `ModFrm_FemWindFoundationMrC`, distinto da função `Formuladora_FemWindFoundationMrC` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.185848156` | `0.1858482` |
| **P50** | `in_Dbot=20`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.58459388` | `1.584594` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.83212374` | `2.832124` |