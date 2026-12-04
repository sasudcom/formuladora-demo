**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# PLC / CODESYS Integration Guide (IEC 61131-3) — `FB_FM_HeatExchangerDeadtime.st`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `heat_exchanger_deadtime` — Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)
- **Function Block:** `FB_FM_HeatExchangerDeadtime` (`FB_FM_HeatExchangerDeadtime.st`)
- **Dossier SHA-256 Fingerprint:** `26ce1db97af5c203168eb59dcd48a2acad762a289ee9751c2d3c39075716f1f2`

---

## 1. Execution Profile & Requirements
- **Stateful Dynamic Model (`rDtScan_s = 10 s`):** uses causal internal memory (`O(1)` modulo ring-buffer `FIFO` and/or `ZOH` filter). Call inside a deterministic cyclic task at `rDtScan_s = 10 s` (`±5%` tolerance on dead-time channels; larger deviations raise `iQualityCode = 4`).
- **Floating-Point Precision:** Verified safe in 32-bit `REAL` arithmetic (`< 0.1%` max relative deviation vs. 64-bit `LREAL`).

## 2. Input/Output Ports & Validated Envelope
| ST Port | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_cold_in` | `T_cold_in` | `degC` | `[20.1187, 27.9085]` | Cold utility inlet temperature |
| `in_T_hot_in` | `T_hot_in` | `degC` | `[116.846, 158.879]` | Upstream hot process fluid temperature |
| `in_m_dot_cold` | `m_dot_cold` | `kg/s` | `[5.17085, 8.43991]` | Cold utility mass flow |
| `in_m_dot_hot` | `m_dot_hot` | `kg/s` | `[1.87058, 6.62816]` | Upstream hot process fluid mass flow |
| **`out_Q_duty`** | `Q_duty` | `kW` | *(output)* | Net exchanged thermal power duty |

## 3. Importing into CODESYS 3.5 / TwinCAT 3
1. Import `FB_FM_HeatExchangerDeadtime.st` into your PLC project as a Structured Text (`ST`) `FUNCTION_BLOCK`.
2. Instantiate `fbModel : FB_FM_HeatExchangerDeadtime;` inside a deterministic cyclic task and wire engineering-scaled inputs matching the declared units.
3. Pass the cyclic task scan interval in seconds to `rDtScan_s` (`10`). Pulse `xReset := TRUE` for one scan to re-initialize internal states.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_HeatExchangerDeadtime;
END_VAR

fbModel(
    in_T_cold_in := 24.6577, in_T_hot_in := 138.883, in_m_dot_cold := 6.74053, in_m_dot_hot := 4.06099,
    rDtScan_s := 10,
    xReset := FALSE
);
(* Output: fbModel.out_Q_duty | Valid: fbModel.xValid | Quality: fbModel.iQualityCode *)
```

## 4. Quality & Diagnostic Codes (`iQualityCode`)
| Code | Status | Fallback Behavior |
| :---: | :--- | :--- |
| `0` | `OK` | Nominal evaluation (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Non-finite input (`NaN`/`Inf`) or `rDtScan_s <= 0`; holds last valid output. |
| `2` | `OUT_OF_RANGE_HOLD` | Input outside validated envelope; holds last valid output. |
| `3` | `DOMAIN_GUARD_HOLD` | Internal FPU domain guard triggered or output outside sanity envelope (`[0, 12120.2] kW`); holds last valid output. |
| `4` | `DT_MISMATCH_HOLD` | `rDtScan_s` differs by more than `5%` from nominal `10 s` on a `FIFO` channel. |

## 5. Deterministic Verification Vectors (Commissioning)
| Quantile | Engineering Inputs (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | 64-bit `LREAL` Output (`kW`) | 32-bit `REAL` Output (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1032.24784` | `1032.247` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1597.56572` | `1597.566` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2132.95845` | `2132.958` |

### Multi-Step Dynamic Commissioning Sequence (`P10 -> P90` Step, `dt = 10 s`)
| Step `k` | `reset` | Input Profile | Expected 64-bit Output (`kW`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `1032.24784` |
| `1` | `FALSE` | `P90` | `995.97226` |
| `2` | `FALSE` | `P90` | `995.97226` |
| `3` | `FALSE` | `P90` | `995.97226` |
| `4` | `FALSE` | `P90` | `995.97226` |
| `5` | `FALSE` | `P90` | `995.97226` |
| `6` | `FALSE` | `P90` | `995.97226` |
| `7` | `FALSE` | `P90` | `2130.20686` |
| `8` | `FALSE` | `P90` | `2132.95845` |
| `9` | `FALSE` | `P90` | `2132.95845` |
