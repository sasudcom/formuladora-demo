**Idioma / Language:** [Español](./README.md) · [Português (Brasil)](./README.pt-BR.md) · **English**

---

# Standalone Python Module Guide — `formuladora_nasa_airfoil_ml_distilled.py`

**SASUD — Sistemas Avanzados de Sudameira | Service: Formuladora**  
- **Case:** `nasa_airfoil_ml_distilled` — ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)
- **Module:** `formuladora_nasa_airfoil_ml_distilled.py` (pure Python 3.10+ standard library, zero third-party dependencies)
- **Dossier SHA-256 Fingerprint:** `5c512f234511052026d628685d703ecd9479834b664d2df956aca5fe3babf976`

---

## 1. Scientific & Engineering Usage
Ready for laboratory characterization studies, batch dataset evaluation, engineering notebooks, or containerized cloud APIs (Google Cloud Run / FastAPI).

## 2. Arguments & Units
| Python Argument | Source Tag | Unit | Validated Range | Description |
| :--- | :--- | :---: | :--- | :--- |
| `in_U_inf` | `U_inf` | `m/s` | `[31.304, 71.696]` | Velocidad de corriente libre de aire |
| `in_alpha` | `alpha` | `deg` | `[-0.222, 22.422]` | Ángulo de ataque del perfil aerodinámico |
| `in_c` | `c` | `m` | `[0.023368, 0.230632]` | Longitud de cuerda del perfil NACA 0012 |
| `in_delta_star` | `delta_star` | `m` | `[0.000200341, 0.0589914]` | Espesor de desplazamiento de capa límite (succión) |
| `in_f` | `f` | `Hz` | `[100, 20198]` | Frecuencia central acústica de tercio de octava |
| **`out_SSPL`** | `SSPL` | `dB` | *(output)* | Nivel escalado de presión sonora (SPL) |

## 3. Quick Start
```python
from formuladora_nasa_airfoil_ml_distilled import evaluate, init_state, step

y_val, q_code = evaluate(in_U_inf=71.3, in_alpha=4, in_c=0.2286, in_delta_star=0.00400603, in_f=500)
print(f"Output = {y_val:.9g} [dB] | quality_code = {q_code}")
```

## 4. Deterministic Verification Vectors
| Quantile | Inputs (`in_U_inf` [m/s], `in_alpha` [deg], `in_c` [m], `in_delta_star` [m], `in_f` [Hz]) | 64-bit `float` Output (`dB`) | 32-bit Reference (`dB`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_U_inf=39.6`, `in_alpha=12.6`, `in_c=0.1524`, `in_delta_star=0.0584113`, `in_f=1000` | `121.614797` | `121.6148` |
| **P50** | `in_U_inf=71.3`, `in_alpha=4`, `in_c=0.2286`, `in_delta_star=0.00400603`, `in_f=500` | `131.024885` | `131.0249` |
| **P90** | `in_U_inf=31.7`, `in_alpha=0`, `in_c=0.0508`, `in_delta_star=0.000812164`, `in_f=5000` | `127.574563` | `127.5746` |
