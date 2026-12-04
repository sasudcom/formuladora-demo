**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_centrifugal_pump_power_excel.txt` / `formuladora_centrifugal_pump_power.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento
- **Archivos:** `formuladora_centrifugal_pump_power_excel.txt` (Excel 365 sin macros) y `formuladora_centrifugal_pump_power.bas` (módulo VBA `ModFrm_CentrifugalPumpPower`, función `Formuladora_CentrifugalPumpPower`)
- **Huella SHA-256 del Expediente:** `926c4a274fd96ac94f327e10616019acc96e769d4daf6fa68d8f1570b41fc919`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_centrifugal_pump_power_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_CentrifugalPumpPower`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_centrifugal_pump_power.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_centrifugal_pump_power.bas` (módulo `ModFrm_CentrifugalPumpPower` <= 31 caracteres, separado del nombre de función `Formuladora_CentrifugalPumpPower` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_n` [1/s]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_n=27.160059` | `2228.43763` | `2228.438` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_n=53.736723` | `16982.4755` | `16982.47` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_n=56.312182` | `117242.544` | `117242.5` |