**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_fem_wind_foundation_mr_t_excel.txt` / `formuladora_fem_wind_foundation_mr_t.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mr_t` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mr_t
- **Files:** `formuladora_fem_wind_foundation_mr_t_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_fem_wind_foundation_mr_t.bas` (VBA module `ModFrm_FemWindFoundationMrT`, UDF `Formuladora_FemWindFoundationMrT`)
- **Dossier SHA-256 Fingerprint:** `b471c382eb3182c8216de0d62509c8f34985042001cbe9e4b1a4e93279d7e52c`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_fem_wind_foundation_mr_t_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_FemWindFoundationMrT`.

## 2. Option B — Classic VBA Module (`formuladora_fem_wind_foundation_mr_t.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_fem_wind_foundation_mr_t.bas` (module `ModFrm_FemWindFoundationMrT` <= 31 chars, distinct from `Formuladora_FemWindFoundationMrT`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.52371931` | `-2.52372` |
| **P50** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.59590911` | `-1.595909` |
| **P90** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.0774814927` | `0.07748149` |