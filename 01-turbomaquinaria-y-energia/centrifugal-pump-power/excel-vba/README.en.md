**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_centrifugal_pump_power_excel.txt` / `formuladora_centrifugal_pump_power.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `centrifugal_pump_power` — Industrial Centrifugal Pumps — Drive Electrical Power
- **Files:** `formuladora_centrifugal_pump_power_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_centrifugal_pump_power.bas` (VBA module `ModFrm_CentrifugalPumpPower`, UDF `Formuladora_CentrifugalPumpPower`)
- **Dossier SHA-256 Fingerprint:** `a2845ed0f81b8e0b3fa7a52e602db61cd17d3842814dc2c63f08f54422f8db87`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_centrifugal_pump_power_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_CentrifugalPumpPower`.

## 2. Option B — Classic VBA Module (`formuladora_centrifugal_pump_power.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_centrifugal_pump_power.bas` (module `ModFrm_CentrifugalPumpPower` <= 31 chars, distinct from `Formuladora_CentrifugalPumpPower`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2251.98446` | `2251.984` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17270.7409` | `17270.74` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `115253.225` | `115253.2` |