**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_chemical_reactor_cstr_excel.txt` / `formuladora_chemical_reactor_cstr.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `chemical_reactor_cstr` — Chemical Processing — Continuous CSTR Molar Production Rate
- **Files:** `formuladora_chemical_reactor_cstr_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_chemical_reactor_cstr.bas` (VBA module `ModFrm_ChemicalReactorCstr`, UDF `Formuladora_ChemicalReactorCstr`)
- **Dossier SHA-256 Fingerprint:** `875825512a55093ef1716d8b2c4bde8b4545e3360cb99783caeccc2e129d47ee`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_chemical_reactor_cstr_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_ChemicalReactorCstr`.

## 2. Option B — Classic VBA Module (`formuladora_chemical_reactor_cstr.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_chemical_reactor_cstr.bas` (module `ModFrm_ChemicalReactorCstr` <= 31 chars, distinct from `Formuladora_ChemicalReactorCstr`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Excel / VBA (64-bit) (`mol/s`) | 32-bit (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.106671059` | `0.1066711` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.242995019` | `0.242995` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512534837` | `0.5125348` |