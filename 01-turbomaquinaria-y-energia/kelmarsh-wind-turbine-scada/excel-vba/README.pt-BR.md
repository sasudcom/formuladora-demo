**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_kelmarsh_wind_scada_excel.txt` / `formuladora_kelmarsh_wind_scada.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Arquivos:** `formuladora_kelmarsh_wind_scada_excel.txt` (Excel 365 sem macros) e `formuladora_kelmarsh_wind_scada.bas` (módulo VBA `ModFrm_KelmarshWindScada`, função `Formuladora_KelmarshWindScada`)
- **Impressão Digital SHA-256 do Dossiê:** `68e7b435dfe88bb8773f58e108051afebf42c41c7b019a5050acf172e6bfe5bb`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_kelmarsh_wind_scada_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_KelmarshWindScada`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_kelmarsh_wind_scada.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_kelmarsh_wind_scada.bas` (módulo `ModFrm_KelmarshWindScada`, distinto da função `Formuladora_KelmarshWindScada` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Excel / VBA (64-bit) (`kW`) | 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `113.097161` | `113.0972` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `453.350393` | `453.3504` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1303.10696` | `1303.107` |