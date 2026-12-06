**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_chemical_reactor_cstr_excel.txt` / `formuladora_chemical_reactor_cstr.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR
- **Archivos:** `formuladora_chemical_reactor_cstr_excel.txt` (Excel 365 sin macros) y `formuladora_chemical_reactor_cstr.bas` (módulo VBA `ModFrm_ChemicalReactorCstr`, función `Formuladora_ChemicalReactorCstr`)
- **Huella SHA-256 del Expediente:** `fd001d852146d408f2fa77eac223d7e2afa6e080b656d47239f830357354e9ff`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_chemical_reactor_cstr_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_ChemicalReactorCstr`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_chemical_reactor_cstr.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_chemical_reactor_cstr.bas` (módulo `ModFrm_ChemicalReactorCstr` <= 31 caracteres, separado del nombre de función `Formuladora_ChemicalReactorCstr` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Excel / VBA (64-bit) (`mol/s`) | 32-bit (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234068` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122798` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625737` | `0.5126257` |