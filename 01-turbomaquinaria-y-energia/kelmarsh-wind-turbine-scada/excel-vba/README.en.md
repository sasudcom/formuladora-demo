**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_kelmarsh_wind_scada_excel.txt` / `formuladora_kelmarsh_wind_scada.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `kelmarsh_wind_scada` — Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve
- **Files:** `formuladora_kelmarsh_wind_scada_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_kelmarsh_wind_scada.bas` (VBA module `ModFrm_KelmarshWindScada`, UDF `Formuladora_KelmarshWindScada`)
- **Dossier SHA-256 Fingerprint:** `bf9690737b95c2c60a21fc0ca7340a96ae9c662f7f949e0c9c71c789bf112b58`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_kelmarsh_wind_scada_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_KelmarshWindScada`.

## 2. Option B — Classic VBA Module (`formuladora_kelmarsh_wind_scada.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_kelmarsh_wind_scada.bas` (module `ModFrm_KelmarshWindScada` <= 31 chars, distinct from `Formuladora_KelmarshWindScada`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_T_amb` [degC], `in_v_wind` [m/s]) | Excel / VBA (64-bit) (`kW`) | 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |