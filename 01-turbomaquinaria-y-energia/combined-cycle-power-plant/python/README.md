**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_combined_cycle_plant.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `combined_cycle_plant` — Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)
- **Módulo:** `formuladora_combined_cycle_plant.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `7d2731df812c3ed252751db22bd9cb598d67f3658c7be8ba856501d888efa51f`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Presión atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura del aire ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Humedad relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Steam turbine exhaust vacuum pressure |
| **`out_PE`** | `PE` | `MW` | *(salida)* | Net hourly electrical power output |

## 3. Ejemplo Rápido
```python
from formuladora_combined_cycle_plant import evaluate, init_state, step

y_val, q_code = evaluate(in_AP=1012.89, in_AT=19.4, in_RH=75.53, in_V=49.69)
print(f"Salida = {y_val:.9g} [MW] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Salida `float` 64-bit (`MW`) | Referencia 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.425669` | `441.4257` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.271482` | `454.2715` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.288007` | `473.2881` |
