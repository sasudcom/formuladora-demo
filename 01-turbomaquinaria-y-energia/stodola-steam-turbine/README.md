# Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)

- **Português (Brasil):** *Turbomáquinas Térmicas — Descarga Compressível Elíptica com Estrangulamento (Lei de Stodola)*
- **English:** *Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_stodola_steam_turbine_es.pdf`)](./Formuladora_Monografia_stodola_steam_turbine_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_stodola_steam_turbine_pt_BR.pdf`)](./Formuladora_Monografia_stodola_steam_turbine_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_stodola_steam_turbine_en.pdf`)](./Formuladora_Monografia_stodola_steam_turbine_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`8915187988423876ddda1bb2...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL ACOTADA`
- **Parámetros Calibrados:** `5` | **Variables Gobernantes Activas:** `x1, x2, x3, x4`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  y [kg/s] = sqrt(x1)*sqrt(x3)*x4*((0.681041*x1/x2 - 0.656917)/(x1/x2 - 0.950125) - 0.308836/(x1**2/x2**2 - 0.279545))
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (5 parám.)** | **`0.9999`** | **`0.02002`** | **`0.01008`** | `-0.000528` |
| Gradient Boosting (`GBM`) | `0.6976` | `1.1137` | `0.748` | `-0.5117` |
| Random Forest (`RF`) | `0.6502` | `1.1979` | `0.8551` | `-0.4761` |
| Red Neuronal (`MLP`) | `0.9844` | `0.2532` | `0.1848` | `-0.009992` |
| Regresión Lineal (`Ridge`) | `0.7584` | `0.9955` | `0.7338` | `-0.2924` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_StodolaSteamTurbine.st`](./FB_FM_StodolaSteamTurbine.st)
- [`formuladora_stodola_steam_turbine.bas`](./formuladora_stodola_steam_turbine.bas)
- [`formuladora_stodola_steam_turbine.fmu`](./formuladora_stodola_steam_turbine.fmu)
- [`formuladora_stodola_steam_turbine.h`](./formuladora_stodola_steam_turbine.h)
- [`formuladora_stodola_steam_turbine.py`](./formuladora_stodola_steam_turbine.py)
- [`formuladora_stodola_steam_turbine_ctypes.c`](./formuladora_stodola_steam_turbine_ctypes.c)
- [`formuladora_stodola_steam_turbine_ctypes.dll`](./formuladora_stodola_steam_turbine_ctypes.dll)
- [`formuladora_stodola_steam_turbine_ctypes.py`](./formuladora_stodola_steam_turbine_ctypes.py)
- [`formuladora_stodola_steam_turbine_excel.txt`](./formuladora_stodola_steam_turbine_excel.txt)
- [`formuladora_stodola_steam_turbine_lean.h`](./formuladora_stodola_steam_turbine_lean.h)
- [`formuladora_stodola_steam_turbine_matlab.m`](./formuladora_stodola_steam_turbine_matlab.m)
- [`mex_formuladora_stodola_steam_turbine.c`](./mex_formuladora_stodola_steam_turbine.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
