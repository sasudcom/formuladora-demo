**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_fem_wind_foundation_mr_c_excel.txt` / `formuladora_fem_wind_foundation_mr_c.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_c` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mr_c
- **Archivos:** `formuladora_fem_wind_foundation_mr_c_excel.txt` (Excel 365 sin macros) y `formuladora_fem_wind_foundation_mr_c.bas` (módulo VBA `ModFrm_FemWindFoundationMrC`, función `Formuladora_FemWindFoundationMrC`)
- **Huella SHA-256 del Expediente:** `6cce0cd49d212710b4f957856704d3eb1ca4f8cc14fcabc27b0456e0da64dfac`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_fem_wind_foundation_mr_c_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_FemWindFoundationMrC`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_fem_wind_foundation_mr_c.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_fem_wind_foundation_mr_c.bas` (módulo `ModFrm_FemWindFoundationMrC` <= 31 caracteres, separado del nombre de función `Formuladora_FemWindFoundationMrC` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.09907415` | `0.09907416` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.67699433` | `1.676994` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.78955608` | `2.789556` |