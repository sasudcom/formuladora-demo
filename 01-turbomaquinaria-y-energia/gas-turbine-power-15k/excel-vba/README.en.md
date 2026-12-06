**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_gas_turbine_power_15k_excel.txt` / `formuladora_gas_turbine_power_15k.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_power_15k` — Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)
- **Files:** `formuladora_gas_turbine_power_15k_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_gas_turbine_power_15k.bas` (VBA module `ModFrm_GasTurbinePower15k`, UDF `Formuladora_GasTurbinePower15k`)
- **Dossier SHA-256 Fingerprint:** `56e29a3dda225a40ae2f67930111b7fe4df41e56ef3e3f46687e7a2b82200530`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_gas_turbine_power_15k_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_GasTurbinePower15k`.

## 2. Option B — Classic VBA Module (`formuladora_gas_turbine_power_15k.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_gas_turbine_power_15k.bas` (module `ModFrm_GasTurbinePower15k` <= 31 chars, distinct from `Formuladora_GasTurbinePower15k`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Excel / VBA (64-bit) (`MWh`) | 32-bit (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.381476` | `110.3815` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.716863` | `134.7169` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.189008` | `159.189` |