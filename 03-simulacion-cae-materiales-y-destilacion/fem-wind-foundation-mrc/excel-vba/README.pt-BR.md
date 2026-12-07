**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_fem_wind_foundation_mrc_excel.txt` / `formuladora_fem_wind_foundation_mrc.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mrc` — Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular
- **Arquivos:** `formuladora_fem_wind_foundation_mrc_excel.txt` (Excel 365 sem macros) e `formuladora_fem_wind_foundation_mrc.bas` (módulo VBA `ModFrm_FemWindFoundationMrc`, função `Formuladora_FemWindFoundationMrc`)
- **Impressão Digital SHA-256 do Dossiê:** `d79d6a20c00b2e6d1a9969a3e286ea54ad23f2bf18292d6a6e599a7cacabaa06`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_fem_wind_foundation_mrc_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_FemWindFoundationMrc`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_fem_wind_foundation_mrc.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_fem_wind_foundation_mrc.bas` (módulo `ModFrm_FemWindFoundationMrc`, distinto da função `Formuladora_FemWindFoundationMrc` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.18336995` | `0.1833699` |
| **P50** | `in_Dbot=20`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.56981959` | `1.56982` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.8360954` | `2.836096` |