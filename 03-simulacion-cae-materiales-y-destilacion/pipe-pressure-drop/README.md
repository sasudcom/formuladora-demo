# Tuberías Industriales — Pérdida de Carga en Líneas de Proceso

- **Português (Brasil):** *Tubulações Industriais — Perda de Carga em Linhas de Processo*
- **English:** *Industrial Piping — Frictional Pressure Drop Across Process Lines*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_pipe_pressure_drop_es.pdf`)](./Formuladora_Monografia_pipe_pressure_drop_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_pipe_pressure_drop_pt_BR.pdf`)](./Formuladora_Monografia_pipe_pressure_drop_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_pipe_pressure_drop_en.pdf`)](./Formuladora_Monografia_pipe_pressure_drop_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`3d481a37b3e0a3ebe9572bd6...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_id_test (interpolación validada con retención activa fuera de rango)`)

- **Dictamen:** `VALIDADO SOLO EN INTERPOLACIÓN (Guarda Activa)`
- **Parámetros Calibrados:** `2` | **Variables Gobernantes Activas:** `D, L, Q, epsilon, mu, rho`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  delta_p [Pa] = 0.0980023*L*Q**2*rho/(D**4*(-0.250417*D*(-28.947*Q + 27001.0*epsilon + 581.044*mu) + 6.89641*D))
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (2 parám.)** | **`0.9823`** | **`9861.84`** | **`4897.61`** | `2093.14` |
| Gradient Boosting (`GBM`) | `0.0678` | `71513.46` | `40301.74` | `30012.49` |
| Random Forest (`RF`) | `0.0053` | `73872.68` | `42203.02` | `31353.80` |
| Red Neuronal (`MLP`) | `0.9845` | `9235.41` | `4527.04` | `80.2324` |
| Regresión Lineal (`Ridge`) | `0.9922` | `6544.35` | `3274.98` | `1251.64` |

## Módulos Ejecutables y Guías de Integración

- [`formuladora_pipe_pressure_drop.bas`](./formuladora_pipe_pressure_drop.bas)
- [`formuladora_pipe_pressure_drop.fmu`](./formuladora_pipe_pressure_drop.fmu)
- [`formuladora_pipe_pressure_drop.h`](./formuladora_pipe_pressure_drop.h)
- [`formuladora_pipe_pressure_drop.py`](./formuladora_pipe_pressure_drop.py)
- [`formuladora_pipe_pressure_drop_ctypes.c`](./formuladora_pipe_pressure_drop_ctypes.c)
- [`formuladora_pipe_pressure_drop_ctypes.dll`](./formuladora_pipe_pressure_drop_ctypes.dll)
- [`formuladora_pipe_pressure_drop_ctypes.py`](./formuladora_pipe_pressure_drop_ctypes.py)
- [`formuladora_pipe_pressure_drop_excel.txt`](./formuladora_pipe_pressure_drop_excel.txt)
- [`formuladora_pipe_pressure_drop_lean.h`](./formuladora_pipe_pressure_drop_lean.h)
- [`formuladora_pipe_pressure_drop_matlab.m`](./formuladora_pipe_pressure_drop_matlab.m)
- [`mex_formuladora_pipe_pressure_drop.c`](./mex_formuladora_pipe_pressure_drop.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
