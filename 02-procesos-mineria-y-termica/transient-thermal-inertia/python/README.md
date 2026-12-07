**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_transient_thermal_inertia.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `transient_thermal_inertia` — Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica
- **Módulo:** `formuladora_transient_thermal_inertia.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `0867f18cabab5f20a4140721498aaca5d5a9bcc957272774ba8bc2cd2e642ca2`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(salida)* | Objetivo anónimo y |

## 3. Ejemplo Rápido
```python
from formuladora_transient_thermal_inertia import init_state, step

st = init_state()
y_val, q_code = step(st, in_x1=294.31427, in_x2=14694.587, in_x3=200.5837, dt_scan_s=5)
print(f"Salida = {y_val:.9g} [K] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | Salida `float` 64-bit (`K`) | Referencia 32-bit (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.509171` | `302.5092` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.476557` | `367.4766` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.152912` | `355.1529` |

### Secuencia Dinámica de Comisionamiento (Escalón `P10 -> P90`, `dt = 5 s`)
| Ciclo `k` | `reset` | Perfil de Entrada | Salida Esperada 64-bit (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.509171` |
| `1` | `FALSE` | `P90` | `304.558115` |
| `2` | `FALSE` | `P90` | `307.481831` |
| `3` | `FALSE` | `P90` | `310.236595` |
| `4` | `FALSE` | `P90` | `312.83217` |
