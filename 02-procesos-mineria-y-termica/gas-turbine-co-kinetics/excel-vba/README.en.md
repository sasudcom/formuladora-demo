**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_gas_turbine_co_kinetics_excel.txt` / `formuladora_gas_turbine_co_kinetics.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Files:** `formuladora_gas_turbine_co_kinetics_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_gas_turbine_co_kinetics.bas` (VBA module `ModFrm_GasTurbineCoKinetics`, UDF `Formuladora_GasTurbineCoKinetics`)
- **Dossier SHA-256 Fingerprint:** `d13be89eaca8f30a87e9a0a01f1c3bd0b29ea76e536d75958c6c153f7161b37e`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_gas_turbine_co_kinetics_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_GasTurbineCoKinetics`.

## 2. Option B — Classic VBA Module (`formuladora_gas_turbine_co_kinetics.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_gas_turbine_co_kinetics.bas` (module `ModFrm_GasTurbineCoKinetics` <= 31 chars, distinct from `Formuladora_GasTurbineCoKinetics`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | Excel / VBA (64-bit) (`mg/m3`) | 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |