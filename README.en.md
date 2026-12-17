**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Formuladora SASUD

**Formuladora** is a physical-mathematical engineering engine developed by **SASUD (Sistemas Avanzados de Sudameira)** that turns experimental tables, plant historian telemetry (SCADA), or numerical simulation campaigns (3D FEM/CFD) into **explicit, dimensionally consistent closed-form laws accompanied by formal engineering monographs and deterministic production code** — both for **individual assets / 3D CAE surrogates** and for **entire industrial fleets**.

Given tabular measurements and the physical units of each column, Formuladora:
1. **Finds compact closed-form analytical equations** with exact International System ($\mathbb{Q}^7$) dimensional closure, pruning non-governing inputs and quantifying 95% confidence intervals on every physical constant.
2. **Models entire fleets under one canonical physical law:** industrial facilities rarely operate a single isolated machine — they run dozens of compressors, heat pumps, solar plants, or wind turbines from the same family. Instead of fitting separate incompatible formulas per unit, Formuladora separates **universal class constants** (frozen across the entire fleet) from **a minimal set of interpretable, unit-specific physical parameters** (clearance volume, compression work factor, aerodynamic efficiency, or thermal resistance) that calibrate rapidly on new units and keep health comparison across the fleet grounded in physical units.
3. **Evaluates every candidate strictly out of sample** (held-out interpolation, out-of-distribution extrapolation, and unseen units never touched during training) under exact training-row symmetry against classical Machine Learning baselines (`Gradient Boosting`, `Random Forest`, `MLP` neural networks, and `Ridge` regression), while auditing symbolic partial derivatives, collinearity (`VIF`), and mathematical continuity across the operating envelope.
4. **Emits an audit-ready trilingual PDF calculation monograph and zero-dependency source code** — or **preventively blocks all executable code emission** whenever the measured data cannot sustain a physically valid equation.

> **Scope of this repository:** public showcase of the actual deliverables automatically generated across **23 open engineering studies**: **19 individual-asset and coupled 3D FEM cases** + **4 complete real-hardware industrial fleets** (totaling **13 real-world measured datasets**, **2 3D finite-element simulation campaigns** with `5` coupled formulations, and **8 synthetic physical/dynamic control benchmarks**). Only the generated deliverables are hosted here; the internal engine and service integration layer are not part of this repository.

![Sample generated engineering monograph (pages 1 and 2 — 3D FEM surrogate)](./assets/preview_monografia_en.png)
*Actual pages 1 and 2 from the generated [3D FEM wind-foundation surrogate monograph](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf).*

---

## Why Seek an Explicit Physical Formula When Machine Learning Already Exists?

Black-box estimators such as `Gradient Boosting` and neural networks interpolate well inside historical bounds, yet leave four practical bottlenecks in process engineering, embedded control, and CAE simulation:

1. **Out-of-distribution extrapolation beyond historical min/max:** Tree ensembles are piecewise-constant step functions that flatten outside the training hull, while neural networks frequently diverge. When a compact algebraic law captures the governing coupling with closed units, it preserves physical scaling into unseen regimes:
   - **3D FEM simulation** — [*Circular wind-turbine foundation (`Mr_c`)*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **`4` parameters** achieve **$R^2 = 0.9251$** extrapolating to higher axial loads ($N \ge 4400\text{ kN}$) vs **`0.8073`** for `Gradient Boosting`.
   - **Real plant SCADA (15,039 h)** — [*Industrial gas turbine*](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/): **`4` parameters** achieve **$R^2 = 0.9936$** on the future horizon vs **`0.9832`** for `Gradient Boosting`.
   - **Physical & dynamic benchmarks** — [*Centrifugal pumps*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) (**`6` params**, **$R^2 = 0.9988$** vs `0.6663`), [*heat exchanger with $\tau_d = 60\text{ s}$ dead-time*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) (**`2` params**, **$R^2 = 0.9916$** vs `0.4390`), and [*transient thermal inertia*](./02-procesos-mineria-y-termica/transient-thermal-inertia/) (**`2` params**, **$R^2 = 1.0000$** vs `0.2261`).
2. **Single-line mathematical inspectability:** An engineer can read the entire equation on one line, verify the sign of every partial derivative $\partial y / \partial x_i$, inspect parameter confidence intervals, and archive a self-contained PDF calculation dossier before commissioning.
3. **Zero-dependency execution from PLCs to inner FEM loops:** Running a Python/ONNX runtime inside a `10 ms` industrial PLC scan cycle or an inner finite-element loop is impractical. Each validated law compiles directly into an **ISO C99 header (`< 2 KB` in `_lean.h`, zero `malloc`)**, an **IEC 61131-3 (`.st`)** function block, a compiled **`FMI 2.0` (`.fmu`)** unit, a **`MATLAB MEX`** gateway, standalone **`Python`**, and **`Excel LAMBDA` / `VBA`**.
4. **Transparent trade-offs and preventive abstention:** Closed-form equations do not win every dataset, and every report states its limits plainly:
   - Where a parsimonious equation trades a small accuracy margin for analytical transparency — such as the [*physical ZeMA hydraulic rig*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) ($R^2 = 0.9795$ vs `0.9972` for `GBM`) or the [*Penmanshiel wind fleet*](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) ($R^2 = 0.9921$ vs `0.9969`) — both metrics appear side by side.
   - Where a formula holds inside the measured envelope but degrades under extrapolation ([*Kelmarsh single-asset SCADA*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) and [*UCI 294 combined-cycle plant*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/)), it is stamped `INTERPOLATION ONLY` and emitted code enforces out-of-range holding guards.
   - Where measured columns omit governing physical variables ([*gas-turbine $\mathrm{NO}_x$*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/)) or fail linear-scale chord extrapolation ([*NASA acoustic pressure in pascals*](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/)), the verdict is `NOT VALIDATED` and **all executable code emission is blocked**.

![Symmetric out-of-sample extrapolation benchmark on 3D FEM foundation](./assets/hero_extrapolacion_en.png)
*Diagnostic panel from the 3D FEM case (`Mr_c`): out-of-sample parity (1a), residuals (1b), symmetric extrapolation RMSE against `GBM`/`RF`/`MLP`/`Ridge` (2a), and univariate sensitivity sweeps (2b).*

---

## Canonical Fleet Laws: One Shared Physics for an Entire Equipment Family

Real industrial sites rarely operate a single standalone machine; they operate **fleets** of pumps, compressors, heat pumps, solar plants, or wind turbines. Fitting an independent equation to each asset yields incompatible structures that break cross-unit health comparisons, while pooling everything into a single black-box model blurs unit-specific wear.

Formuladora's **Fleet** capability solves this by identifying **one canonical physical law** partitioned into two explicit layers:
- **Universal class constants (frozen):** capture the governing physics shared across the entire equipment family.
- **Unit-specific physical parameters (calibratable):** a minimal set (or zero when the fleet is physically homogeneous) of interpretable coefficients calibrated rapidly for each new asset without retraining the class law — separating parametric drift (wear, fouling, clearance growth) from structural discrepancy (mechanical fault or sensor failure), and enabling chronological health tracking per asset.

Results across **4 complete real-hardware fleets** evaluated blindly on **never-seen-before units**:
- **R290 air-to-water heat pumps (15 real units, UK):** [`arotherm-heatpumps-fleet`](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/) — `3` class constants + `1` unit-specific parameter achieve **$R^2 = 0.9611$ (`RMSE = 71.1 W`)** on 4 unseen heat pumps vs **`0.9145` (`105.4 W`)** for the homogeneous law and **`0.9109` (`107.6 W`)** for `Gradient Boosting` given the exact same commissioning records.
- **Multi-refrigerant reciprocating compressors (18 real units, ETH Zürich):** [`eth-compressors-fleet`](./05-leyes-canonicas-de-flota/eth-compressors-fleet/) — `3` class constants + `1` clearance-volume parameter per compressor achieve **$R^2 = 0.9484$ (`RMSE = 0.0203`)** on unseen units vs **`0.8934`** for the homogeneous law and **`0.8003` (`0.0400`)** for `Gradient Boosting` (half the RMSE).
- **Utility-scale tracking solar PV plants (16 real plants, Brazil):** [`br-pvgen-solar-fleet`](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/) — automatically establishes physical homogeneity (`3` class constants, `0` per-plant parameters) and achieves **$R^2 = 0.9208$** on 4 unseen plants vs **`0.8974`** for commissioning-matched `Gradient Boosting`.
- **Penmanshiel wind farm (14 real 2.05 MW turbines, Scotland):** [`penmanshiel-wind-fleet`](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) — models the full operating envelope (`3.5–22 m/s`, including rated saturation) with **$R^2 = 0.9921$ (`58.7 kW`)** on 4 unseen turbines, including a [12-month real operational health tracking report](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/seguimiento-salud/) for unseen turbine `WT13`.

![Fleet diagnostics on 15 real R290 air-to-water heat pumps](./assets/hero_flota_en.png)
*Actual diagnostic panel from the [15 real R290 heat pump fleet](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/): parity across development and unseen sealed units with per-unit median $R^2$ (1a), unit-specific physical parameter with 95% CI and operating bands (1b), symmetric pooled blind RMSE comparison against homogeneous law and ML baselines (2a), and two-dimensional fleet health map (2b).*

---

## Bundle Directory Hierarchy & Binary Transparency (OT / Cybersecurity)

Every validated study keeps only the executive summary, trilingual `PDF` monographs, and `JSON` audit manifest at the top level, isolating each target runtime in its own subdirectory (with `README.md` auto-rendered by GitHub):

```text
<case>/
├── README.md                                  # Executive summary, ML comparison, and inline diagnostics
├── Formuladora_Monografia_<case>_es.pdf       # Top level: trilingual PDFs (or Formuladora_Flota_*.pdf)
├── Formuladora_Monografia_<case>_pt_BR.pdf
├── Formuladora_Monografia_<case>_en.pdf
├── formuladora_dossier.json                   # Auditable manifest + IEEE-754 vectors + SHA-256 hashes
├── plc-iec61131/                              # Structured Text .st (CODESYS / TwinCAT / Studio 5000)
├── c99/                                       # ISO C99 headers (*.h and *_lean.h)
├── fmu/                                       # FMI 2.0 Co-Simulation (*.fmu with sources/ and win64)
├── matlab-mex/                                # Vectorized C-MEX gateway (mex_*.c) and *.m helper
├── python/                                    # Standalone *.py module + native C99/DLL ctypes/ folder
└── excel-vba/                                 # Excel 365 LAMBDA formulas (; and ,) + *.bas VBA module
```

> **Note for OT & Cybersecurity Reviewers:** every precompiled Windows binary (`python/ctypes/*_ctypes.dll` and `binaries/win64/*.dll` inside `fmu/*.fmu` archives) sits alongside its complete, dependency-free ISO C99 source (`*_ctypes.c`, `c99/*.h`, and `sources/fmu_model.c` inside `.fmu`), bound to the canonical `SHA-256` digest in the JSON manifest. On Linux (`x86_64`/`ARM64`) or restricted environments, binaries can be deleted and recompiled from source in one step via `gcc -std=c99 -O2 -shared -fPIC`.

---

## Public Showcase Catalog

### 1. Turbomachinery & Power Generation

Industrial gas turbines, combined-cycle power plants (UCI 294), open SCADA telemetry from the Kelmarsh wind farm, centrifugal pumps, and compressible steam-turbine flow.

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)** | `Real SCADA (UCI, 15k h)` | VALIDATED | `4` | **`0.9936`** | `0.9832` | [PDF](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)** | `Real plant (UCI 294)` | INTERPOLATION ONLY (Hold Guard) | `4` | **`0.9236`** *(interp.)* | `0.9567` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve** | `Open SCADA (Kelmarsh)` | INTERPOLATION ONLY (Hold Guard) | `3` | **`0.9740`** *(interp.)* | `0.9754` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |
| **Industrial Centrifugal Pumps — Drive Electrical Power** | `Synthetic physics benchmark` | VALIDATED | `6` | **`0.9988`** | `0.6663` | [PDF](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)** | `Synthetic physics benchmark` | BOUNDED TREND CORRELATION | `2` | **`0.9999`** | `0.6976` | [PDF](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |

---

### 2. Industrial Processes, Mineral Processing & Thermal Systems

Physical ZeMA hydraulic testbench, gas-turbine CO emissions, mineral concentrators, heat exchangers with transport dead-time, CSTR reactors, electric motors, and transient thermal inertia.

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation** | `Physical test rig (ZeMA)` | VALIDATED | `4` | **`0.9795`** | `0.9972` | [PDF](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_en.pdf) · [Folder](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring** | `Real SCADA (UCI, 15k h)` | BOUNDED TREND CORRELATION | `2` | **`0.6115`** | `0.4275` | [PDF](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_en.pdf) · [Folder](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |
| **Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)** | `Synthetic physics benchmark` | VALIDATED | `2` | **`0.9996`** | `0.9983` | [PDF](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_en.pdf) · [Folder](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)** | `Synthetic dynamic benchmark` | VALIDATED | `2` | **`0.9916`** | `0.4390` | [PDF](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_en.pdf) · [Folder](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Chemical Processing — Continuous CSTR Molar Production Rate** | `Synthetic physics benchmark` | VALIDATED | `3` | **`0.9999`** | `0.9957` | [PDF](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_en.pdf) · [Folder](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Electrical Machines — Steady-State Winding Temperature Under Forced Convection** | `Synthetic physics benchmark` | VALIDATED | `5` | **`0.9991`** | `0.8980` | [PDF](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_en.pdf) · [Folder](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia** | `Synthetic dynamic benchmark` | VALIDATED | `2` | **`1.0000`** | `0.2261` | [PDF](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_en.pdf) · [Folder](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |

---

### 3. 3D CAE Simulation, Materials, Process Piping Hydraulics & ML Distillation

Closed-form 3D finite-element surrogates (single-output and coupled 4-output), distillation of a trained GBDT on NASA RP-1218 wind-tunnel data into ISO C99, process piping pressure drop, and experimental concrete mix characterization (UCI 165).

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **CAE / 3D Finite Element Simulation — Circular Wind Foundation Radial Bending Moment** | `3D FEM simulation (6,224 runs)` | VALIDATED | `4` | **`0.9251`** | `0.8073` | [PDF](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **CAE / 3D Finite Element Simulation — Coupled 4-Output Surrogate (Mr_c, Mr_t, Mt_c, Mt_t)** | `3D FEM simulation (6,224 runs)` | VALIDATED | `4 eq.` | **`0.927–0.991`** | `0.807` | [Browse](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |
| **ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | `NASA wind tunnel + GBDT` | BOUNDED TREND CORRELATION | `2` | **`0.7154`** | `0.8650` | [PDF](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Industrial Piping — Frictional Pressure Drop Across Process Lines** | `Synthetic physics benchmark` | VALIDATED | `4` | **`0.9997`** | `0.1639` | [PDF](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)** | `Lab mix trials (UCI 165)` | BOUNDED TREND CORRELATION | `5` | **`0.5202`** | `0.5513` | [PDF](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/) |

---

### 4. Engineering Safety Gate & Scientific Integrity (Preventive Abstention)

Real datasets where measured inputs lack governing physical degrees of freedom or fail severe out-of-distribution extrapolation: full diagnostic monographs are emitted while all executable code is preventively blocked.

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Industrial Gas Turbine — Predictive Exhaust Nitrogen Oxides (NOx) Emissions Monitoring** | `Real SCADA (UCI, 15k h)` | NOT VALIDATED — Code Blocked | `5` | **`-0.1139`** | `-0.2822` | [PDF](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_en.pdf) · [Folder](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **NASA RP-1218 Aeroacoustics — RMS Acoustic Pressure in Pascals (Chord Extrapolation c = 0.3048 m)** | `Wind tunnel (NASA RP-1218)` | NOT VALIDATED — Code Blocked | `2` | **`-1.4105`** | `0.6963` | [PDF](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_en.pdf) · [Folder](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |

---

### 5. Canonical Fleet Laws (Real Multi-Unit Hardware)

Four complete fleets of real measured hardware evaluated blindly on **completely unseen units** under symmetric commissioning against the homogeneous physical law and Machine Learning baselines.

| Fleet Engineering Case | Data Source (Real Hardware) | Verdict | Structure (Class + /Unit) | Blind Fleet $R^2$ | Homog. $R^2$ | GBM $R^2$ (+comm.) | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: | :--- |
| **R290 Air-to-Water Heat Pumps (15 units)** | `Real field SCADA (UK)` | VALIDATED | `3 + 1` | **`0.9611`** | `0.9145` | `0.9109` | [PDF](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/Formuladora_Flota_r1_heatpump_arotherm_en.pdf) · [Folder](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/) |
| **Multi-Refrigerant Reciprocating Compressors (18 configurations)** | `Real testbench (ETH Zürich)` | VALIDATED | `3 + 1` | **`0.9484`** | `0.8934` | `0.8003` | [PDF](./05-leyes-canonicas-de-flota/eth-compressors-fleet/Formuladora_Flota_r5_eth_exp_compressors_en.pdf) · [Folder](./05-leyes-canonicas-de-flota/eth-compressors-fleet/) |
| **Utility-Scale Tracking Solar PV Plants in Brazil (16 plants)** | `Real plant telemetry (BR-PVGen)` | VALIDATED | `3 + 0` *(homog.)* | **`0.9208`** | `0.9208` | `0.8974` | [PDF](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/Formuladora_Flota_r2_br_pvgen_solar_en.pdf) · [Folder](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/) |
| **Penmanshiel Wind Farm — 2.05 MW Senvion MM82 (14 turbines, 3.5–22 m/s)** | `Open real SCADA (Scotland)` | VALIDATED | `3 + 1` | **`0.9921`** | `0.9916` | `0.9969` | [PDF](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/Formuladora_Flota_r4_penmanshiel_full_en.pdf) · [WT13 Health Tracking](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/seguimiento-salud/) · [Folder](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) |
