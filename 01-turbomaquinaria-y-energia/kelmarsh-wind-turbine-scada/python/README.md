**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_kelmarsh_wind_scada.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Módulo:** `formuladora_kelmarsh_wind_scada.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `68e7b435dfe88bb8773f58e108051afebf42c41c7b019a5050acf172e6bfe5bb`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | Temperatura del aire ambiente exterior en góndola |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Velocidad horizontal de viento en anemómetro de góndola |
| **`out_P_act`** | `P_act` | `kW` | *(salida)* | Potencia eléctrica activa en bornes del aerogenerador |

## 3. Ejemplo Rápido
```python
from formuladora_kelmarsh_wind_scada import evaluate, init_state, step

y_val, q_code = evaluate(in_T_amb=15.04, in_v_wind=6.06016)
print(f"Salida = {y_val:.9g} [kW] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Salida `float` 64-bit (`kW`) | Referencia 32-bit (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `113.097161` | `113.0972` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `453.350393` | `453.3504` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1303.10696` | `1303.107` |
