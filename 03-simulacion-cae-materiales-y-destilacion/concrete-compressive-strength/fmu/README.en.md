**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# FMI 2.0 Co-Simulation Integration Guide — `formuladora_concrete_strength_uci165.fmu`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `concrete_strength_uci165` — Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)
- **Package:** `formuladora_concrete_strength_uci165.fmu` (FMI 2.0 Co-Simulation standard archive with C99 sources + compiled binaries)
- **Dossier SHA-256 Fingerprint:** `fcc860b1bd638c4b32d957db0d05580d706b2a990dee7a9d18a39915d05c816e`

---

## 1. CAE & Co-Simulation Compatibility
- Ready for direct import into **MATLAB/Simulink (FMU Block)**, **ANSYS Twin Builder**, **OpenModelica**, **Dymola**, and **FMPy** (`fmpy.simulate_fmu`).
- Exports all 34 mandatory FMI 2.0 Co-Simulation C ABI symbols, including full state serialization (`fmi2GetFMUstate` / `fmi2SerializeFMUstate`), strict `<InitialUnknowns>` structure, and integer diagnostic `quality_code`.

## 2. FMI Ports (`modelDescription.xml`)
| FMI Variable | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_Age` | `Age` | `d` | `[0.5, 368.64]` | Curing age at compression test |
| `in_Cement` | `Cement` | `kg/m**3` | `[97.74, 532.26]` | Portland cement dosage |
| `in_Fly_Ash` | `Fly Ash` | `kg/m**3` | `[0, 202.101]` | Fly ash dosage |
| `in_Slag` | `Blast Furnace Slag` | `kg/m**3` | `[0, 362.994]` | Blast furnace slag dosage |
| `in_Water` | `Water` | `kg/m**3` | `[120.548, 248.252]` | Mixing water dosage |
| **`out_Strength`** | `Strength` | `MPa` | *(output)* | Uniaxial compressive strength |

## 3. Quick Verification in Python (`FMPy`)
```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_concrete_strength_uci165.fmu", stop_time=5, step_size=1)
print(res[-1])
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | `fmi2Real` Output (64-bit) (`MPa`) | 32-bit Output (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727525` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604846` | `37.36049` |
