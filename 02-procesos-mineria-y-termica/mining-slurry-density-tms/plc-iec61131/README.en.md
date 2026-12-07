**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# PLC / CODESYS Integration Guide (IEC 61131-3) — `FB_Formuladora_MiningSlurryTms.st`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `mining_slurry_tms` — Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)
- **Function Block:** `FB_Formuladora_MiningSlurryTms` (`FB_Formuladora_MiningSlurryTms.st`)
- **Dossier SHA-256 Fingerprint:** `d2a2ac134fb80d413904bfc4f007b602a0200179072b071330717859f70f4b52`

---

## 1. Execution Profile & Requirements
- **Static Algebraic Model:** stateless formula evaluation; retains `rLastValidOut` solely for fault fallback holding.
- **Floating-Point Precision:** Verified safe in 32-bit `REAL` arithmetic (`< 0.1%` max relative deviation vs. 64-bit `LREAL`).

## 2. Input/Output Ports & Validated Envelope
| ST Port | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Volumetric slurry flow rate |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Water-compensated vertical loop differential pressure |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Horizontal straight-pipe frictional pressure drop |
| **`out_TMS`** | `TMS` | `t/h` | *(output)* | Dry solids mass tonnage rate |

## 3. Importing into CODESYS 3.5 / TwinCAT 3
1. Import `FB_Formuladora_MiningSlurryTms.st` into your PLC project as a Structured Text (`ST`) `FUNCTION_BLOCK`.
2. Instantiate `fbModel : FB_Formuladora_MiningSlurryTms;` inside a deterministic cyclic task and wire engineering-scaled inputs matching the declared units.
3. Pass the cyclic task scan interval in seconds to `rDtScan_s` (`1`). Pulse `xReset := TRUE` for one scan to re-initialize internal states.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_Formuladora_MiningSlurryTms;
END_VAR

fbModel(
    in_Q_pulp := 737.182, in_dP_exc := 9.97214, in_dP_fric := 2.76055,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Output: fbModel.out_TMS | Valid: fbModel.xValid | Quality: fbModel.iQualityCode *)
```

## 4. Quality & Diagnostic Codes (`iQualityCode`)
| Code | Status | Fallback Behavior |
| :---: | :--- | :--- |
| `0` | `OK` | Nominal evaluation (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Non-finite input (`NaN`/`Inf`); holds last valid output. |
| `2` | `OUT_OF_RANGE_HOLD` | Input outside validated envelope; holds last valid output. |
| `3` | `DOMAIN_GUARD_HOLD` | Internal FPU domain guard triggered or output outside sanity envelope (`[0, 6408.56] t/h`); holds last valid output. |

## 5. Deterministic Verification Vectors (Commissioning)
| Quantile | Engineering Inputs (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | 64-bit `LREAL` Output (`t/h`) | 32-bit `REAL` Output (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1658` |
