**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_pipe_pressure_drop.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `pipe_pressure_drop` — Industrial Piping — Frictional Pressure Drop Across Process Lines
- **Module:** `formuladora_pipe_pressure_drop.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.0820927, 0.199319]` | Pipe internal diameter |
| `in_L` | `L` | `m` | `[59.8831, 236.807]` | Pipe length |
| `in_Q` | `Q` | `m**3/s` | `[0.00236067, 0.124064]` | Volumetric flow rate |
| `in_epsilon` | `epsilon` | `m` | `[4.96346e-06, 0.000401615]` | Pipe wall roughness height |
| `in_mu` | `mu` | `Pa*s` | `[0.000526163, 0.00536211]` | Fluid dynamic viscosity |
| `in_rho` | `rho` | `kg/m**3` | `[876.771, 1065.91]` | Fluid density |
| **`out_delta_p`** | `delta_p` | `Pa` | *(output)* | Pressure drop along pipe |

## 3. Quick Start
```python
from formuladora_pipe_pressure_drop import evaluate, init_state, step

y_val, q_code = evaluate(in_D=0.17214983, in_L=80.546088, in_Q=0.072166053, in_epsilon=1.8515309e-05, in_mu=0.00411156, in_rho=899.96863)
print(f"Output = {y_val:.9g} [Pa] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | 64-bit `float` Output (`Pa`) | 32-bit Reference (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |
