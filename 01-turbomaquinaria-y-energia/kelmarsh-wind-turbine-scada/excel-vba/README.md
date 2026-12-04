**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_kelmarsh_wind_scada_excel.txt` / `formuladora_kelmarsh_wind_scada.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Archivos:** `formuladora_kelmarsh_wind_scada_excel.txt` (Excel 365 sin macros) y `formuladora_kelmarsh_wind_scada.bas` (módulo VBA `ModFrm_KelmarshWindScada`, función `Formuladora_KelmarshWindScada`)
- **Huella SHA-256 del Expediente:** `ead4c400cba0b16f50f80e5931d5b5d64dc0d887cd8fe38a7697edfc5ddac8d0`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_kelmarsh_wind_scada_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_KelmarshWindScada`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_kelmarsh_wind_scada.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_kelmarsh_wind_scada.bas` (módulo `ModFrm_KelmarshWindScada` <= 31 caracteres, separado del nombre de función `Formuladora_KelmarshWindScada` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Excel / VBA (64-bit) (`kW`) | 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |