**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_fem_wind_foundation_mr_t_excel.txt` / `formuladora_fem_wind_foundation_mr_t.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_t` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mr_t
- **Arquivos:** `formuladora_fem_wind_foundation_mr_t_excel.txt` (Excel 365 sem macros) e `formuladora_fem_wind_foundation_mr_t.bas` (módulo VBA `ModFrm_FemWindFoundationMrT`, função `Formuladora_FemWindFoundationMrT`)
- **Impressão Digital SHA-256 do Dossiê:** `f23bbbba7dcc7f2f35152367b0e7283037df784e5819d987bb66caf702919b67`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_fem_wind_foundation_mr_t_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_FemWindFoundationMrT`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_fem_wind_foundation_mr_t.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_fem_wind_foundation_mr_t.bas` (módulo `ModFrm_FemWindFoundationMrT`, distinto da função `Formuladora_FemWindFoundationMrT` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.48845363` | `-2.488454` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.56568809` | `-1.565688` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.185310338` | `0.1853103` |