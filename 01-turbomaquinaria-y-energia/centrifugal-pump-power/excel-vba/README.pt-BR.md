**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_centrifugal_pump_power_excel.txt` / `formuladora_centrifugal_pump_power.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriais — Potência Elétrica de Acionamento
- **Arquivos:** `formuladora_centrifugal_pump_power_excel.txt` (Excel 365 sem macros) e `formuladora_centrifugal_pump_power.bas` (módulo VBA `ModFrm_CentrifugalPumpPower`, função `Formuladora_CentrifugalPumpPower`)
- **Impressão Digital SHA-256 do Dossiê:** `926c4a274fd96ac94f327e10616019acc96e769d4daf6fa68d8f1570b41fc919`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_centrifugal_pump_power_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_CentrifugalPumpPower`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_centrifugal_pump_power.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_centrifugal_pump_power.bas` (módulo `ModFrm_CentrifugalPumpPower`, distinto da função `Formuladora_CentrifugalPumpPower` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_n` [1/s]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_n=27.160059` | `2228.43763` | `2228.438` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_n=53.736723` | `16982.4755` | `16982.47` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_n=56.312182` | `117242.544` | `117242.5` |