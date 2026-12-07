**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_concrete_strength_uci165_excel.txt` / `formuladora_concrete_strength_uci165.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `concrete_strength_uci165` — Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)
- **Archivos:** `formuladora_concrete_strength_uci165_excel.txt` (Excel 365 sin macros) y `formuladora_concrete_strength_uci165.bas` (módulo VBA `ModFrm_ConcreteStrengthUci165`, función `Formuladora_ConcreteStrengthUci165`)
- **Huella SHA-256 del Expediente:** `07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_concrete_strength_uci165_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_ConcreteStrengthUci165`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_concrete_strength_uci165.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_concrete_strength_uci165.bas` (módulo `ModFrm_ConcreteStrengthUci165` <= 31 caracteres, separado del nombre de función `Formuladora_ConcreteStrengthUci165` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Excel / VBA (64-bit) (`MPa`) | 32-bit (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727526` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604841` | `37.36048` |