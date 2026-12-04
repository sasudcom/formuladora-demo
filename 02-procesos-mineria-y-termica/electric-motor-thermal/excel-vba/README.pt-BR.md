**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel (`LAMBDA` e VBA) — `formuladora_electric_motor_thermal_excel.txt` / `formuladora_electric_motor_thermal.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `electric_motor_thermal` — Máquinas Elétricas — Temperatura Estacionária de Enrolamentos sob Convecção Forçada
- **Arquivos:** `formuladora_electric_motor_thermal_excel.txt` (Excel 365 sem macros) e `formuladora_electric_motor_thermal.bas` (módulo VBA `ModFrm_ElectricMotorThermal`, função `Formuladora_ElectricMotorThermal`)
- **Impressão Digital SHA-256 do Dossiê:** `c2a4d7635b15fc8dfa5414bb10f4fc11ece4a4a0f19b9e28d38cc16f1d4d4ff2`

---

## 1. Opção A — Excel 365 (`LAMBDA` sem macros `.xlsm`)
Abra `formuladora_electric_motor_thermal_excel.txt` e copie a fórmula da seção **B) EXCEL EM PORTUGUÊS DO BRASIL** (`;`) em **Fórmulas -> Gerenciador de Nomes -> Novo** com o nome `Formuladora_ElectricMotorThermal`.

## 2. Opção B — Módulo VBA Clássico (`formuladora_electric_motor_thermal.bas`)
Pressione `Alt + F11` no Excel -> **Arquivo -> Importar Arquivo...** -> selecione `formuladora_electric_motor_thermal.bas` (módulo `ModFrm_ElectricMotorThermal`, distinto da função `Formuladora_ElectricMotorThermal` para evitar colisão `#NOME?`).

## 3. Vetores de Verificação Determinística
| Quantil | Entradas (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | Excel / VBA (64-bit) (`K`) | 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.70618` | `301.7062` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `328.272921` | `328.2729` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.819871` | `374.8199` |