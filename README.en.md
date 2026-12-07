**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Formuladora SASUD

Technology in development that turns experimental tables, plant historian records (SCADA), or numerical simulation campaigns (3D FEM/CFD) into **explicit, dimensionally consistent closed-form equations accompanied by formal engineering monographs and deterministic production code**.

Given a tabular dataset and the physical units of each column, the system:
1. **Searches for compact closed-form analytical equations** enforcing exact International System ($\mathbb{Q}^7$) dimensional closure, pruning non-governing inputs, and estimating 95% confidence intervals on every fitted parameter.
2. **Evaluates every candidate strictly out of sample** (held-out interpolation and out-of-distribution extrapolation) under exact training-row symmetry against classical Machine Learning baselines (`Gradient Boosting`, `Random Forest`, `MLP` neural networks, and `Ridge` regression), while auditing symbolic partial derivatives, collinearity (`VIF`), and mathematical continuity across the operating envelope.
3. **Emits an audit-ready PDF monograph and zero-dependency source modules** — or **preventively blocks code emission** whenever available measurements cannot sustain a physically valid equation.

> **Scope of this repository:** public showcase of the raw deliverables automatically generated across **19 open benchmark cases**, explicitly labeling in every row **9 real-world measurement datasets** (industrial SCADA and laboratory trials: UCI, Kelmarsh wind farm, ZeMA hydraulic rig, NASA RP-1218 wind tunnel), **2 3D finite-element simulation studies** (`5` coupled formulations), and **8 synthetic physical/dynamic control benchmarks**. The discovery engine itself is not hosted here; this repository contains the exact output bundles produced on each run.

![Sample generated engineering monograph (pages 1 and 2 — 3D FEM surrogate)](./assets/preview_monografia_en.png)
*Actual pages 1 and 2 from the generated [3D FEM wind-foundation surrogate monograph](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf).*

---

## Why Seek an Explicit Symbolic Formula When Machine Learning Already Exists?

Black-box estimators such as `XGBoost` / `Gradient Boosting` and neural networks interpolate well inside historical bounds, yet leave four practical bottlenecks in process engineering, embedded control, and CAE simulation:

1. **Out-of-distribution extrapolation beyond historical min/max:** Tree ensembles are piecewise-constant step functions that flatten outside the training hull, while MLPs frequently diverge. When a compact algebraic law captures the governing coupling with closed units, it preserves physical scaling into unseen regimes:
   - **3D FEM simulation** — [*Circular wind-turbine foundation (`Mr_c`)*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **`6` parameters** achieve **$R^2 = 0.9874$** extrapolating to higher axial loads ($N \ge 4400\text{ kN}$) vs **`0.8073`** for `Gradient Boosting`.
   - **Real plant SCADA (15,039 h)** — [*Industrial gas turbine*](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/): **`3` parameters** achieve **$R^2 = 0.9906$** on the future horizon vs **`0.9832`** for `Gradient Boosting`.
   - **Physical & dynamic benchmarks** — [*Centrifugal pumps*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) (**`5` params**, **$R^2 = 0.9959$** vs `0.6663`), [*heat exchanger with $\tau_d = 60\text{ s}$ dead-time*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) (**`4` params**, **$R^2 = 0.9920$** vs `0.4390`), and [*transient thermal inertia*](./02-procesos-mineria-y-termica/transient-thermal-inertia/) (**`1` params**, **$R^2 = 1.0000$** vs `0.2261`).
2. **Single-line mathematical inspectability:** An engineer can read the entire equation on one line, verify the sign of every partial derivative $\partial y / \partial x_i$, inspect parameter confidence intervals, and archive a self-contained PDF calculation dossier before commissioning.
3. **Zero-dependency execution from PLCs to inner FEM loops:** Running a Python/ONNX runtime inside a `10 ms` industrial PLC scan cycle or an inner finite-element loop is impractical. Each validated equation compiles directly into a **`< 2 KB` ISO C99 header** (`0` heap allocations, ~`25 ns` per call), an **IEC 61131-3 (`.st`)** function block, a compiled **`FMI 2.0` (`.fmu`)** unit, a **`MATLAB MEX`** gateway, standalone **`Python`**, and **`Excel LAMBDA` / `VBA`**.
4. **Transparent trade-offs and preventive abstention:** Closed-form equations do not win every dataset, and every report states its limits plainly:
   - Where a parsimonious equation trades a small accuracy margin for analytical simplicity — such as the [*physical ZeMA hydraulic rig*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) (`3` params, $R^2 = 0.9785$ vs `0.9972` for `GBM`) or [*NASA airfoil ML distillation*](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) ($R^2 = 0.7188$ vs `0.8650`) — both metrics are shown side by side.
   - Where a formula holds inside the measured envelope but degrades under extrapolation ([*Kelmarsh wind SCADA*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) and [*UCI 294 combined-cycle plant*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/)), it is stamped `INTERPOLATION ONLY` and emitted code enforces out-of-range holding guards.
   - Where measured columns omit governing physical variables ([*gas-turbine $\mathrm{NO}_x$*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) without flame-temperature sensors) or fail linear-scale chord extrapolation ([*NASA acoustic pressure in pascals*](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/)), the verdict is `NOT VALIDATED` and **all executable code emission is blocked**.

![Symmetric out-of-sample extrapolation benchmark on 3D FEM foundation](./assets/hero_extrapolacion_en.png)
*Diagnostic panel from the 3D FEM case (`Mr_c`): out-of-sample parity (1a), residuals (1b), symmetric extrapolation RMSE against `GBM`/`RF`/`MLP`/`Ridge` (2a), and univariate sensitivity sweeps (2b).*

---

## Bundle Directory Hierarchy & Binary Transparency (OT / Cybersecurity)

Every validated study keeps only the executive summary, `PDF` monographs, and `JSON` dossier at the top level, isolating each target runtime in its own subdirectory (with `README.md` auto-rendered by GitHub):

```text
<caso>/
├── README.md                                  # Síntesis, contraste vs ML y panel diagnóstico inline
├── Formuladora_Monografia_<caso>_es.pdf       # Primer nivel: solo monografías PDF y expediente JSON
├── Formuladora_Monografia_<caso>_pt_BR.pdf
├── Formuladora_Monografia_<caso>_en.pdf
├── formuladora_dossier.json                   # Manifiesto auditable + vectores IEEE-754 + SHA-256
├── plc-iec61131/                              # Texto Estructurado .st (CODESYS / TwinCAT / Studio 5000)
├── c99/                                       # Cabeceras ISO C99 (*.h y *_lean.h < 2 KB)
├── fmu/                                       # Co-simulación FMI 2.0 (*.fmu con sources/ y win64)
├── matlab-mex/                                # Pasarela vectorial C-MEX (mex_*.c) y script *.m
├── python/                                    # Módulo autónomo *.py + subcarpeta nativa ctypes/
└── excel-vba/                                 # Fórmulas Excel 365 LAMBDA (; y ,) + módulo *.bas
```

> **Note for OT & Cybersecurity Reviewers:** every precompiled Windows binary (`python/ctypes/*_ctypes.dll` and `binaries/win64/*.dll` inside `fmu/*.fmu` archives) sits alongside its complete, dependency-free ISO C99 source (`*_ctypes.c`, `c99/*.h`, and `sources/fmu_model.c` inside `.fmu`), bound to the canonical `SHA-256` digest in `formuladora_dossier.json`. On Linux (`x86_64`/`ARM64`) or restricted environments, binaries can be deleted and recompiled from source in one step via `gcc -std=c99 -O2 -shared -fPIC`.

---

## Public Showcase Catalog

### 1. Turbomachinery & Power Generation

Industrial gas turbines, combined-cycle power plants (UCI 294), open SCADA telemetry from the Kelmarsh wind farm, centrifugal pumps, and compressible steam-turbine flow.

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)** | `Real SCADA (UCI, 15k h)` | VALIDATED | `3` | **`0.9906`** | `0.9832` | [PDF](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)** | `Real plant (UCI 294)` | INTERPOLATION ONLY (Hold Guard) | `6` | **`0.9270`** *(interp.)* | `0.9567` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve** | `Open SCADA (Kelmarsh)` | INTERPOLATION ONLY (Hold Guard) | `4` | **`0.9731`** *(interp.)* | `0.9754` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |
| **Industrial Centrifugal Pumps — Drive Electrical Power** | `Synthetic physics benchmark` | VALIDATED | `5` | **`0.9959`** | `0.6663` | [PDF](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)** | `Synthetic physics benchmark` | BOUNDED TREND CORRELATION | `5` | **`0.9999`** | `0.6976` | [PDF](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_en.pdf) · [Folder](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |

---

### 2. Industrial Processes, Mineral Processing & Thermal Systems

Physical ZeMA hydraulic testbench, gas-turbine CO emissions, mineral concentrators, heat exchangers with transport dead-time, CSTR reactors, electric motors, and transient thermal inertia.

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation** | `Physical test rig (ZeMA)` | VALIDATED | `3` | **`0.9785`** | `0.9972` | [PDF](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_en.pdf) · [Folder](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring** | `Real SCADA (UCI, 15k h)` | BOUNDED TREND CORRELATION | `2` | **`0.5888`** | `0.4275` | [PDF](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_en.pdf) · [Folder](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |
| **Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)** | `Synthetic physics benchmark` | VALIDATED | `2` | **`0.9996`** | `0.9983` | [PDF](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_en.pdf) · [Folder](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)** | `Synthetic dynamic benchmark` | VALIDATED | `4` | **`0.9920`** | `0.4390` | [PDF](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_en.pdf) · [Folder](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Chemical Processing — Continuous CSTR Molar Production Rate** | `Synthetic physics benchmark` | VALIDATED | `3` | **`0.9999`** | `0.9957` | [PDF](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_en.pdf) · [Folder](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Electrical Machines — Steady-State Winding Temperature Under Forced Convection** | `Synthetic physics benchmark` | VALIDATED | `3` | **`0.9998`** | `0.8980` | [PDF](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_en.pdf) · [Folder](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia** | `Synthetic dynamic benchmark` | VALIDATED | `1` | **`1.0000`** | `0.2261` | [PDF](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_en.pdf) · [Folder](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |

---

### 3. 3D CAE Simulation, Materials, Process Piping Hydraulics & ML Distillation

Closed-form 3D finite-element surrogates (single-output and coupled 4-output), distillation of a trained GBDT on NASA RP-1218 wind-tunnel data into ISO C99, process piping pressure drop, and experimental concrete mix characterization (UCI 165).

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **CAE / 3D Finite Element Simulation — Circular Wind Foundation Radial Bending Moment** | `3D FEM simulation (6,224 runs)` | VALIDATED | `6` | **`0.9874`** | `0.8073` | [PDF](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **CAE / 3D Finite Element Simulation — Coupled 4-Output Surrogate (Mr_c, Mr_t, Mt_c, Mt_t)** | `3D FEM simulation (6,224 runs)` | VALIDATED | `4 eq.` | **`0.971–0.988`** | `0.807` | [Browse](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |
| **ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | `NASA wind tunnel + GBDT` | BOUNDED TREND CORRELATION | `4` | **`0.7188`** | `0.8650` | [PDF](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Industrial Piping — Frictional Pressure Drop Across Process Lines** | `Synthetic physics benchmark` | VALIDATED | `5` | **`0.9999`** | `0.1639` | [PDF](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)** | `Lab mix trials (UCI 165)` | BOUNDED TREND CORRELATION | `5` | **`0.4975`** | `0.5513` | [PDF](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_en.pdf) · [Folder](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/) |

---

### 4. Engineering Safety Gate & Scientific Integrity (Preventive Abstention)

Real datasets where measured inputs lack governing physical degrees of freedom or fail severe out-of-distribution extrapolation: full diagnostic monographs are emitted while all executable code is preventively blocked.

| Engineering Case | Data Source | Verdict | Params | Equation $R^2$ | GBM $R^2$ | Deliverables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Industrial Gas Turbine — Predictive Exhaust Nitrogen Oxides (NOx) Emissions Monitoring** | `Real SCADA (UCI, 15k h)` | NOT VALIDATED — Code Blocked | `2` | **`-0.3456`** | `-0.2822` | [PDF](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_en.pdf) · [Folder](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **NASA RP-1218 Aeroacoustics — RMS Acoustic Pressure in Pascals (Chord Extrapolation c = 0.3048 m)** | `Wind tunnel (NASA RP-1218)` | NOT VALIDATED — Code Blocked | `6` | **`-0.6525`** | `0.6963` | [PDF](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_en.pdf) · [Folder](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |
