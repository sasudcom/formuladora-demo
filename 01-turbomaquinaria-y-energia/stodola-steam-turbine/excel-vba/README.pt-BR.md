**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_stodola_steam_turbine_excel.txt` / `formuladora_stodola_steam_turbine.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `stodola_steam_turbine` — Turbomáquinas Térmicas — Descarga Compressível Elíptica com Estrangulamento (Lei de Stodola)
- **Arquivos:** `formuladora_stodola_steam_turbine_excel.txt` (Excel 365 sem macros) e `formuladora_stodola_steam_turbine.bas` (módulo VBA `ModFrm_StodolaSteamTurbine`, função `Formuladora_StodolaSteamTurbine`)
- **Impressão Digital SHA-256 do Dossiê:** `4be902b4468c200802a88bdb610b11fec580952d475dc2cd0e0c107a5e02c6dc`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_stodola_steam_turbine_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_StodolaSteamTurbine`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_stodola_steam_turbine.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_stodola_steam_turbine.bas` (módulo `ModFrm_StodolaSteamTurbine`, distinto da função `Formuladora_StodolaSteamTurbine` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | Excel / VBA (64-bit) (`kg/s`) | 32-bit (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |