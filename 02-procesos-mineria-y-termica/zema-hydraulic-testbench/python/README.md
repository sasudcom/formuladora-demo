**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_zema_hydraulic_testbench.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico
- **Módulo:** `formuladora_zema_hydraulic_testbench.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `980e228c5e5096ece4fbf1a52e450182d5f2b9c6fec7b496a4231c4bf2f01c80`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Presión de descarga de la bomba hidráulica principal |
| `in_Q_work` | `Q_work` | `L/min` | `[0, 8.03066]` | Caudal volumétrico de aceite en línea de trabajo |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Temperatura del estanque de aceite hidráulico |
| **`out_P_elec`** | `P_elec` | `W` | *(salida)* | Potencia eléctrica activa del motor de accionamiento de bomba |

## 3. Ejemplo Rápido
```python
from formuladora_zema_hydraulic_testbench import evaluate, init_state, step

y_val, q_code = evaluate(in_P_pump=156.2591, in_Q_work=7.83765, in_T_oil=36.2562)
print(f"Salida = {y_val:.9g} [W] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_P_pump` [bar], `in_Q_work` [L/min], `in_T_oil` [degC]) | Salida `float` 64-bit (`W`) | Referencia 32-bit (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_work=7.82873`, `in_T_oil=44.5547` | `2337.74524` | `2337.746` |
| **P50** | `in_P_pump=156.2591`, `in_Q_work=7.83765`, `in_T_oil=36.2562` | `2481.01632` | `2481.017` |
| **P90** | `in_P_pump=191.4866`, `in_Q_work=0.0013`, `in_T_oil=35.3358` | `2951.85363` | `2951.854` |
