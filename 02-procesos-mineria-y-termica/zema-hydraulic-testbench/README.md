# Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico

- **Português (Brasil):** *Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica*
- **English:** *ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_zema_hydraulic_testbench_es.pdf`)](./Formuladora_Monografia_zema_hydraulic_testbench_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_zema_hydraulic_testbench_pt_BR.pdf`)](./Formuladora_Monografia_zema_hydraulic_testbench_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_zema_hydraulic_testbench_en.pdf`)](./Formuladora_Monografia_zema_hydraulic_testbench_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`f2e79bac5fcfeb0a2e8df465...`)

## Síntesis Física y Contraste Fuera de Muestra (`test_ood`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `3` | **Variables Gobernantes Activas:** `P_pump, Q_cool`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  P_elec [W] = 30.5129*P_pump**0.866432 + 247.629*Q_cool*log(0.103566*Q_cool)**2 + 934.162*log(0.103566*Q_cool)
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (3 parám.)** | **`0.9831`** | **`37.8767`** | **`37.2557`** | `37.2557` |
| Gradient Boosting (`GBM`) | `0.9972` | `15.3036` | `12.9237` | `11.2173` |
| Random Forest (`RF`) | `0.9911` | `27.5181` | `21.2971` | `17.8143` |
| Red Neuronal (`MLP`) | `0.8456` | `114.34` | `76.8122` | `76.7973` |
| Regresión Lineal (`Ridge`) | `0.5746` | `189.82` | `121.18` | `-82.4956` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_ZemaHydraulicTestbench.st`](./FB_FM_ZemaHydraulicTestbench.st)
- [`formuladora_zema_hydraulic_testbench.bas`](./formuladora_zema_hydraulic_testbench.bas)
- [`formuladora_zema_hydraulic_testbench.fmu`](./formuladora_zema_hydraulic_testbench.fmu)
- [`formuladora_zema_hydraulic_testbench.h`](./formuladora_zema_hydraulic_testbench.h)
- [`formuladora_zema_hydraulic_testbench.py`](./formuladora_zema_hydraulic_testbench.py)
- [`formuladora_zema_hydraulic_testbench_ctypes.c`](./formuladora_zema_hydraulic_testbench_ctypes.c)
- [`formuladora_zema_hydraulic_testbench_ctypes.dll`](./formuladora_zema_hydraulic_testbench_ctypes.dll)
- [`formuladora_zema_hydraulic_testbench_ctypes.py`](./formuladora_zema_hydraulic_testbench_ctypes.py)
- [`formuladora_zema_hydraulic_testbench_excel.txt`](./formuladora_zema_hydraulic_testbench_excel.txt)
- [`formuladora_zema_hydraulic_testbench_lean.h`](./formuladora_zema_hydraulic_testbench_lean.h)
- [`formuladora_zema_hydraulic_testbench_matlab.m`](./formuladora_zema_hydraulic_testbench_matlab.m)
- [`mex_formuladora_zema_hydraulic_testbench.c`](./mex_formuladora_zema_hydraulic_testbench.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
