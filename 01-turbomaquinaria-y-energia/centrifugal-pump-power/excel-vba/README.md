**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel (`LAMBDA` y VBA) — `formuladora_centrifugal_pump_power_excel.txt` / `formuladora_centrifugal_pump_power.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento
- **Archivos:** `formuladora_centrifugal_pump_power_excel.txt` (Excel 365 sin macros) y `formuladora_centrifugal_pump_power.bas` (módulo VBA `ModFrm_CentrifugalPumpPower`, función `Formuladora_CentrifugalPumpPower`)
- **Huella SHA-256 del Expediente:** `a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa`

---

## 1. Opción A — Excel 365 sin macros (`LAMBDA`)
Abra `formuladora_centrifugal_pump_power_excel.txt` y copie el bloque **A) EXCEL EN ESPAÑOL** (`;` y coma decimal `,`) en **Fórmulas -> Administrador de nombres -> Nuevo** con el nombre `Formuladora_CentrifugalPumpPower`.

## 2. Opción B — Módulo VBA Clásico (`formuladora_centrifugal_pump_power.bas`)
Pulse `Alt + F11` en Excel -> **Archivo -> Importar archivo...** -> elija `formuladora_centrifugal_pump_power.bas` (módulo `ModFrm_CentrifugalPumpPower` <= 31 caracteres, separado del nombre de función `Formuladora_CentrifugalPumpPower` para evitar `#¿NOMBRE?`).

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2251.98447` | `2251.984` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17270.7409` | `17270.74` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `115253.225` | `115253.2` |