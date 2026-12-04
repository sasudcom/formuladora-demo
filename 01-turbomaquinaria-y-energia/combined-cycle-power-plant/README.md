# Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)

- **Português (Brasil):** *Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)*
- **English:** *Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_combined_cycle_plant_es.pdf`)](./Formuladora_Monografia_combined_cycle_plant_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_combined_cycle_plant_pt_BR.pdf`)](./Formuladora_Monografia_combined_cycle_plant_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_combined_cycle_plant_en.pdf`)](./Formuladora_Monografia_combined_cycle_plant_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`21e2b7f905ee056bbf1b201d...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_id_test (interpolación validada con retención activa fuera de rango)`)

- **Dictamen:** `VALIDADO SOLO EN INTERPOLACIÓN (Guarda Activa)`
- **Parámetros Calibrados:** `4` | **Variables Gobernantes Activas:** `AP, AT, RH, V`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  PE [MW] = -494.332*(9.73653e-7*AP**2 - 1.06817)**2 + 494.332*(1.14224e-11*AP**2*(AT + 273.15)**2 - 1.02708)**2 + 144325.0/(AT + 273.15) - 13507.5*(0.00342513*AT + 0.01*RH + 0.0204415*V + 0.935573)/AP
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (4 parám.)** | **`0.9275`** | **`4.2764`** | **`3.3846`** | `0.1128` |
| Gradient Boosting (`GBM`) | `0.9567` | `3.3037` | `2.4107` | `0.035` |
| Random Forest (`RF`) | `0.9556` | `3.3459` | `2.4213` | `0.003529` |
| Red Neuronal (`MLP`) | `0.9388` | `3.9282` | `2.9928` | `0.09243` |
| Regresión Lineal (`Ridge`) | `0.9227` | `4.4156` | `3.5104` | `0.09079` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_CombinedCyclePlant.st`](./FB_FM_CombinedCyclePlant.st)
- [`formuladora_combined_cycle_plant.bas`](./formuladora_combined_cycle_plant.bas)
- [`formuladora_combined_cycle_plant.fmu`](./formuladora_combined_cycle_plant.fmu)
- [`formuladora_combined_cycle_plant.h`](./formuladora_combined_cycle_plant.h)
- [`formuladora_combined_cycle_plant.py`](./formuladora_combined_cycle_plant.py)
- [`formuladora_combined_cycle_plant_ctypes.c`](./formuladora_combined_cycle_plant_ctypes.c)
- [`formuladora_combined_cycle_plant_ctypes.dll`](./formuladora_combined_cycle_plant_ctypes.dll)
- [`formuladora_combined_cycle_plant_ctypes.py`](./formuladora_combined_cycle_plant_ctypes.py)
- [`formuladora_combined_cycle_plant_excel.txt`](./formuladora_combined_cycle_plant_excel.txt)
- [`formuladora_combined_cycle_plant_lean.h`](./formuladora_combined_cycle_plant_lean.h)
- [`formuladora_combined_cycle_plant_matlab.m`](./formuladora_combined_cycle_plant_matlab.m)
- [`mex_formuladora_combined_cycle_plant.c`](./mex_formuladora_combined_cycle_plant.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
