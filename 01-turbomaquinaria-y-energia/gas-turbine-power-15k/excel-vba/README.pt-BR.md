**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_gas_turbine_power_15k_excel.txt` / `formuladora_gas_turbine_power_15k.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)
- **Arquivos:** `formuladora_gas_turbine_power_15k_excel.txt` (Excel 365 sem macros) e `formuladora_gas_turbine_power_15k.bas` (módulo VBA `ModFrm_GasTurbinePower15k`, função `Formuladora_GasTurbinePower15k`)
- **Impressão Digital SHA-256 do Dossiê:** `d4d12c733413997be08933a2baa3dc356e621194257ccd1a0124299494aadb82`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_gas_turbine_power_15k_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_GasTurbinePower15k`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_gas_turbine_power_15k.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_gas_turbine_power_15k.bas` (módulo `ModFrm_GasTurbinePower15k`, distinto da função `Formuladora_GasTurbinePower15k` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Excel / VBA (64-bit) (`MWh`) | 32-bit (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.730753` | `110.7308` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.754867` | `134.7549` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.215091` | `159.2151` |