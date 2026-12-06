**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_mining_slurry_tms_excel.txt` / `formuladora_mining_slurry_tms.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `mining_slurry_tms` — Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)
- **Files:** `formuladora_mining_slurry_tms_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_mining_slurry_tms.bas` (VBA module `ModFrm_MiningSlurryTms`, UDF `Formuladora_MiningSlurryTms`)
- **Dossier SHA-256 Fingerprint:** `f345828231bca4052594ed63c864a56c9d98b26c18232faed864a631bb9db343`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_mining_slurry_tms_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_MiningSlurryTms`.

## 2. Option B — Classic VBA Module (`formuladora_mining_slurry_tms.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_mining_slurry_tms.bas` (module `ModFrm_MiningSlurryTms` <= 31 chars, distinct from `Formuladora_MiningSlurryTms`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Excel / VBA (64-bit) (`t/h`) | 32-bit (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |