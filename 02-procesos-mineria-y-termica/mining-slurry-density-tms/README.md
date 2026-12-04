# Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)

- **Português (Brasil):** *Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)*
- **English:** *Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_mining_slurry_tms_es.pdf`)](./Formuladora_Monografia_mining_slurry_tms_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_mining_slurry_tms_pt_BR.pdf`)](./Formuladora_Monografia_mining_slurry_tms_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_mining_slurry_tms_en.pdf`)](./Formuladora_Monografia_mining_slurry_tms_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`3ba4c68b6d68f9282c748c43...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `2` | **Variables Gobernantes Activas:** `Q_pulp, dP_exc, dP_fric`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  TMS [t/h] = 0.0603803*Q_pulp*(1.07504*dP_exc - 0.363721*dP_fric)
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (2 parám.)** | **`0.9996`** | **`4.4128`** | **`3.5263`** | `-0.0625` |
| Gradient Boosting (`GBM`) | `0.9983` | `9.4558` | `7.1106` | `0.4755` |
| Random Forest (`RF`) | `0.9978` | `10.6044` | `7.7392` | `0.9745` |
| Red Neuronal (`MLP`) | `0.9977` | `10.8751` | `8.4609` | `0.9578` |
| Regresión Lineal (`Ridge`) | `0.9721` | `38.1407` | `31.1147` | `5.0786` |

## Módulos Ejecutables y Guías de Integración

- [`FB_Formuladora_MiningSlurryTms.st`](./FB_Formuladora_MiningSlurryTms.st)
- [`formuladora_mining_slurry_tms.bas`](./formuladora_mining_slurry_tms.bas)
- [`formuladora_mining_slurry_tms.fmu`](./formuladora_mining_slurry_tms.fmu)
- [`formuladora_mining_slurry_tms.h`](./formuladora_mining_slurry_tms.h)
- [`formuladora_mining_slurry_tms.py`](./formuladora_mining_slurry_tms.py)
- [`formuladora_mining_slurry_tms_ctypes.c`](./formuladora_mining_slurry_tms_ctypes.c)
- [`formuladora_mining_slurry_tms_ctypes.dll`](./formuladora_mining_slurry_tms_ctypes.dll)
- [`formuladora_mining_slurry_tms_ctypes.py`](./formuladora_mining_slurry_tms_ctypes.py)
- [`formuladora_mining_slurry_tms_excel.txt`](./formuladora_mining_slurry_tms_excel.txt)
- [`formuladora_mining_slurry_tms_lean.h`](./formuladora_mining_slurry_tms_lean.h)
- [`formuladora_mining_slurry_tms_matlab.m`](./formuladora_mining_slurry_tms_matlab.m)
- [`mex_formuladora_mining_slurry_tms.c`](./mex_formuladora_mining_slurry_tms.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
