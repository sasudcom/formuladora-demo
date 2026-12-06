**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_mining_slurry_tms_excel.txt` / `formuladora_mining_slurry_tms.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `mining_slurry_tms` — Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)
- **Archivos:** `formuladora_mining_slurry_tms_excel.txt` (Excel 365 sin macros) y `formuladora_mining_slurry_tms.bas` (módulo VBA `ModFrm_MiningSlurryTms`, función `Formuladora_MiningSlurryTms`)
- **Huella SHA-256 del Expediente:** `f345828231bca4052594ed63c864a56c9d98b26c18232faed864a631bb9db343`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_mining_slurry_tms_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_MiningSlurryTms`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_mining_slurry_tms.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_mining_slurry_tms.bas` (módulo `ModFrm_MiningSlurryTms` <= 31 caracteres, separado del nombre de función `Formuladora_MiningSlurryTms` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Excel / VBA (64-bit) (`t/h`) | 32-bit (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |