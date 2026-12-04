**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_fem_wind_foundation_mr_t.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_t` — Simulación CAE / Elementos Finitos — Momentos Flectores Acoplados en Zapata Eólica Circular — Mr_t
- **Módulo:** `formuladora_fem_wind_foundation_mr_t.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `b48e625b10a9ef2895f2017cdd2a85dbe29ebb4954c090a43034a7c4ae96eda3`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diámetro inferior de la zapata circular |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Módulo elástico del suelo de cimentación |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espesor de borde perimetral de zapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura de la zona troncocónica de zapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical de torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidad de carga de vuelco (M/N) |
| `in_gammaG` | `gammaG` | `1` | `[0.898, 1.102]` | Factor parcial de peso propio permanente |
| **`out_Mr_t`** | `Mr_t` | `MN*m/m` | *(salida)* | Momento flector radial máximo por unidad de ancho (cara traccionada) |

## 3. Ejemplo Rápido
```python
from formuladora_fem_wind_foundation_mr_t import evaluate, init_state, step

y_val, q_code = evaluate(in_Dbot=23, in_Esoil=25, in_H1=0.8, in_H2=1.5, in_N=2000, in_ecc=18, in_gammaG=0.9)
print(f"Salida = {y_val:.9g} [MN*m/m] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Salida `float` 64-bit (`MN*m/m`) | Referencia 32-bit (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.48845362` | `-2.488454` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.56568808` | `-1.565688` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.185310327` | `0.1853103` |
