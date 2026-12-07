**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_combined_cycle_plant.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `combined_cycle_plant` — Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)
- **Módulo:** `formuladora_combined_cycle_plant.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Presión atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura del aire ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Humedad relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Presión de vacío de escape de la turbina de vapor |
| **`out_PE`** | `PE` | `MW` | *(salida)* | Potencia eléctrica neta horaria generada |

## 3. Ejemplo Rápido
```python
from formuladora_combined_cycle_plant import evaluate, init_state, step

y_val, q_code = evaluate(in_AP=1012.89, in_AT=19.4, in_RH=75.53, in_V=49.69)
print(f"Salida = {y_val:.9g} [MW] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Salida `float` 64-bit (`MW`) | Referencia 32-bit (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |
