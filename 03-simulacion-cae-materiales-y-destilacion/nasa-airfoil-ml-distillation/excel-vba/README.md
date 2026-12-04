**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_nasa_airfoil_ml_distilled_excel.txt` / `formuladora_nasa_airfoil_ml_distilled.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `nasa_airfoil_ml_distilled` — Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Archivos:** `formuladora_nasa_airfoil_ml_distilled_excel.txt` (Excel 365 sin macros) y `formuladora_nasa_airfoil_ml_distilled.bas` (módulo VBA `ModFrm_NasaAirfoilMlDistilled`, función `Formuladora_NasaAirfoilMlDistilled`)
- **Huella SHA-256 del Expediente:** `fe2eba06be826bcdbda067602acc190a650fc90475390ead2584f5198ff16756`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_nasa_airfoil_ml_distilled_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_NasaAirfoilMlDistilled`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_nasa_airfoil_ml_distilled.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_nasa_airfoil_ml_distilled.bas` (módulo `ModFrm_NasaAirfoilMlDistilled` <= 31 caracteres, separado del nombre de función `Formuladora_NasaAirfoilMlDistilled` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | Excel / VBA (64-bit) (`dB`) | 32-bit (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.992097` | `121.9921` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `130.986371` | `130.9864` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `128.337103` | `128.3371` |