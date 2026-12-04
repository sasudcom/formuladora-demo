# Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas

- **Português (Brasil):** *Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas*
- **English:** *Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_kelmarsh_wind_scada_es.pdf`)](./Formuladora_Monografia_kelmarsh_wind_scada_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_kelmarsh_wind_scada_pt_BR.pdf`)](./Formuladora_Monografia_kelmarsh_wind_scada_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_kelmarsh_wind_scada_en.pdf`)](./Formuladora_Monografia_kelmarsh_wind_scada_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`4c24b208e52c81a540140e02...`)

## Síntesis Física y Contraste Fuera de Muestra (`test_id (interpolación validada con retención activa fuera de rango)`)

- **Dictamen:** `VALIDADO SOLO EN INTERPOLACIÓN (Guarda Activa)`
- **Parámetros Calibrados:** `2` | **Variables Gobernantes Activas:** `T_amb, v_wind`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  P_act [kW] = 4348.67*tanh(0.137094*v_wind**3/(T_amb + 273.15))
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (2 parám.)** | **`0.9732`** | **`73.2263`** | **`55.5800`** | `-4.5924` |
| Gradient Boosting (`GBM`) | `0.9754` | `70.1375` | `51.9457` | `-4.9585` |
| Random Forest (`RF`) | `0.9737` | `72.5441` | `53.5300` | `-3.8166` |
| Red Neuronal (`MLP`) | `0.9750` | `70.6925` | `53.1577` | `-12.0591` |
| Regresión Lineal (`Ridge`) | `0.9526` | `97.3436` | `78.3066` | `-3.1486` |

## Módulos Ejecutables y Guías de Integración

- [`FB_Formuladora_KelmarshWindScada.st`](./FB_Formuladora_KelmarshWindScada.st)
- [`formuladora_kelmarsh_wind_scada.bas`](./formuladora_kelmarsh_wind_scada.bas)
- [`formuladora_kelmarsh_wind_scada.fmu`](./formuladora_kelmarsh_wind_scada.fmu)
- [`formuladora_kelmarsh_wind_scada.h`](./formuladora_kelmarsh_wind_scada.h)
- [`formuladora_kelmarsh_wind_scada.py`](./formuladora_kelmarsh_wind_scada.py)
- [`formuladora_kelmarsh_wind_scada_ctypes.c`](./formuladora_kelmarsh_wind_scada_ctypes.c)
- [`formuladora_kelmarsh_wind_scada_ctypes.dll`](./formuladora_kelmarsh_wind_scada_ctypes.dll)
- [`formuladora_kelmarsh_wind_scada_ctypes.py`](./formuladora_kelmarsh_wind_scada_ctypes.py)
- [`formuladora_kelmarsh_wind_scada_excel.txt`](./formuladora_kelmarsh_wind_scada_excel.txt)
- [`formuladora_kelmarsh_wind_scada_lean.h`](./formuladora_kelmarsh_wind_scada_lean.h)
- [`formuladora_kelmarsh_wind_scada_matlab.m`](./formuladora_kelmarsh_wind_scada_matlab.m)
- [`mex_formuladora_kelmarsh_wind_scada.c`](./mex_formuladora_kelmarsh_wind_scada.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
