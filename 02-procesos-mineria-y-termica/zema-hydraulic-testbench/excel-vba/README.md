**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_zema_hydraulic_testbench_excel.txt` / `formuladora_zema_hydraulic_testbench.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico
- **Archivos:** `formuladora_zema_hydraulic_testbench_excel.txt` (Excel 365 sin macros) y `formuladora_zema_hydraulic_testbench.bas` (módulo VBA `ModFrm_ZemaHydraulicTestbench`, función `Formuladora_ZemaHydraulicTestbench`)
- **Huella SHA-256 del Expediente:** `75cc9e58d6bcb861f9babe615e5a9f5669c1f13aed6079af53f70a22e60509fb`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_zema_hydraulic_testbench_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_ZemaHydraulicTestbench`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_zema_hydraulic_testbench.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_zema_hydraulic_testbench.bas` (módulo `ModFrm_ZemaHydraulicTestbench` <= 31 caracteres, separado del nombre de función `Formuladora_ZemaHydraulicTestbench` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_P_pump` [bar], `in_T_oil` [degC]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_T_oil=44.5547` | `2338.53822` | `2338.538` |
| **P50** | `in_P_pump=156.2591`, `in_T_oil=36.2562` | `2480.46368` | `2480.463` |
| **P90** | `in_P_pump=191.4866`, `in_T_oil=35.3358` | `2953.24728` | `2953.247` |