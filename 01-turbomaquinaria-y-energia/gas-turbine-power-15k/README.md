# Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)

- **Português (Brasil):** *Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)*
- **English:** *Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_gas_turbine_power_15k_es.pdf`)](./Formuladora_Monografia_gas_turbine_power_15k_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_gas_turbine_power_15k_pt_BR.pdf`)](./Formuladora_Monografia_gas_turbine_power_15k_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_gas_turbine_power_15k_en.pdf`)](./Formuladora_Monografia_gas_turbine_power_15k_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`70d412f0ddbc944d0d1d27a2...`)

## Síntesis Física y Contraste Fuera de Muestra (`test_future`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `2` | **Variables Gobernantes Activas:** `AP, AT, CDP, TIT`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  TEY [MWh] = 1.50871e-6*CDP*sqrt((TIT + 273.15)/(AT + 273.15))*(1 + 708.43/(AT + 273.15))*(TIT + 273.15)**2/sqrt(AP/(AT + 273.15))
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (2 parám.)** | **`0.9892`** | **`1.5526`** | **`1.3179`** | `1.0437` |
| Gradient Boosting (`GBM`) | `0.9832` | `1.9385` | `1.5771` | `1.3656` |
| Random Forest (`RF`) | `0.9821` | `2.0025` | `1.5976` | `1.3725` |
| Red Neuronal (`MLP`) | `0.9341` | `3.8432` | `3.6126` | `3.5749` |
| Regresión Lineal (`Ridge`) | `0.9395` | `3.6831` | `3.5225` | `3.4946` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_GasTurbinePower15k.st`](./FB_FM_GasTurbinePower15k.st)
- [`formuladora_gas_turbine_power_15k.bas`](./formuladora_gas_turbine_power_15k.bas)
- [`formuladora_gas_turbine_power_15k.fmu`](./formuladora_gas_turbine_power_15k.fmu)
- [`formuladora_gas_turbine_power_15k.h`](./formuladora_gas_turbine_power_15k.h)
- [`formuladora_gas_turbine_power_15k.py`](./formuladora_gas_turbine_power_15k.py)
- [`formuladora_gas_turbine_power_15k_ctypes.c`](./formuladora_gas_turbine_power_15k_ctypes.c)
- [`formuladora_gas_turbine_power_15k_ctypes.dll`](./formuladora_gas_turbine_power_15k_ctypes.dll)
- [`formuladora_gas_turbine_power_15k_ctypes.py`](./formuladora_gas_turbine_power_15k_ctypes.py)
- [`formuladora_gas_turbine_power_15k_excel.txt`](./formuladora_gas_turbine_power_15k_excel.txt)
- [`formuladora_gas_turbine_power_15k_lean.h`](./formuladora_gas_turbine_power_15k_lean.h)
- [`formuladora_gas_turbine_power_15k_matlab.m`](./formuladora_gas_turbine_power_15k_matlab.m)
- [`mex_formuladora_gas_turbine_power_15k.c`](./mex_formuladora_gas_turbine_power_15k.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
