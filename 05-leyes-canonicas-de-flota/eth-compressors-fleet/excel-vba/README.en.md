**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Microsoft Excel `LAMBDA` & VBA Fleet Guide — `formuladora_fleet_r5_eth_exp_compressors_excel.txt` / `formuladora_fleet_r5_eth_exp_compressors.bas`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora (Fleet)**  
- **Caso / Case:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Archivos / Files:** `formuladora_fleet_r5_eth_exp_compressors_excel.txt` & `formuladora_fleet_r5_eth_exp_compressors.bas` (`ModFl_R5EthExpCompressors`, UDF `FormuladoraFl_R5EthExpCompresso(in_p_suc, in_p_dis, in_T_suc, kappa_c_cl)`)
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Multi-Asset Spreadsheet Usage
- Place operating variables (`in_p_suc, in_p_dis, in_T_suc`) and per-asset parameters (`kappa_c_cl`) as columns of your fleet table and call `=FormuladoraFl_R5EthExpCompresso(...)`.
- **Macro-free Excel 365 (`LAMBDA`):** copy section `C) EXCEL IN ENGLISH` from `formuladora_fleet_r5_eth_exp_compressors_excel.txt` into Name Manager under `FormuladoraFl_R5EthExpCompresso`.
- **Classic Excel (VBA):** import `formuladora_fleet_r5_eth_exp_compressors.bas` via `Alt + F11` (module `ModFl_R5EthExpCompressors` <= 31 chars, distinct from `FormuladoraFl_R5EthExpCompresso`).

## 2. Per-Asset Latent Parameters (`kappa_m`)
| Asset Param `kappa_m` | Field | SI Unit | Observed Fleet Band (warn `8`) | Hold Band (code `6`) | Median SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 3. Deterministic Product Check Vectors (`X x kappa`)
| Case | `kappa_m` (SI) | Plant Inputs | 64-bit Output (`1`) | 32-bit Output (`1`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_cl=0.0237747` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.607843798` | `0.6078438` |
| **K_MIN_P50** | `c_cl=0.0237747` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.822880503` | `0.8228805` |
| **K_MIN_P90** | `c_cl=0.0237747` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.833394101` | `0.8333942` |
| **K_MED_P10** | `c_cl=0.0338438` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.528719715` | `0.5287197` |
| **K_MED_P50** | `c_cl=0.0338438` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.781938069` | `0.7819381` |
| **K_MED_P90** | `c_cl=0.0338438` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.80885086` | `0.8088509` |

## Commissioning New Assets (`kappa_m`)
Calibrate `kappa_m` for a new asset (few-shot SCADA or zero-shot nameplate prior) and generate ready-to-paste deployment snippets:
```bash
the Formuladora fleet commissioning workflow
```
