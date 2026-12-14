**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_fem_wind_foundation_mrc_excel.txt` / `formuladora_fem_wind_foundation_mrc.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mrc` — CAE / 3D Finite Element Simulation — Circular Wind Foundation Radial Bending Moment
- **Files:** `formuladora_fem_wind_foundation_mrc_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_fem_wind_foundation_mrc.bas` (VBA module `ModFrm_FemWindFoundationMrc`, UDF `Formuladora_FemWindFoundationMrc`)
- **Dossier SHA-256 Fingerprint:** `7f3142f84da2f63961e396dcfbe84bf07b653232aef146d1d41f5553cc7c31f9`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_fem_wind_foundation_mrc_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_FemWindFoundationMrc`.

## 2. Option B — Classic VBA Module (`formuladora_fem_wind_foundation_mrc.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_fem_wind_foundation_mrc.bas` (module `ModFrm_FemWindFoundationMrc` <= 31 chars, distinct from `Formuladora_FemWindFoundationMrc`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_Econc` [MPa], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.0872119373` | `0.08721194` |
| **P50** | `in_Dbot=20`, `in_Econc=30000`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.68454711` | `1.684547` |
| **P90** | `in_Dbot=23`, `in_Econc=37000`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.77415425` | `2.774154` |