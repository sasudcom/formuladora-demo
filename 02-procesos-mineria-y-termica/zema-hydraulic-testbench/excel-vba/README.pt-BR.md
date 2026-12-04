**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_zema_hydraulic_testbench_excel.txt` / `formuladora_zema_hydraulic_testbench.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica
- **Arquivos:** `formuladora_zema_hydraulic_testbench_excel.txt` (Excel 365 sem macros) e `formuladora_zema_hydraulic_testbench.bas` (módulo VBA `ModFrm_ZemaHydraulicTestbench`, função `Formuladora_ZemaHydraulicTestbench`)
- **Impressão Digital SHA-256 do Dossiê:** `e5d2b68d10e4d9cdb589d1b77655ba546d41ffdf51e1d21685f9979812d43ddf`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_zema_hydraulic_testbench_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_ZemaHydraulicTestbench`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_zema_hydraulic_testbench.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_zema_hydraulic_testbench.bas` (módulo `ModFrm_ZemaHydraulicTestbench`, distinto da função `Formuladora_ZemaHydraulicTestbench` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_P_pump` [bar], `in_Q_cool` [L/min]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_cool=9.71975` | `2339.38024` | `2339.38` |
| **P50** | `in_P_pump=156.2591`, `in_Q_cool=10.17257` | `2483.85246` | `2483.852` |
| **P90** | `in_P_pump=191.4866`, `in_Q_cool=10.16547` | `2950.73574` | `2950.735` |