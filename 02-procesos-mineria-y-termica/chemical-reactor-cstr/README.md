# Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR

- **Português (Brasil):** *Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR*
- **English:** *Chemical Processing — Continuous CSTR Molar Production Rate*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_chemical_reactor_cstr_es.pdf`)](./Formuladora_Monografia_chemical_reactor_cstr_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_chemical_reactor_cstr_pt_BR.pdf`)](./Formuladora_Monografia_chemical_reactor_cstr_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_chemical_reactor_cstr_en.pdf`)](./Formuladora_Monografia_chemical_reactor_cstr_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`b6e81126df6940b190313060...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `3` | **Variables Gobernantes Activas:** `C_A0, F_feed, T_react, V_liq`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  r_prod [mol/s] = 1.66667e-5*C_A0*F_feed*(0.00281754*T_react + (0.34501 - 0.00281754*T_react)*(0.00281754*T_react - 0.117434*sqrt(F_feed/V_liq)/(0.00281754*T_react + 0.522343) + 7.93851e-6*(T_react + 273.15)**2 + 0.76961) + 0.560851)
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (3 parám.)** | **`0.9997`** | **`0.002929`** | **`0.002199`** | `-0.000233` |
| Gradient Boosting (`GBM`) | `0.9957` | `0.01188` | `0.008175` | `0.000821` |
| Random Forest (`RF`) | `0.9886` | `0.01929` | `0.0129` | `0.002894` |
| Red Neuronal (`MLP`) | `0.9968` | `0.01029` | `0.008104` | `-0.001744` |
| Regresión Lineal (`Ridge`) | `0.9217` | `0.05045` | `0.03921` | `0.006654` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_ChemicalReactorCstr.st`](./FB_FM_ChemicalReactorCstr.st)
- [`formuladora_chemical_reactor_cstr.bas`](./formuladora_chemical_reactor_cstr.bas)
- [`formuladora_chemical_reactor_cstr.fmu`](./formuladora_chemical_reactor_cstr.fmu)
- [`formuladora_chemical_reactor_cstr.h`](./formuladora_chemical_reactor_cstr.h)
- [`formuladora_chemical_reactor_cstr.py`](./formuladora_chemical_reactor_cstr.py)
- [`formuladora_chemical_reactor_cstr_ctypes.c`](./formuladora_chemical_reactor_cstr_ctypes.c)
- [`formuladora_chemical_reactor_cstr_ctypes.dll`](./formuladora_chemical_reactor_cstr_ctypes.dll)
- [`formuladora_chemical_reactor_cstr_ctypes.py`](./formuladora_chemical_reactor_cstr_ctypes.py)
- [`formuladora_chemical_reactor_cstr_excel.txt`](./formuladora_chemical_reactor_cstr_excel.txt)
- [`formuladora_chemical_reactor_cstr_lean.h`](./formuladora_chemical_reactor_cstr_lean.h)
- [`formuladora_chemical_reactor_cstr_matlab.m`](./formuladora_chemical_reactor_cstr_matlab.m)
- [`mex_formuladora_chemical_reactor_cstr.c`](./mex_formuladora_chemical_reactor_cstr.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
