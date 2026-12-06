**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_gas_turbine_co_kinetics_excel.txt` / `formuladora_gas_turbine_co_kinetics.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape
- **Archivos:** `formuladora_gas_turbine_co_kinetics_excel.txt` (Excel 365 sin macros) y `formuladora_gas_turbine_co_kinetics.bas` (módulo VBA `ModFrm_GasTurbineCoKinetics`, función `Formuladora_GasTurbineCoKinetics`)
- **Huella SHA-256 del Expediente:** `b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_gas_turbine_co_kinetics_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_GasTurbineCoKinetics`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_gas_turbine_co_kinetics.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_gas_turbine_co_kinetics.bas` (módulo `ModFrm_GasTurbineCoKinetics` <= 31 caracteres, separado del nombre de función `Formuladora_GasTurbineCoKinetics` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AH` [percent], `in_TIT` [degC]) | Excel / VBA (64-bit) (`mg/m3`) | 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.844944719` | `0.8449454` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.97949542` | `1.979497` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `4.99301621` | `4.992998` |