**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_combined_cycle_plant_excel.txt` / `formuladora_combined_cycle_plant.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `combined_cycle_plant` — Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)
- **Archivos:** `formuladora_combined_cycle_plant_excel.txt` (Excel 365 sin macros) y `formuladora_combined_cycle_plant.bas` (módulo VBA `ModFrm_CombinedCyclePlant`, función `Formuladora_CombinedCyclePlant`)
- **Huella SHA-256 del Expediente:** `3fb81f776221713fa23ba218bcccdc2d4f03033fa7c3a930bdeb4d816f1e8ca9`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_combined_cycle_plant_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_CombinedCyclePlant`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_combined_cycle_plant.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_combined_cycle_plant.bas` (módulo `ModFrm_CombinedCyclePlant` <= 31 caracteres, separado del nombre de función `Formuladora_CombinedCyclePlant` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Excel / VBA (64-bit) (`MW`) | 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.322055` | `441.322` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.548599` | `454.5486` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.304648` | `473.3047` |