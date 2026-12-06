**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Uso del Módulo Python — `formuladora_chemical_reactor_cstr.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR
- **Módulo:** `formuladora_chemical_reactor_cstr.py` (Python 3.10+ estándar puro, cero dependencias externas)
- **Huella SHA-256 del Expediente:** `fafe58e942466f9bc950326d38c62409237d1119ed9ce3f31b6ae8623181336e`

---

## 1. Uso en Caracterización, Laboratorio y Servicios
Diseñado tanto para estudios de caracterización experimental y evaluación de tablas por lotes como para integración directa en cuadernos de ingeniería o microservicios (Google Cloud Run / FastAPI).

## 2. Argumentos y Unidades
| Argumento Python | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Concentración molar de reactivo a la entrada |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Caudal volumétrico de alimentación líquida |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Temperatura interna del líquido en reactor |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Volumen activo de retención líquida en el reactor |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(salida)* | Tasa molar neta de generación de producto |

## 3. Ejemplo Rápido
```python
from formuladora_chemical_reactor_cstr import evaluate, init_state, step

y_val, q_code = evaluate(in_C_A0=249.312, in_F_feed=64.1818, in_T_react=109.429, in_V_liq=1.0688)
print(f"Salida = {y_val:.9g} [mol/s] | quality_code = {q_code}")
```

## 4. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Salida `float` 64-bit (`mol/s`) | Referencia 32-bit (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.106671059` | `0.1066711` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.242995019` | `0.242995` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512534837` | `0.5125348` |
