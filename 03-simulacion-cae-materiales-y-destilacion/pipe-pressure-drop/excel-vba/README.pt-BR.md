**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_pipe_pressure_drop_excel.txt` / `formuladora_pipe_pressure_drop.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `pipe_pressure_drop` — Tubulações Industriais — Perda de Carga em Linhas de Processo
- **Arquivos:** `formuladora_pipe_pressure_drop_excel.txt` (Excel 365 sem macros) e `formuladora_pipe_pressure_drop.bas` (módulo VBA `ModFrm_PipePressureDrop`, função `Formuladora_PipePressureDrop`)
- **Impressão Digital SHA-256 do Dossiê:** `276470f4bd24bf9bed33860c2ea7d92ed0389394897dfc0f029e185a4103a999`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_pipe_pressure_drop_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_PipePressureDrop`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_pipe_pressure_drop.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_pipe_pressure_drop.bas` (módulo `ModFrm_PipePressureDrop`, distinto da função `Formuladora_PipePressureDrop` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | Excel / VBA (64-bit) (`Pa`) | 32-bit (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7170.72027` | `7170.721` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36623.5797` | `36623.57` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135428.829` | `135428.9` |