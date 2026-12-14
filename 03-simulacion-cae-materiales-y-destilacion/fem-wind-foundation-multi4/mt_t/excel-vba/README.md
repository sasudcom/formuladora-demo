**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_fem_wind_foundation_mt_t_excel.txt` / `formuladora_fem_wind_foundation_mt_t.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_t` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mt_t
- **Archivos:** `formuladora_fem_wind_foundation_mt_t_excel.txt` (Excel 365 sin macros) y `formuladora_fem_wind_foundation_mt_t.bas` (módulo VBA `ModFrm_FemWindFoundationMtT`, función `Formuladora_FemWindFoundationMtT`)
- **Huella SHA-256 del Expediente:** `8f0b4d627c45a0d9328e37573c515ed89f0b93aa475f7e7a234809a4816efe64`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_fem_wind_foundation_mt_t_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_FemWindFoundationMtT`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_fem_wind_foundation_mt_t.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_fem_wind_foundation_mt_t.bas` (módulo `ModFrm_FemWindFoundationMtT` <= 31 caracteres, separado del nombre de función `Formuladora_FemWindFoundationMtT` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_H3` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20`, `in_H1=1.2`, `in_H2=2`, `in_H3=1.6`, `in_N=2000`, `in_ecc=26` | `-1.06982335` | `-1.069823` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_H3=0.8`, `in_N=2000`, `in_ecc=18` | `-0.563595848` | `-0.5635959` |
| **P90** | `in_Dbot=19.52819`, `in_H1=0.87827`, `in_H2=1.37375`, `in_H3=1.16383`, `in_N=2071.3077`, `in_ecc=0` | `0.046601789` | `0.04660179` |