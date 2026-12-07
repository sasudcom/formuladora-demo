**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_gas_turbine_power_15k_excel.txt` / `formuladora_gas_turbine_power_15k.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)
- **Archivos:** `formuladora_gas_turbine_power_15k_excel.txt` (Excel 365 sin macros) y `formuladora_gas_turbine_power_15k.bas` (módulo VBA `ModFrm_GasTurbinePower15k`, función `Formuladora_GasTurbinePower15k`)
- **Huella SHA-256 del Expediente:** `d4d12c733413997be08933a2baa3dc356e621194257ccd1a0124299494aadb82`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_gas_turbine_power_15k_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_GasTurbinePower15k`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_gas_turbine_power_15k.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_gas_turbine_power_15k.bas` (módulo `ModFrm_GasTurbinePower15k` <= 31 caracteres, separado del nombre de función `Formuladora_GasTurbinePower15k` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Excel / VBA (64-bit) (`MWh`) | 32-bit (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.730753` | `110.7308` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.754867` | `134.7549` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.215091` | `159.2151` |