**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_fem_wind_foundation_mt_t_excel.txt` / `formuladora_fem_wind_foundation_mt_t.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mt_t` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mt_t
- **Files:** `formuladora_fem_wind_foundation_mt_t_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_fem_wind_foundation_mt_t.bas` (VBA module `ModFrm_FemWindFoundationMtT`, UDF `Formuladora_FemWindFoundationMtT`)
- **Dossier SHA-256 Fingerprint:** `8f0b4d627c45a0d9328e37573c515ed89f0b93aa475f7e7a234809a4816efe64`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_fem_wind_foundation_mt_t_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_FemWindFoundationMtT`.

## 2. Option B — Classic VBA Module (`formuladora_fem_wind_foundation_mt_t.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_fem_wind_foundation_mt_t.bas` (module `ModFrm_FemWindFoundationMtT` <= 31 chars, distinct from `Formuladora_FemWindFoundationMtT`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_H3` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20`, `in_H1=1.2`, `in_H2=2`, `in_H3=1.6`, `in_N=2000`, `in_ecc=26` | `-1.06982335` | `-1.069823` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_H3=0.8`, `in_N=2000`, `in_ecc=18` | `-0.563595848` | `-0.5635959` |
| **P90** | `in_Dbot=19.52819`, `in_H1=0.87827`, `in_H2=1.37375`, `in_H3=1.16383`, `in_N=2071.3077`, `in_ecc=0` | `0.046601789` | `0.04660179` |