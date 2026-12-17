**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel `LAMBDA` & VBA Fleet Guide — `formuladora_fleet_r1_heatpump_arotherm_excel.txt` / `formuladora_fleet_r1_heatpump_arotherm.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r1_heatpump_arotherm` — Flota de bombas de calor aire-agua R290 en operación (15 unidades)
- **Archivos / Files:** `formuladora_fleet_r1_heatpump_arotherm_excel.txt` & `formuladora_fleet_r1_heatpump_arotherm.bas` (`ModFl_R1HeatpumpArotherm`, UDF `FormuladoraFl_R1HeatpumpArother(in_Q_heat, in_T_flow, in_T_outside, in_P_nom, kappa_c_comp)`)
- **SHA-256:** `36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de`

---

## 1. Multi-Asset Spreadsheet Usage
- Place operating variables (`in_Q_heat, in_T_flow, in_T_outside, in_P_nom`) and per-asset parameters (`kappa_c_comp`) as columns of your fleet table and call `=FormuladoraFl_R1HeatpumpArother(...)`.
- **Macro-free Excel 365 (`LAMBDA`):** copy section `C) EXCEL IN ENGLISH` from `formuladora_fleet_r1_heatpump_arotherm_excel.txt` into Name Manager under `FormuladoraFl_R1HeatpumpArother`.
- **Classic Excel (VBA):** import `formuladora_fleet_r1_heatpump_arotherm.bas` via `Alt + F11` (module `ModFl_R1HeatpumpArotherm` <= 31 chars, distinct from `FormuladoraFl_R1HeatpumpArother`).

## 2. Per-Asset Latent Parameters (`kappa_m`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_comp` | `c_comp` | `1` | `[0.231005, 0.40035]` | `[0.183531, 0.40035]` | `0.270047` |

## 3. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`W`) | 32-bit Output (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_comp=0.231005` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `436.633048` | `436.6331` |
| **K_MIN_P50** | `c_comp=0.231005` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `577.26194` | `577.2621` |
| **K_MIN_P90** | `c_comp=0.231005` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `872.080283` | `872.0811` |
| **K_MED_P10** | `c_comp=0.270047` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `473.22607` | `473.2261` |
| **K_MED_P50** | `c_comp=0.270047` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `628.018128` | `628.0183` |
| **K_MED_P90** | `c_comp=0.270047` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `958.326705` | `958.3276` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
