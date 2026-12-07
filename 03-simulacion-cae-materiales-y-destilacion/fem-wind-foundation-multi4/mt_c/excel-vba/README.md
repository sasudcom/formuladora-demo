**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_fem_wind_foundation_mt_c_excel.txt` / `formuladora_fem_wind_foundation_mt_c.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_c` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mt_c
- **Archivos:** `formuladora_fem_wind_foundation_mt_c_excel.txt` (Excel 365 sin macros) y `formuladora_fem_wind_foundation_mt_c.bas` (módulo VBA `ModFrm_FemWindFoundationMtC`, función `Formuladora_FemWindFoundationMtC`)
- **Huella SHA-256 del Expediente:** `7700d64c39b9f7bf18072a3ca2398379d9b0bd3dab18dd383dee304088da8091`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_fem_wind_foundation_mt_c_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_FemWindFoundationMtC`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_fem_wind_foundation_mt_c.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_fem_wind_foundation_mt_c.bas` (módulo `ModFrm_FemWindFoundationMtC` <= 31 caracteres, separado del nombre de función `Formuladora_FemWindFoundationMtC` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.033358655` | `0.03335865` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.03718085` | `1.037181` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.75638066` | `1.756381` |