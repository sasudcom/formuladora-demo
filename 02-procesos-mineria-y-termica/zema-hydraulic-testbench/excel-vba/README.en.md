**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_zema_hydraulic_testbench_excel.txt` / `formuladora_zema_hydraulic_testbench.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `zema_hydraulic_testbench` — ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation
- **Files:** `formuladora_zema_hydraulic_testbench_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_zema_hydraulic_testbench.bas` (VBA module `ModFrm_ZemaHydraulicTestbench`, UDF `Formuladora_ZemaHydraulicTestbench`)
- **Dossier SHA-256 Fingerprint:** `980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_zema_hydraulic_testbench_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_ZemaHydraulicTestbench`.

## 2. Option B — Classic VBA Module (`formuladora_zema_hydraulic_testbench.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_zema_hydraulic_testbench.bas` (module `ModFrm_ZemaHydraulicTestbench` <= 31 chars, distinct from `Formuladora_ZemaHydraulicTestbench`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_P_pump` [bar], `in_Q_work` [L/min], `in_T_oil` [degC]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_work=7.82873`, `in_T_oil=44.5547` | `2337.74524` | `2337.746` |
| **P50** | `in_P_pump=156.2591`, `in_Q_work=7.83765`, `in_T_oil=36.2562` | `2481.01632` | `2481.017` |
| **P90** | `in_P_pump=191.4866`, `in_Q_work=0.0013`, `in_T_oil=35.3358` | `2951.85363` | `2951.854` |