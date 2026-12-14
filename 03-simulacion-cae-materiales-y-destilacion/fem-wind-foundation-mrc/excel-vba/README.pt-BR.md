**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_fem_wind_foundation_mrc_excel.txt` / `formuladora_fem_wind_foundation_mrc.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mrc` — Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular
- **Arquivos:** `formuladora_fem_wind_foundation_mrc_excel.txt` (Excel 365 sem macros) e `formuladora_fem_wind_foundation_mrc.bas` (módulo VBA `ModFrm_FemWindFoundationMrc`, função `Formuladora_FemWindFoundationMrc`)
- **Impressão Digital SHA-256 do Dossiê:** `7f3142f84da2f63961e396dcfbe84bf07b653232aef146d1d41f5553cc7c31f9`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_fem_wind_foundation_mrc_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_FemWindFoundationMrc`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_fem_wind_foundation_mrc.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_fem_wind_foundation_mrc.bas` (módulo `ModFrm_FemWindFoundationMrc`, distinto da função `Formuladora_FemWindFoundationMrc` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.0872119373` | `0.08721194` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.68454711` | `1.684547` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.77415425` | `2.774154` |