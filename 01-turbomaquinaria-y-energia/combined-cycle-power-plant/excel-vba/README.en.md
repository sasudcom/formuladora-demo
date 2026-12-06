**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_combined_cycle_plant_excel.txt` / `formuladora_combined_cycle_plant.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `combined_cycle_plant` — Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)
- **Files:** `formuladora_combined_cycle_plant_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_combined_cycle_plant.bas` (VBA module `ModFrm_CombinedCyclePlant`, UDF `Formuladora_CombinedCyclePlant`)
- **Dossier SHA-256 Fingerprint:** `d49e798b5d12da4c44db8c3338164aea5ad29909656c01556eed1d522ae36932`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_combined_cycle_plant_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_CombinedCyclePlant`.

## 2. Option B — Classic VBA Module (`formuladora_combined_cycle_plant.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_combined_cycle_plant.bas` (module `ModFrm_CombinedCyclePlant` <= 31 chars, distinct from `Formuladora_CombinedCyclePlant`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Excel / VBA (64-bit) (`MW`) | 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |