# Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)

- **Português (Brasil):** *Destilação de ML em Equação Fechada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)*
- **English:** *ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_nasa_airfoil_ml_distilled_es.pdf`)](./Formuladora_Monografia_nasa_airfoil_ml_distilled_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_nasa_airfoil_ml_distilled_pt_BR.pdf`)](./Formuladora_Monografia_nasa_airfoil_ml_distilled_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_nasa_airfoil_ml_distilled_en.pdf`)](./Formuladora_Monografia_nasa_airfoil_ml_distilled_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`14e59c4bb0436b7b4d0c0da0...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL ACOTADA`
- **Parámetros Calibrados:** `4` | **Variables Gobernantes Activas:** `U_inf, alpha, c, delta_star, f`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  SSPL [dB] = -0.121267*alpha*(-0.0372757*alpha - log(c*f/U_inf))**2 - 0.125068*c/delta_star + sqrt(c/delta_star) + (0.0174533*alpha - 11.5144)**2 - log(c*f/U_inf)**2
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (4 parám.)** | **`0.7948`** | **`2.7721`** | **`1.8586`** | `0.08854` |
| Gradient Boosting (`GBM`) | `0.8650` | `2.2487` | `1.7691` | `-1.3338` |
| Random Forest (`RF`) | `0.8322` | `2.5068` | `1.9369` | `-1.5597` |
| Red Neuronal (`MLP`) | `0.5780` | `3.9754` | `3.2832` | `-3.2036` |
| Regresión Lineal (`Ridge`) | `0.7153` | `3.2655` | `2.5612` | `0.635` |

## Módulos Ejecutables y Guías de Integración

- [`formuladora_nasa_airfoil_ml_distilled.bas`](./formuladora_nasa_airfoil_ml_distilled.bas)
- [`formuladora_nasa_airfoil_ml_distilled.fmu`](./formuladora_nasa_airfoil_ml_distilled.fmu)
- [`formuladora_nasa_airfoil_ml_distilled.h`](./formuladora_nasa_airfoil_ml_distilled.h)
- [`formuladora_nasa_airfoil_ml_distilled.py`](./formuladora_nasa_airfoil_ml_distilled.py)
- [`formuladora_nasa_airfoil_ml_distilled_ctypes.c`](./formuladora_nasa_airfoil_ml_distilled_ctypes.c)
- [`formuladora_nasa_airfoil_ml_distilled_ctypes.dll`](./formuladora_nasa_airfoil_ml_distilled_ctypes.dll)
- [`formuladora_nasa_airfoil_ml_distilled_ctypes.py`](./formuladora_nasa_airfoil_ml_distilled_ctypes.py)
- [`formuladora_nasa_airfoil_ml_distilled_excel.txt`](./formuladora_nasa_airfoil_ml_distilled_excel.txt)
- [`formuladora_nasa_airfoil_ml_distilled_lean.h`](./formuladora_nasa_airfoil_ml_distilled_lean.h)
- [`formuladora_nasa_airfoil_ml_distilled_matlab.m`](./formuladora_nasa_airfoil_ml_distilled_matlab.m)
- [`mex_formuladora_nasa_airfoil_ml_distilled.c`](./mex_formuladora_nasa_airfoil_ml_distilled.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
