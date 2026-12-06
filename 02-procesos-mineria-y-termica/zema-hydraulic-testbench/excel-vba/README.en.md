**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_zema_hydraulic_testbench_excel.txt` / `formuladora_zema_hydraulic_testbench.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `zema_hydraulic_testbench` — ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation
- **Files:** `formuladora_zema_hydraulic_testbench_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_zema_hydraulic_testbench.bas` (VBA module `ModFrm_ZemaHydraulicTestbench`, UDF `Formuladora_ZemaHydraulicTestbench`)
- **Dossier SHA-256 Fingerprint:** `7aae53bd0a8130122868e2d9aa2e3fcbdf74c7cdfae07fa2bf6156e526d686f4`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_zema_hydraulic_testbench_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_ZemaHydraulicTestbench`.

## 2. Option B — Classic VBA Module (`formuladora_zema_hydraulic_testbench.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_zema_hydraulic_testbench.bas` (module `ModFrm_ZemaHydraulicTestbench` <= 31 chars, distinct from `Formuladora_ZemaHydraulicTestbench`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_P_pump` [bar], `in_Q_cool` [L/min]) | Excel / VBA (64-bit) (`W`) | 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_cool=9.71975` | `2339.38024` | `2339.38` |
| **P50** | `in_P_pump=156.2591`, `in_Q_cool=10.17257` | `2483.85246` | `2483.852` |
| **P90** | `in_P_pump=191.4866`, `in_Q_cool=10.16547` | `2950.73574` | `2950.735` |