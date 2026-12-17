**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel `LAMBDA` & VBA Fleet Guide — `formuladora_fleet_r4_penmanshiel_full_excel.txt` / `formuladora_fleet_r4_penmanshiel_full.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Archivos / Files:** `formuladora_fleet_r4_penmanshiel_full_excel.txt` & `formuladora_fleet_r4_penmanshiel_full.bas` (`ModFl_R4PenmanshielFull`, UDF `FormuladoraFl_R4PenmanshielFull(in_v_wind, in_T_amb, kappa_c_2)`)
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Multi-Asset Spreadsheet Usage
- Place operating variables (`in_v_wind, in_T_amb`) and per-asset parameters (`kappa_c_2`) as columns of your fleet table and call `=FormuladoraFl_R4PenmanshielFull(...)`.
- **Macro-free Excel 365 (`LAMBDA`):** copy section `C) EXCEL IN ENGLISH` from `formuladora_fleet_r4_penmanshiel_full_excel.txt` into Name Manager under `FormuladoraFl_R4PenmanshielFull`.
- **Classic Excel (VBA):** import `formuladora_fleet_r4_penmanshiel_full.bas` via `Alt + F11` (module `ModFl_R4PenmanshielFull` <= 31 chars, distinct from `FormuladoraFl_R4PenmanshielFull`).

## 2. Per-Asset Latent Parameters (`kappa_m`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 3. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`kW`) | 32-bit Output (`kW`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_2=-0.493313` | `in_v_wind=4.82`, `in_T_amb=10.72` | `127.439333` | `127.4393` |
| **K_MIN_P50** | `c_2=-0.493313` | `in_v_wind=7.16`, `in_T_amb=3.07` | `551.972457` | `551.9724` |
| **K_MIN_P90** | `c_2=-0.493313` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1803.94344` | `1803.943` |
| **K_MED_P10** | `c_2=-0.481769` | `in_v_wind=4.82`, `in_T_amb=10.72` | `132.928212` | `132.9282` |
| **K_MED_P50** | `c_2=-0.481769` | `in_v_wind=7.16`, `in_T_amb=3.07` | `571.633243` | `571.6331` |
| **K_MED_P90** | `c_2=-0.481769` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1820.64064` | `1820.64` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
