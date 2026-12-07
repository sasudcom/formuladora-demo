**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_pipe_pressure_drop_excel.txt` / `formuladora_pipe_pressure_drop.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `pipe_pressure_drop` — Tuberías Industriales — Pérdida de Carga en Líneas de Proceso
- **Archivos:** `formuladora_pipe_pressure_drop_excel.txt` (Excel 365 sin macros) y `formuladora_pipe_pressure_drop.bas` (módulo VBA `ModFrm_PipePressureDrop`, función `Formuladora_PipePressureDrop`)
- **Huella SHA-256 del Expediente:** `e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_pipe_pressure_drop_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_PipePressureDrop`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_pipe_pressure_drop.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_pipe_pressure_drop.bas` (módulo `ModFrm_PipePressureDrop` <= 31 caracteres, separado del nombre de función `Formuladora_PipePressureDrop` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | Excel / VBA (64-bit) (`Pa`) | 32-bit (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |