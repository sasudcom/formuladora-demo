**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_stodola_steam_turbine_excel.txt` / `formuladora_stodola_steam_turbine.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `stodola_steam_turbine` — Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)
- **Files:** `formuladora_stodola_steam_turbine_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_stodola_steam_turbine.bas` (VBA module `ModFrm_StodolaSteamTurbine`, UDF `Formuladora_StodolaSteamTurbine`)
- **Dossier SHA-256 Fingerprint:** `58fdc964f6a0dac7c5ade5a27f946044710d7ca57f8ff102409caf06c068325a`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_stodola_steam_turbine_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_StodolaSteamTurbine`.

## 2. Option B — Classic VBA Module (`formuladora_stodola_steam_turbine.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_stodola_steam_turbine.bas` (module `ModFrm_StodolaSteamTurbine` <= 31 chars, distinct from `Formuladora_StodolaSteamTurbine`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | Excel / VBA (64-bit) (`kg/s`) | 32-bit (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |