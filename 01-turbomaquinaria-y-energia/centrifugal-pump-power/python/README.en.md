**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_centrifugal_pump_power.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `centrifugal_pump_power` — Industrial Centrifugal Pumps — Drive Electrical Power
- **Module:** `formuladora_centrifugal_pump_power.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.227449, 0.480383]` | Impeller diameter |
| `in_Q` | `Q` | `m**3/s` | `[0.00429272, 0.709234]` | Volumetric flow through pump |
| `in_delta_p` | `delta_p` | `Pa` | `[8062.97, 583181]` | Pressure increase across pump |
| `in_mu` | `mu` | `Pa*s` | `[0.000486265, 0.00775513]` | Fluid dynamic viscosity |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Shaft rotation frequency |
| `in_rho` | `rho` | `kg/m**3` | `[846.54, 1083.83]` | Fluid density |
| **`out_P_el`** | `P_el` | `W` | *(output)* | Electrical input power |

## 3. Quick Start
```python
from formuladora_centrifugal_pump_power import evaluate, init_state, step

y_val, q_code = evaluate(in_D=0.27515807, in_Q=0.094909044, in_delta_p=142982.18, in_mu=0.0038454819, in_n=53.736723, in_rho=945.28459)
print(f"Output = {y_val:.9g} [W] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | 64-bit `float` Output (`W`) | 32-bit Reference (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2251.98447` | `2251.984` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17270.7409` | `17270.74` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `115253.225` | `115253.2` |
