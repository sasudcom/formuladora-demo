# Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica

- **Português (Brasil):** *Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica*
- **English:** *Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_transient_thermal_inertia_es.pdf`)](./Formuladora_Monografia_transient_thermal_inertia_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_transient_thermal_inertia_pt_BR.pdf`)](./Formuladora_Monografia_transient_thermal_inertia_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_transient_thermal_inertia_en.pdf`)](./Formuladora_Monografia_transient_thermal_inertia_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`49c828b27aeb4f7f3feb67a1...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `2` | **Variables Gobernantes Activas:** `x1, x2, x2_lpf, x3`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  y [K] = x1 + x2_lpf*(0.00012474*x1*x3/x2 + 0.997874)/x3
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (2 parám.)** | **`1.0000`** | **`0.1757`** | **`0.1468`** | `0.05024` |
| Gradient Boosting (`GBM`) | `0.2261` | `22.5850` | `17.6167` | `17.6167` |
| Random Forest (`RF`) | `0.2019` | `22.9347` | `18.1473` | `18.1473` |
| Red Neuronal (`MLP`) | `0.9186` | `7.3263` | `6.1161` | `2.8350` |
| Regresión Lineal (`Ridge`) | `0.9998` | `0.3491` | `0.2684` | `0.1102` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_TransientThermalInertia.st`](./FB_FM_TransientThermalInertia.st)
- [`formuladora_transient_thermal_inertia.fmu`](./formuladora_transient_thermal_inertia.fmu)
- [`formuladora_transient_thermal_inertia.h`](./formuladora_transient_thermal_inertia.h)
- [`formuladora_transient_thermal_inertia.py`](./formuladora_transient_thermal_inertia.py)
- [`formuladora_transient_thermal_inertia_ctypes.c`](./formuladora_transient_thermal_inertia_ctypes.c)
- [`formuladora_transient_thermal_inertia_ctypes.dll`](./formuladora_transient_thermal_inertia_ctypes.dll)
- [`formuladora_transient_thermal_inertia_ctypes.py`](./formuladora_transient_thermal_inertia_ctypes.py)
- [`formuladora_transient_thermal_inertia_matlab.m`](./formuladora_transient_thermal_inertia_matlab.m)
- [`mex_formuladora_transient_thermal_inertia.c`](./mex_formuladora_transient_thermal_inertia.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
