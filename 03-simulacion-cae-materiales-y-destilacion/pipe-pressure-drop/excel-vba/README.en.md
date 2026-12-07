**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel (`LAMBDA` & VBA) Guide — `formuladora_pipe_pressure_drop_excel.txt` / `formuladora_pipe_pressure_drop.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `pipe_pressure_drop` — Industrial Piping — Frictional Pressure Drop Across Process Lines
- **Files:** `formuladora_pipe_pressure_drop_excel.txt` (macro-free Excel 365 `LAMBDA`) and `formuladora_pipe_pressure_drop.bas` (VBA module `ModFrm_PipePressureDrop`, UDF `Formuladora_PipePressureDrop`)
- **Dossier SHA-256 Fingerprint:** `e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4`

---

## 1. Option A — Macro-Free Excel 365 (`LAMBDA`)
Open `formuladora_pipe_pressure_drop_excel.txt` and copy section **C) EXCEL IN ENGLISH / INTERNATIONAL** (`,`) into **Formulas -> Name Manager -> New** under `Formuladora_PipePressureDrop`.

## 2. Option B — Classic VBA Module (`formuladora_pipe_pressure_drop.bas`)
Press `Alt + F11` in Excel -> **File -> Import File...** -> select `formuladora_pipe_pressure_drop.bas` (module `ModFrm_PipePressureDrop` <= 31 chars, distinct from `Formuladora_PipePressureDrop`).

## 3. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | Excel / VBA (64-bit) (`Pa`) | 32-bit (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |