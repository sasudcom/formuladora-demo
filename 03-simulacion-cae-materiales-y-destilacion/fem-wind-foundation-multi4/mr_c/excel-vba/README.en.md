**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_fem_wind_foundation_mr_c_excel.txt` / `formuladora_fem_wind_foundation_mr_c.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `fem_wind_foundation_mr_c` — CAE / 3D Finite Element Simulation — Coupled Circular Wind Foundation Bending Moments — Mr_c
- **Files:** `formuladora_fem_wind_foundation_mr_c_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_fem_wind_foundation_mr_c.bas` (VBA module `ModFrm_FemWindFoundationMrC`, UDF `Formuladora_FemWindFoundationMrC`)
- **Dossier SHA-256 Fingerprint:** `8854155f00f7971cc010a5a660ef8cc506f6fe9201331465b233c186f5cae522`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_fem_wind_foundation_mr_c_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_FemWindFoundationMrC`.

## 2. Option B — Classic VBA Module (`formuladora_fem_wind_foundation_mr_c.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_fem_wind_foundation_mr_c.bas` (module `ModFrm_FemWindFoundationMrC` <= 31 chars, distinct from `Formuladora_FemWindFoundationMrC`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_N` [kN], `in_ecc` [m]) | Excel / VBA (64-bit) (`MN*m/m`) | 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=0` | `0.185848156` | `0.1858482` |
| **P50** | `in_Dbot=20`, `in_Esoil=75`, `in_H1=1.6`, `in_N=2000`, `in_ecc=18` | `1.58459388` | `1.584594` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=1.2`, `in_N=2000`, `in_ecc=26` | `2.83212374` | `2.832124` |