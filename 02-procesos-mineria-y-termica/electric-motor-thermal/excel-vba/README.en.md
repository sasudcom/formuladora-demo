**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_electric_motor_thermal_excel.txt` / `formuladora_electric_motor_thermal.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `electric_motor_thermal` — Electrical Machines — Steady-State Winding Temperature Under Forced Convection
- **Files:** `formuladora_electric_motor_thermal_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_electric_motor_thermal.bas` (VBA module `ModFrm_ElectricMotorThermal`, UDF `Formuladora_ElectricMotorThermal`)
- **Dossier SHA-256 Fingerprint:** `3c76887e8265788923591b9b2f5e95fc480e31e5a3063c9f831eac61e5f44f7d`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_electric_motor_thermal_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_ElectricMotorThermal`.

## 2. Option B — Classic VBA Module (`formuladora_electric_motor_thermal.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_electric_motor_thermal.bas` (module `ModFrm_ElectricMotorThermal` <= 31 chars, distinct from `Formuladora_ElectricMotorThermal`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | Excel / VBA (64-bit) (`K`) | 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.70618` | `301.7062` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `328.272921` | `328.2729` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.819871` | `374.8199` |