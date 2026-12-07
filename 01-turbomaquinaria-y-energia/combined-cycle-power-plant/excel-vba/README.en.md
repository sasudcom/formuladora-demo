**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_combined_cycle_plant_excel.txt` / `formuladora_combined_cycle_plant.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `combined_cycle_plant` — Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)
- **Files:** `formuladora_combined_cycle_plant_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_combined_cycle_plant.bas` (VBA module `ModFrm_CombinedCyclePlant`, UDF `Formuladora_CombinedCyclePlant`)
- **Dossier SHA-256 Fingerprint:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_combined_cycle_plant_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_CombinedCyclePlant`.

## 2. Option B — Classic VBA Module (`formuladora_combined_cycle_plant.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_combined_cycle_plant.bas` (module `ModFrm_CombinedCyclePlant` <= 31 chars, distinct from `Formuladora_CombinedCyclePlant`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Excel / VBA (64-bit) (`MW`) | 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |