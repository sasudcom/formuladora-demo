**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_fem_wind_foundation_mr_t_excel.txt` / `formuladora_fem_wind_foundation_mr_t.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_t` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mr_t
- **Archivos:** `formuladora_fem_wind_foundation_mr_t_excel.txt` (Excel 365 sin macros) y `formuladora_fem_wind_foundation_mr_t.bas` (módulo VBA `ModFrm_FemWindFoundationMrT`, función `Formuladora_FemWindFoundationMrT`)
- **Huella SHA-256 del Expediente:** `04cadd92bee01b8d1c23a84566a4ded9ce0596db552cdb103b72a93e2851545a`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_fem_wind_foundation_mr_t_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_FemWindFoundationMrT`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_fem_wind_foundation_mr_t.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_fem_wind_foundation_mr_t.bas` (módulo `ModFrm_FemWindFoundationMrT` <= 31 caracteres, separado del nombre de función `Formuladora_FemWindFoundationMrT` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.49592693` | `-2.495927` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.54975739` | `-1.549757` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.170208278` | `0.1702083` |