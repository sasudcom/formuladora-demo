**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_combined_cycle_plant_excel.txt` / `formuladora_combined_cycle_plant.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `combined_cycle_plant` — Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)
- **Archivos:** `formuladora_combined_cycle_plant_excel.txt` (Excel 365 sin macros) y `formuladora_combined_cycle_plant.bas` (módulo VBA `ModFrm_CombinedCyclePlant`, función `Formuladora_CombinedCyclePlant`)
- **Huella SHA-256 del Expediente:** `7d2731df812c3ed252751db22bd9cb598d67f3658c7be8ba856501d888efa51f`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_combined_cycle_plant_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_CombinedCyclePlant`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_combined_cycle_plant.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_combined_cycle_plant.bas` (módulo `ModFrm_CombinedCyclePlant` <= 31 caracteres, separado del nombre de función `Formuladora_CombinedCyclePlant` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Excel / VBA (64-bit) (`MW`) | 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |