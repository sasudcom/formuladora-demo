**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# PLC / CODESYS Integration Guide (IEC 61131-3) — `FB_FM_TransientThermalInertia.st`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `transient_thermal_inertia` — Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia
- **Function Block:** `FB_FM_TransientThermalInertia` (`FB_FM_TransientThermalInertia.st`)
- **Dossier SHA-256 Fingerprint:** `d2a69325204168a5c656be0a4107eb5fb323b38918630eb6ebccbb46fe45796c`

---

## 1. Execution Profile & Requirements
- **Stateful Dynamic Model (`rDtScan_s = 5 s`):** uses causal internal memory (`O(1)` modulo ring-buffer `FIFO` and/or `ZOH` filter). Call inside a deterministic cyclic task at `rDtScan_s = 5 s` (`±5%` tolerance on dead-time channels; larger deviations raise `iQualityCode = 4`).
- **Floating-Point Precision:** Verified safe in 32-bit `REAL` arithmetic (`< 0.1%` max relative deviation vs. 64-bit `LREAL`).

## 2. Input/Output Ports & Validated Envelope
| ST Port | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(output)* | Objetivo anónimo y |

## 3. Importing into CODESYS 3.5 / TwinCAT 3
1. Import `FB_FM_TransientThermalInertia.st` into your PLC project as a Structured Text (`ST`) `FUNCTION_BLOCK`.
2. Instantiate `fbModel : FB_FM_TransientThermalInertia;` inside a deterministic cyclic task and wire engineering-scaled inputs matching the declared units.
3. Pass the cyclic task scan interval in seconds to `rDtScan_s` (`5`). Pulse `xReset := TRUE` for one scan to re-initialize internal states.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_TransientThermalInertia;
END_VAR

fbModel(
    in_x1 := 296.314, in_x2 := 6149.06, in_x3 := 199.931,
    rDtScan_s := 5,
    xReset := FALSE
);
(* Output: fbModel.out_y | Valid: fbModel.xValid | Quality: fbModel.iQualityCode *)
```

## 4. Quality & Diagnostic Codes (`iQualityCode`)
| Code | Status | Fallback Behavior |
| :---: | :--- | :--- |
| `0` | `OK` | Nominal evaluation (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Non-finite input (`NaN`/`Inf`) or `rDtScan_s <= 0`; holds last valid output. |
| `2` | `OUT_OF_RANGE_HOLD` | Input outside validated envelope; holds last valid output. |
| `3` | `DOMAIN_GUARD_HOLD` | Internal FPU domain guard triggered or output outside sanity envelope (`[0, 738.104] K`); holds last valid output. |

## 5. Deterministic Verification Vectors (Commissioning)
| Quantile | Engineering Inputs (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | 64-bit `LREAL` Output (`K`) | 32-bit `REAL` Output (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |

### Multi-Step Dynamic Commissioning Sequence (`P10 -> P90` Step, `dt = 5 s`)
| Step `k` | `reset` | Input Profile | Expected 64-bit Output (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.543315` |
| `1` | `FALSE` | `P90` | `304.623899` |
| `2` | `FALSE` | `P90` | `307.543288` |
| `3` | `FALSE` | `P90` | `310.293974` |
| `4` | `FALSE` | `P90` | `312.885707` |
