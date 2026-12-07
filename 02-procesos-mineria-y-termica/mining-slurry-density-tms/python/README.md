**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_mining_slurry_tms.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `mining_slurry_tms` — Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)
- **Módulo:** `formuladora_mining_slurry_tms.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `d2a2ac134fb80d413904bfc4f007b602a0200179072b071330717859f70f4b52`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Caudal volumétrico de pulpa |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Presión diferencial en lazo vertical compensada por agua |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Pérdida de carga friccional en tramo horizontal |
| **`out_TMS`** | `TMS` | `t/h` | *(salida)* | Tonelaje másico horario de sólidos secos |

## 3. Ejemplo Rápido
```python
from formuladora_mining_slurry_tms import evaluate, init_state, step

y_val, q_code = evaluate(in_Q_pulp=1077.472, in_dP_exc=7.41057, in_dP_fric=5.19248)
print(f"Salida = {y_val:.9g} [t/h] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Salida `float` 64-bit (`t/h`) | Referencia 32-bit (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1658` |
