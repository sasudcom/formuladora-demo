**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_gas_turbine_co_kinetics_excel.txt` / `formuladora_gas_turbine_co_kinetics.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape
- **Archivos:** `formuladora_gas_turbine_co_kinetics_excel.txt` (Excel 365 sin macros) y `formuladora_gas_turbine_co_kinetics.bas` (módulo VBA `ModFrm_GasTurbineCoKinetics`, función `Formuladora_GasTurbineCoKinetics`)
- **Huella SHA-256 del Expediente:** `d13be89eaca8f30a87e9a0a01f1c3bd0b29ea76e536d75958c6c153f7161b37e`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_gas_turbine_co_kinetics_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_GasTurbineCoKinetics`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_gas_turbine_co_kinetics.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_gas_turbine_co_kinetics.bas` (módulo `ModFrm_GasTurbineCoKinetics` <= 31 caracteres, separado del nombre de función `Formuladora_GasTurbineCoKinetics` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | Excel / VBA (64-bit) (`mg/m3`) | 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |