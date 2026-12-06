**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# PLC / CODESYS Integration Guide (IEC 61131-3) — `FB_FM_GasTurbineCoKinetics.st`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Function Block:** `FB_FM_GasTurbineCoKinetics` (`FB_FM_GasTurbineCoKinetics.st`)
- **Dossier SHA-256 Fingerprint:** `b88c2575ca5c1c048592a2ca91c304cc6bd11d5568c795ff24eba8054609baef`

---

## 1. Execution Profile & Requirements
- **Static Algebraic Model:** stateless formula evaluation; retains `rLastValidOut` solely for fault fallback holding.
- **Floating-Point Precision:** Verified safe in 32-bit `REAL` arithmetic (`< 0.1%` max relative deviation vs. 64-bit `LREAL`).

## 2. Input/Output Ports & Validated Envelope
| ST Port | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AH` | `AH` | `percent` | `[26.777, 100.2]` | Ambient relative humidity |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Turbine inlet combustion temperature |
| **`out_CO`** | `CO` | `mg/m3` | *(output)* | Exhaust Carbon Monoxide mass concentration |

## 3. Importing into CODESYS 3.5 / TwinCAT 3
1. Import `FB_FM_GasTurbineCoKinetics.st` into your PLC project as a Structured Text (`ST`) `FUNCTION_BLOCK`.
2. Instantiate `fbModel : FB_FM_GasTurbineCoKinetics;` inside a deterministic cyclic task and wire engineering-scaled inputs matching the declared units.
3. Pass the cyclic task scan interval in seconds to `rDtScan_s` (`3600`). Pulse `xReset := TRUE` for one scan to re-initialize internal states.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_GasTurbineCoKinetics;
END_VAR

fbModel(
    in_AH := 82.781, in_TIT := 1088.1,
    rDtScan_s := 3600,
    xReset := FALSE
);
(* Output: fbModel.out_CO | Valid: fbModel.xValid | Quality: fbModel.iQualityCode *)
```

## 4. Quality & Diagnostic Codes (`iQualityCode`)
| Code | Status | Fallback Behavior |
| :---: | :--- | :--- |
| `0` | `OK` | Nominal evaluation (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Non-finite input (`NaN`/`Inf`); holds last valid output. |
| `2` | `OUT_OF_RANGE_HOLD` | Input outside validated envelope; holds last valid output. |
| `3` | `DOMAIN_GUARD_HOLD` | Internal FPU domain guard triggered or output outside sanity envelope (`[0, 264.616] mg/m3`); holds last valid output. |

## 5. Deterministic Verification Vectors (Commissioning)
| Quantile | Engineering Inputs (`in_AH` [percent], `in_TIT` [degC]) | 64-bit `LREAL` Output (`mg/m3`) | 32-bit `REAL` Output (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AH=59.612`, `in_TIT=1099.9` | `0.844944719` | `0.8449454` |
| **P50** | `in_AH=95.714`, `in_TIT=1084.7` | `1.97949542` | `1.979497` |
| **P90** | `in_AH=62.787`, `in_TIT=1047.3` | `4.99301621` | `4.992998` |
