**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_mining_slurry_tms_excel.txt` / `formuladora_mining_slurry_tms.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `mining_slurry_tms` — Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)
- **Arquivos:** `formuladora_mining_slurry_tms_excel.txt` (Excel 365 sem macros) e `formuladora_mining_slurry_tms.bas` (módulo VBA `ModFrm_MiningSlurryTms`, função `Formuladora_MiningSlurryTms`)
- **Impressão Digital SHA-256 do Dossiê:** `3734a8a38924f0383e94d95208882167b9ce6e1116245999f87e60cb0499155f`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_mining_slurry_tms_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_MiningSlurryTms`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_mining_slurry_tms.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_mining_slurry_tms.bas` (módulo `ModFrm_MiningSlurryTms`, distinto da função `Formuladora_MiningSlurryTms` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Excel / VBA (64-bit) (`t/h`) | 32-bit (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |