**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_gas_turbine_co_kinetics.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape
- **Módulo:** `formuladora_gas_turbine_co_kinetics.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `7ddfbb2fc5925baae3ab92bfe783f1847c3376b894e8bf873b4c871f1c24ac49`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustión a la entrada de turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(salida)* | Concentración másica de monóxido de carbono (CO) en escape |

## 3. Ejemplo Rápido
```python
from formuladora_gas_turbine_co_kinetics import evaluate, init_state, step

y_val, q_code = evaluate(in_TIT=1084.7)
print(f"Salida = {y_val:.9g} [mg/m3] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_TIT` [degC]) | Salida `float` 64-bit (`mg/m3`) | Referencia 32-bit (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_TIT=1099.9` | `1.06544425` | `1.06544` |
| **P50** | `in_TIT=1084.7` | `1.75163797` | `1.751636` |
| **P90** | `in_TIT=1047.3` | `6.24983041` | `6.249823` |
