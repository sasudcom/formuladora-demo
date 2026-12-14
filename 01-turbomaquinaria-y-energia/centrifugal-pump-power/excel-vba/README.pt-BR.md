**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_centrifugal_pump_power_excel.txt` / `formuladora_centrifugal_pump_power.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriais — Potência Elétrica de Acionamento
- **Arquivos:** `formuladora_centrifugal_pump_power_excel.txt` (Excel 365 sem macros) e `formuladora_centrifugal_pump_power.bas` (módulo VBA `ModFrm_CentrifugalPumpPower`, função `Formuladora_CentrifugalPumpPower`)
- **Impressão Digital SHA-256 do Dossiê:** `90caf6e0839ff60778e0e6c386d72edb1363dfde7af22b1b69c40e17abcfe15a`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_centrifugal_pump_power_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_CentrifugalPumpPower`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_centrifugal_pump_power.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_centrifugal_pump_power.bas` (módulo `ModFrm_CentrifugalPumpPower`, distinto da função `Formuladora_CentrifugalPumpPower` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2242.53562` | `2242.536` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17064.5211` | `17064.52` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `117048.745` | `117048.7` |