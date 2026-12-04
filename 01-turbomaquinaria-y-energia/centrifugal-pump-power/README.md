# Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento

- **Português (Brasil):** *Bombas Centrífugas Industriais — Potência Elétrica de Acionamento*
- **English:** *Industrial Centrifugal Pumps — Drive Electrical Power*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_centrifugal_pump_power_es.pdf`)](./Formuladora_Monografia_centrifugal_pump_power_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_centrifugal_pump_power_pt_BR.pdf`)](./Formuladora_Monografia_centrifugal_pump_power_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_centrifugal_pump_power_en.pdf`)](./Formuladora_Monografia_centrifugal_pump_power_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`f6c482abb0133ab7a3bfaaea...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `3` | **Variables Gobernantes Activas:** `D, Q, delta_p, n`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  P_el [W] = Q*delta_p*(1.53107 + Q**3*(-17.7454 + 118.333*Q/(D**3*n))**3/(D**9*n**3))
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (3 parám.)** | **`0.9968`** | **`11950.40`** | **`3285.24`** | `2795.29` |
| Gradient Boosting (`GBM`) | `0.6663` | `121350.99` | `30542.11` | `29184.75` |
| Random Forest (`RF`) | `0.6577` | `122907.91` | `32360.39` | `31133.88` |
| Red Neuronal (`MLP`) | `0.9739` | `33933.76` | `11008.38` | `9314.89` |
| Regresión Lineal (`Ridge`) | `0.9980` | `9381.03` | `2787.64` | `2616.14` |

## Módulos Ejecutables y Guías de Integración

- [`formuladora_centrifugal_pump_power.bas`](./formuladora_centrifugal_pump_power.bas)
- [`formuladora_centrifugal_pump_power.fmu`](./formuladora_centrifugal_pump_power.fmu)
- [`formuladora_centrifugal_pump_power.h`](./formuladora_centrifugal_pump_power.h)
- [`formuladora_centrifugal_pump_power.py`](./formuladora_centrifugal_pump_power.py)
- [`formuladora_centrifugal_pump_power_ctypes.c`](./formuladora_centrifugal_pump_power_ctypes.c)
- [`formuladora_centrifugal_pump_power_ctypes.dll`](./formuladora_centrifugal_pump_power_ctypes.dll)
- [`formuladora_centrifugal_pump_power_ctypes.py`](./formuladora_centrifugal_pump_power_ctypes.py)
- [`formuladora_centrifugal_pump_power_excel.txt`](./formuladora_centrifugal_pump_power_excel.txt)
- [`formuladora_centrifugal_pump_power_lean.h`](./formuladora_centrifugal_pump_power_lean.h)
- [`formuladora_centrifugal_pump_power_matlab.m`](./formuladora_centrifugal_pump_power_matlab.m)
- [`mex_formuladora_centrifugal_pump_power.c`](./mex_formuladora_centrifugal_pump_power.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
