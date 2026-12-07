**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_concrete_strength_uci165_excel.txt` / `formuladora_concrete_strength_uci165.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `concrete_strength_uci165` — Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)
- **Files:** `formuladora_concrete_strength_uci165_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_concrete_strength_uci165.bas` (VBA module `ModFrm_ConcreteStrengthUci165`, UDF `Formuladora_ConcreteStrengthUci165`)
- **Dossier SHA-256 Fingerprint:** `07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_concrete_strength_uci165_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_ConcreteStrengthUci165`.

## 2. Option B — Classic VBA Module (`formuladora_concrete_strength_uci165.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_concrete_strength_uci165.bas` (module `ModFrm_ConcreteStrengthUci165` <= 31 chars, distinct from `Formuladora_ConcreteStrengthUci165`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Excel / VBA (64-bit) (`MPa`) | 32-bit (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727526` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604841` | `37.36048` |