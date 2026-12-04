# Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape

- **Português (Brasil):** *Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão*
- **English:** *Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_gas_turbine_co_kinetics_es.pdf`)](./Formuladora_Monografia_gas_turbine_co_kinetics_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_gas_turbine_co_kinetics_pt_BR.pdf`)](./Formuladora_Monografia_gas_turbine_co_kinetics_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_gas_turbine_co_kinetics_en.pdf`)](./Formuladora_Monografia_gas_turbine_co_kinetics_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`e3bba800bc417b3a8f48bcbb...`)

## Síntesis Física y Contraste Fuera de Muestra (`test_future`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL ACOTADA`
- **Parámetros Calibrados:** `4` | **Variables Gobernantes Activas:** `AP, AT, TAT, TEY, TIT`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  CO [mg/m3] = 4.79091e+25*AP**4*(0.00747496*TEY - 6.67409)/(TEY**4*(AT + 273.15)**4*(TAT + 273.15)**3*(TIT + 273.15)**3) - 3.94311e+28*AP**4*(1.88499e-7*TEY**3 - 6.22329)/(TEY**4*(AT + 273.15)**4*(TAT + 273.15)**4*(TIT + 273.15)**3)
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (4 parám.)** | **`0.6154`** | **`1.3578`** | **`0.818`** | `0.4588` |
| Gradient Boosting (`GBM`) | `0.4275` | `1.6565` | `0.923` | `0.2894` |
| Random Forest (`RF`) | `0.5704` | `1.4350` | `0.8516` | `0.1156` |
| Red Neuronal (`MLP`) | `0.5533` | `1.4633` | `0.9589` | `-0.09892` |
| Regresión Lineal (`Ridge`) | `0.2345` | `1.9155` | `1.3163` | `1.0720` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_GasTurbineCoKinetics.st`](./FB_FM_GasTurbineCoKinetics.st)
- [`formuladora_gas_turbine_co_kinetics.bas`](./formuladora_gas_turbine_co_kinetics.bas)
- [`formuladora_gas_turbine_co_kinetics.fmu`](./formuladora_gas_turbine_co_kinetics.fmu)
- [`formuladora_gas_turbine_co_kinetics.h`](./formuladora_gas_turbine_co_kinetics.h)
- [`formuladora_gas_turbine_co_kinetics.py`](./formuladora_gas_turbine_co_kinetics.py)
- [`formuladora_gas_turbine_co_kinetics_ctypes.c`](./formuladora_gas_turbine_co_kinetics_ctypes.c)
- [`formuladora_gas_turbine_co_kinetics_ctypes.dll`](./formuladora_gas_turbine_co_kinetics_ctypes.dll)
- [`formuladora_gas_turbine_co_kinetics_ctypes.py`](./formuladora_gas_turbine_co_kinetics_ctypes.py)
- [`formuladora_gas_turbine_co_kinetics_excel.txt`](./formuladora_gas_turbine_co_kinetics_excel.txt)
- [`formuladora_gas_turbine_co_kinetics_lean.h`](./formuladora_gas_turbine_co_kinetics_lean.h)
- [`formuladora_gas_turbine_co_kinetics_matlab.m`](./formuladora_gas_turbine_co_kinetics_matlab.m)
- [`mex_formuladora_gas_turbine_co_kinetics.c`](./mex_formuladora_gas_turbine_co_kinetics.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
