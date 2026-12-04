**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# PLC / CODESYS Integration Guide (IEC 61131-3) — `FB_FM_StodolaSteamTurbine.st`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `stodola_steam_turbine` — Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)
- **Function Block:** `FB_FM_StodolaSteamTurbine` (`FB_FM_StodolaSteamTurbine.st`)
- **Dossier SHA-256 Fingerprint:** `58fdc964f6a0dac7c5ade5a27f946044710d7ca57f8ff102409caf06c068325a`

---

## 1. Execution Profile & Requirements
- **Static Algebraic Model:** stateless formula evaluation; retains `rLastValidOut` solely for fault fallback holding.
- **Floating-Point Precision:** Verified safe in 32-bit `REAL` arithmetic (`< 0.1%` max relative deviation vs. 64-bit `LREAL`).

## 2. Input/Output Ports & Validated Envelope
| ST Port | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `Pa` | `[390042, 1.6048e+06]` | Canal anónimo x1 |
| `in_x2` | `x2` | `Pa` | `[43859.5, 1.26563e+06]` | Canal anónimo x2 |
| `in_x3` | `x3` | `kg/m3` | `[3.4013, 14.1031]` | Canal anónimo x3 |
| `in_x4` | `x4` | `m2` | `[0.000765893, 0.00452802]` | Canal anónimo x4 |
| **`out_y`** | `y` | `kg/s` | *(output)* | Objetivo anónimo y |

## 3. Importing into CODESYS 3.5 / TwinCAT 3
1. Import `FB_FM_StodolaSteamTurbine.st` into your PLC project as a Structured Text (`ST`) `FUNCTION_BLOCK`.
2. Instantiate `fbModel : FB_FM_StodolaSteamTurbine;` inside a deterministic cyclic task and wire engineering-scaled inputs matching the declared units.
3. Pass the cyclic task scan interval in seconds to `rDtScan_s` (`1`). Pulse `xReset := TRUE` for one scan to re-initialize internal states.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_StodolaSteamTurbine;
END_VAR

fbModel(
    in_x1 := 976279, in_x2 := 600192, in_x3 := 8.69827, in_x4 := 0.00271621,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Output: fbModel.out_y | Valid: fbModel.xValid | Quality: fbModel.iQualityCode *)
```

## 4. Quality & Diagnostic Codes (`iQualityCode`)
| Code | Status | Fallback Behavior |
| :---: | :--- | :--- |
| `0` | `OK` | Nominal evaluation (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Non-finite input (`NaN`/`Inf`); holds last valid output. |
| `2` | `OUT_OF_RANGE_HOLD` | Input outside validated envelope; holds last valid output. |
| `3` | `DOMAIN_GUARD_HOLD` | Internal FPU domain guard triggered or output outside sanity envelope (`[0, 69.8608] kg/s`); holds last valid output. |

## 5. Deterministic Verification Vectors (Commissioning)
| Quantile | Engineering Inputs (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | 64-bit `LREAL` Output (`kg/s`) | 32-bit `REAL` Output (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |
