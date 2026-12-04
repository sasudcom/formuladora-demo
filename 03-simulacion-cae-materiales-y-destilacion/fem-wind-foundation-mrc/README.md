# Simulación CAE / Elementos Finitos — Momento Flector Radial en Zapata Eólica Circular

- **Português (Brasil):** *Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular*
- **English:** *CAE / 3D Finite Element Simulation — Circular Wind Foundation Radial Bending Moment*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf`)](./Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf`)](./Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf`)](./Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`f68d84372c394f85ad9a95ff...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `6` | **Variables Gobernantes Activas:** `Dbot, Esoil, H1, N, ecc`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Mr_c [MN*m/m] = 1.34749*(1 + 2.09763/(Dbot*H1))*(2.61889e-7*Dbot**4*(0.05*Dbot + 0.00767031*ecc)**4 + 0.064554*ecc*(-0.00259451*Esoil + 2.09684e-8*N**2 + 0.0005*N))
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (6 parám.)** | **`0.9767`** | **`0.4269`** | **`0.2641`** | `0.07885` |
| Gradient Boosting (`GBM`) | `0.8073` | `1.2286` | `0.9641` | `0.931` |
| Random Forest (`RF`) | `0.7418` | `1.4220` | `1.1293` | `1.1252` |
| Red Neuronal (`MLP`) | `0.9118` | `0.8311` | `0.6249` | `0.3464` |
| Regresión Lineal (`Ridge`) | `0.5828` | `1.8077` | `1.5228` | `0.2394` |

## Módulos Ejecutables y Guías de Integración

- [`formuladora_fem_wind_foundation_mrc.bas`](./formuladora_fem_wind_foundation_mrc.bas)
- [`formuladora_fem_wind_foundation_mrc.fmu`](./formuladora_fem_wind_foundation_mrc.fmu)
- [`formuladora_fem_wind_foundation_mrc.h`](./formuladora_fem_wind_foundation_mrc.h)
- [`formuladora_fem_wind_foundation_mrc.py`](./formuladora_fem_wind_foundation_mrc.py)
- [`formuladora_fem_wind_foundation_mrc_ctypes.c`](./formuladora_fem_wind_foundation_mrc_ctypes.c)
- [`formuladora_fem_wind_foundation_mrc_ctypes.dll`](./formuladora_fem_wind_foundation_mrc_ctypes.dll)
- [`formuladora_fem_wind_foundation_mrc_ctypes.py`](./formuladora_fem_wind_foundation_mrc_ctypes.py)
- [`formuladora_fem_wind_foundation_mrc_excel.txt`](./formuladora_fem_wind_foundation_mrc_excel.txt)
- [`formuladora_fem_wind_foundation_mrc_lean.h`](./formuladora_fem_wind_foundation_mrc_lean.h)
- [`formuladora_fem_wind_foundation_mrc_matlab.m`](./formuladora_fem_wind_foundation_mrc_matlab.m)
- [`mex_formuladora_fem_wind_foundation_mrc.c`](./mex_formuladora_fem_wind_foundation_mrc.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
