**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# PLC / CODESYS Integration Guide (IEC 61131-3) — `FB_FM_ElectricMotorThermal.st`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `electric_motor_thermal` — Electrical Machines — Steady-State Winding Temperature Under Forced Convection
- **Function Block:** `FB_FM_ElectricMotorThermal` (`FB_FM_ElectricMotorThermal.st`)
- **Dossier SHA-256 Fingerprint:** `640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7`

---

## 1. Execution Profile & Requirements
- **Static Algebraic Model:** stateless formula evaluation; retains `rLastValidOut` solely for fault fallback holding.
- **Floating-Point Precision:** Verified safe in 32-bit `REAL` arithmetic (`< 0.1%` max relative deviation vs. 64-bit `LREAL`).

## 2. Input/Output Ports & Validated Envelope
| ST Port | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_base` | `G_base` | `W/K` | `[13.3088, 30.045]` | Natural basal thermal conductance |
| `in_G_forced` | `G_forced` | `W/K` | `[8.84845, 24.0596]` | Nominal forced-air thermal conductance |
| `in_I` | `I` | `A` | `[19.0632, 107.292]` | RMS winding electrical current |
| `in_P_other` | `P_other` | `W` | `[32.3918, 285]` | Auxiliary iron and mechanical heat dissipation |
| `in_R_amb` | `R_amb` | `ohm` | `[0.100579, 0.343439]` | Winding electrical resistance at ambient temperature |
| `in_T_amb` | `T_amb` | `K` | `[277.151, 316.627]` | Ambient cooling air temperature |
| `in_alpha_R` | `alpha_R` | `1/K` | `[0.00376093, 0.00408973]` | Temperature coefficient of winding resistance |
| `in_v_air` | `v_air` | `m/s` | `[0.376148, 6.12306]` | Measured cooling air velocity |
| `in_v_rated` | `v_rated` | `m/s` | `[1.98594, 5.09963]` | Rated reference cooling air velocity |
| **`out_T_w`** | `T_w` | `K` | *(output)* | Steady-state stator winding temperature |

## 3. Importing into CODESYS 3.5 / TwinCAT 3
1. Import `FB_FM_ElectricMotorThermal.st` into your PLC project as a Structured Text (`ST`) `FUNCTION_BLOCK`.
2. Instantiate `fbModel : FB_FM_ElectricMotorThermal;` inside a deterministic cyclic task and wire engineering-scaled inputs matching the declared units.
3. Pass the cyclic task scan interval in seconds to `rDtScan_s` (`1`). Pulse `xReset := TRUE` for one scan to re-initialize internal states.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_ElectricMotorThermal;
END_VAR

fbModel(
    in_G_base := 23.0488, in_G_forced := 17.4961, in_I := 61.487, in_P_other := 136.401, in_R_amb := 0.238174, in_T_amb := 297.05, in_alpha_R := 0.00388296, in_v_air := 2.13209, in_v_rated := 3.34425,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Output: fbModel.out_T_w | Valid: fbModel.xValid | Quality: fbModel.iQualityCode *)
```

## 4. Quality & Diagnostic Codes (`iQualityCode`)
| Code | Status | Fallback Behavior |
| :---: | :--- | :--- |
| `0` | `OK` | Nominal evaluation (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Non-finite input (`NaN`/`Inf`); holds last valid output. |
| `2` | `OUT_OF_RANGE_HOLD` | Input outside validated envelope; holds last valid output. |
| `3` | `DOMAIN_GUARD_HOLD` | Internal FPU domain guard triggered or output outside sanity envelope (`[0, 1161.5] K`); holds last valid output. |

## 5. Deterministic Verification Vectors (Commissioning)
| Quantile | Engineering Inputs (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | 64-bit `LREAL` Output (`K`) | 32-bit `REAL` Output (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.073612` | `301.0736` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `327.946864` | `327.9468` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.776377` | `374.7764` |
