**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# PLC / CODESYS Integration Guide (IEC 61131-3) — `FB_FM_GasTurbineCoKinetics.st`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `gas_turbine_co_kinetics` — Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring
- **Function Block:** `FB_FM_GasTurbineCoKinetics` (`FB_FM_GasTurbineCoKinetics.st`)
- **Dossier SHA-256 Fingerprint:** `160f60ef9d91d1a9c7eb36d3ddaf50bfa1c3e0d06cdbb5db3c0bfab3821bbf38`

---

## 1. Execution Profile & Requirements
- **Static Algebraic Model:** stateless formula evaluation; retains `rLastValidOut` solely for fault fallback holding.
- **Floating-Point Precision:** Requires 64-bit `LREAL` double precision (standard in CODESYS 3.5 / TwinCAT 3).

## 2. Input/Output Ports & Validated Envelope
| ST Port | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Ambient atmospheric pressure |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Ambient air temperature at compressor intake |
| `in_TAT` | `TAT` | `degC` | `[512.068, 550.992]` | Turbine exhaust temperature after expansion |
| `in_TEY` | `TEY` | `MWh` | `[99.4256, 175.354]` | Hourly net electrical energy yield |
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
    in_AP := 1012.4, in_AT := 17.739, in_TAT := 549.9, in_TEY := 133.77, in_TIT := 1088.1,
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
| Quantile | Engineering Inputs (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | 64-bit `LREAL` Output (`mg/m3`) | 32-bit `REAL` Output (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |
