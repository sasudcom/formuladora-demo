**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía del Puente Nativo Python `ctypes` — `formuladora_pipe_pressure_drop_ctypes.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `pipe_pressure_drop` — Tuberías Industriales — Pérdida de Carga en Líneas de Proceso
- **Archivos:** `formuladora_pipe_pressure_drop_ctypes.py`, `formuladora_pipe_pressure_drop_ctypes.c` + librería compartida precompilada (`.dll` / `.so`)
- **Huella SHA-256 del Expediente:** `e0e076a1b397c950cc660d6b7b4135e547cd24c5599c75910138b8c76ed678b5`

---

## 1. Evaluación Masiva en C99 desde Python
```python
from formuladora_pipe_pressure_drop_ctypes import load_native_lib, eval_batch

lib = load_native_lib()
ys, qs = eval_batch(lib, [0.17214983], [80.546088], [0.072166053], [1.8515309e-05], [0.00411156], [899.96863])
print(ys, qs)
```
Verifica longitudes idénticas en todas las columnas antes de cruzar la frontera binaria C99.

## 2. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | Salida `double` (`Pa`) | Salida 32-bit (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |