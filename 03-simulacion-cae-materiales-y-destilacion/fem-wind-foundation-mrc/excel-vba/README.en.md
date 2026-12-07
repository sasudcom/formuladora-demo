**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_fem_wind_foundation_mrc_excel.txt` / `formuladora_fem_wind_foundation_mrc.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mrc` — CAE / 3D Finite Element Simulation — Circular Wind Foundation Radial Bending Moment
- **Files:** `formuladora_fem_wind_foundation_mrc_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_fem_wind_foundation_mrc.bas` (VBA module `ModFrm_FemWindFoundationMrc`, UDF `Formuladora_FemWindFoundationMrc`)
- **Dossier SHA-256 Fingerprint:** `d79d6a20c00b2e6d1a9969a3e286ea54ad23f2bf18292d6a6e599a7cacabaa06`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_fem_wind_foundation_mrc_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_FemWindFoundationMrc`.

## 2. Option B — Classic VBA Module (`formuladora_fem_wind_foundation_mrc.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_fem_wind_foundation_mrc.bas` (module `ModFrm_FemWindFoundationMrc` <= 31 chars, distinct from `Formuladora_FemWindFoundationMrc`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.18336995` | `0.1833699` |
| **P50** | `in_Dbot=20`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.56981959` | `1.56982` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.8360954` | `2.836096` |