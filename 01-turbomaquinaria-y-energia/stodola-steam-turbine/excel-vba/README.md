**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_stodola_steam_turbine_excel.txt` / `formuladora_stodola_steam_turbine.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `stodola_steam_turbine` — Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)
- **Archivos:** `formuladora_stodola_steam_turbine_excel.txt` (Excel 365 sin macros) y `formuladora_stodola_steam_turbine.bas` (módulo VBA `ModFrm_StodolaSteamTurbine`, función `Formuladora_StodolaSteamTurbine`)
- **Huella SHA-256 del Expediente:** `6bdca9c28dcabed91cc2473fd0a68c3563ac95ab30fd414c8f3b794e04a6e5c2`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_stodola_steam_turbine_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_StodolaSteamTurbine`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_stodola_steam_turbine.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_stodola_steam_turbine.bas` (módulo `ModFrm_StodolaSteamTurbine` <= 31 caracteres, separado del nombre de función `Formuladora_StodolaSteamTurbine` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | Excel / VBA (64-bit) (`kg/s`) | 32-bit (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36457746` | `1.364578` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42848937` | `3.42849` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35418074` | `6.354181` |