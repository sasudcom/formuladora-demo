**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_gas_turbine_co_kinetics_excel.txt` / `formuladora_gas_turbine_co_kinetics.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Files:** `formuladora_gas_turbine_co_kinetics_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_gas_turbine_co_kinetics.bas` (VBA module `ModFrm_GasTurbineCoKinetics`, UDF `Formuladora_GasTurbineCoKinetics`)
- **Dossier SHA-256 Fingerprint:** `7ddfbb2fc5925baae3ab92bfe783f1847c3376b894e8bf873b4c871f1c24ac49`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_gas_turbine_co_kinetics_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_GasTurbineCoKinetics`.

## 2. Option B — Classic VBA Module (`formuladora_gas_turbine_co_kinetics.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_gas_turbine_co_kinetics.bas` (module `ModFrm_GasTurbineCoKinetics` <= 31 chars, distinct from `Formuladora_GasTurbineCoKinetics`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_TIT` [degC]) | Excel / VBA (64-bit) (`mg/m3`) | 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_TIT=1099.9` | `1.06544425` | `1.06544` |
| **P50** | `in_TIT=1084.7` | `1.75163797` | `1.751636` |
| **P90** | `in_TIT=1047.3` | `6.24983041` | `6.249823` |