**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_fem_wind_foundation_mt_c_excel.txt` / `formuladora_fem_wind_foundation_mt_c.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mt_c` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mt_c
- **Files:** `formuladora_fem_wind_foundation_mt_c_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_fem_wind_foundation_mt_c.bas` (VBA module `ModFrm_FemWindFoundationMtC`, UDF `Formuladora_FemWindFoundationMtC`)
- **Dossier SHA-256 Fingerprint:** `aa3dbeef963d17b25991d7a31eebc6b6d08fd3118a19ac947a59c8a65f3fa229`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_fem_wind_foundation_mt_c_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_FemWindFoundationMtC`.

## 2. Option B — Classic VBA Module (`formuladora_fem_wind_foundation_mt_c.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_fem_wind_foundation_mt_c.bas` (module `ModFrm_FemWindFoundationMtC` <= 31 chars, distinct from `Formuladora_FemWindFoundationMtC`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.0272733346` | `0.02727334` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.06260238` | `1.062602` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.72831301` | `1.728313` |