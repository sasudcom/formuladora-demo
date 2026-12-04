**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_kelmarsh_wind_scada_excel.txt` / `formuladora_kelmarsh_wind_scada.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Arquivos:** `formuladora_kelmarsh_wind_scada_excel.txt` (Excel 365 sem macros) e `formuladora_kelmarsh_wind_scada.bas` (módulo VBA `ModFrm_KelmarshWindScada`, função `Formuladora_KelmarshWindScada`)
- **Impressão Digital SHA-256 do Dossiê:** `ead4c400cba0b16f50f80e5931d5b5d64dc0d887cd8fe38a7697edfc5ddac8d0`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_kelmarsh_wind_scada_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_KelmarshWindScada`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_kelmarsh_wind_scada.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_kelmarsh_wind_scada.bas` (módulo `ModFrm_KelmarshWindScada`, distinto da função `Formuladora_KelmarshWindScada` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Excel / VBA (64-bit) (`kW`) | 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |