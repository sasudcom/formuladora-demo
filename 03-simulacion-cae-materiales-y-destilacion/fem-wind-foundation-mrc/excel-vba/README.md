**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_fem_wind_foundation_mrc_excel.txt` / `formuladora_fem_wind_foundation_mrc.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mrc` — Simulación CAE / Elementos Finitos — Momento Flector Radial en Zapata Eólica Circular
- **Archivos:** `formuladora_fem_wind_foundation_mrc_excel.txt` (Excel 365 sin macros) y `formuladora_fem_wind_foundation_mrc.bas` (módulo VBA `ModFrm_FemWindFoundationMrc`, función `Formuladora_FemWindFoundationMrc`)
- **Huella SHA-256 del Expediente:** `7f3142f84da2f63961e396dcfbe84bf07b653232aef146d1d41f5553cc7c31f9`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_fem_wind_foundation_mrc_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_FemWindFoundationMrc`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_fem_wind_foundation_mrc.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_fem_wind_foundation_mrc.bas` (módulo `ModFrm_FemWindFoundationMrc` <= 31 caracteres, separado del nombre de función `Formuladora_FemWindFoundationMrc` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.0872119373` | `0.08721194` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.68454711` | `1.684547` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.77415425` | `2.774154` |