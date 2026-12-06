**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_nasa_airfoil_ml_distilled_excel.txt` / `formuladora_nasa_airfoil_ml_distilled.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `nasa_airfoil_ml_distilled` — ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Files:** `formuladora_nasa_airfoil_ml_distilled_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_nasa_airfoil_ml_distilled.bas` (VBA module `ModFrm_NasaAirfoilMlDistilled`, UDF `Formuladora_NasaAirfoilMlDistilled`)
- **Dossier SHA-256 Fingerprint:** `bf951bd273ca9ddfc8cc9e94ccb9d42b8c5dc819b9d131fb850631914727c516`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_nasa_airfoil_ml_distilled_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_NasaAirfoilMlDistilled`.

## 2. Option B — Classic VBA Module (`formuladora_nasa_airfoil_ml_distilled.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_nasa_airfoil_ml_distilled.bas` (module `ModFrm_NasaAirfoilMlDistilled` <= 31 chars, distinct from `Formuladora_NasaAirfoilMlDistilled`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | Excel / VBA (64-bit) (`dB`) | 32-bit (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.992097` | `121.9921` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `130.986371` | `130.9864` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `128.337103` | `128.3371` |