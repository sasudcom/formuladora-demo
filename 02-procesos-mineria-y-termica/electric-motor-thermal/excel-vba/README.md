**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_electric_motor_thermal_excel.txt` / `formuladora_electric_motor_thermal.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `electric_motor_thermal` — Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada
- **Archivos:** `formuladora_electric_motor_thermal_excel.txt` (Excel 365 sin macros) y `formuladora_electric_motor_thermal.bas` (módulo VBA `ModFrm_ElectricMotorThermal`, función `Formuladora_ElectricMotorThermal`)
- **Huella SHA-256 del Expediente:** `3c76887e8265788923591b9b2f5e95fc480e31e5a3063c9f831eac61e5f44f7d`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_electric_motor_thermal_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_ElectricMotorThermal`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_electric_motor_thermal.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_electric_motor_thermal.bas` (módulo `ModFrm_ElectricMotorThermal` <= 31 caracteres, separado del nombre de función `Formuladora_ElectricMotorThermal` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | Excel / VBA (64-bit) (`K`) | 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.70618` | `301.7062` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `328.272921` | `328.2729` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.819871` | `374.8199` |