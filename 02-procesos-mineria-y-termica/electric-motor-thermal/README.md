# Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada

- **Português (Brasil):** *Máquinas Elétricas — Temperatura Estacionária de Enrolamentos sob Convecção Forçada*
- **English:** *Electrical Machines — Steady-State Winding Temperature Under Forced Convection*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_electric_motor_thermal_es.pdf`)](./Formuladora_Monografia_electric_motor_thermal_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_electric_motor_thermal_pt_BR.pdf`)](./Formuladora_Monografia_electric_motor_thermal_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_electric_motor_thermal_en.pdf`)](./Formuladora_Monografia_electric_motor_thermal_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`695b9a25eaa0e39262ad4e68...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `3` | **Variables Gobernantes Activas:** `G_base, G_forced, I, P_other, R_amb, T_amb, alpha_R, v_air, v_rated`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  T_w [K] = T_amb + (I**2*R_amb + 0.878797*P_other)/(G_base + 0.969275*G_forced*(v_air/v_rated)**0.624861 - I**2*R_amb*alpha_R)
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (3 parám.)** | **`0.9998`** | **`0.5172`** | **`0.3552`** | `-0.182` |
| Gradient Boosting (`GBM`) | `0.8980` | `10.9153` | `7.0285` | `1.9399` |
| Random Forest (`RF`) | `0.8661` | `12.5052` | `8.3970` | `0.8859` |
| Red Neuronal (`MLP`) | `0.9565` | `7.1268` | `5.1536` | `-0.6529` |
| Regresión Lineal (`Ridge`) | `0.8648` | `12.5694` | `9.1338` | `2.2470` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_ElectricMotorThermal.st`](./FB_FM_ElectricMotorThermal.st)
- [`formuladora_electric_motor_thermal.bas`](./formuladora_electric_motor_thermal.bas)
- [`formuladora_electric_motor_thermal.fmu`](./formuladora_electric_motor_thermal.fmu)
- [`formuladora_electric_motor_thermal.h`](./formuladora_electric_motor_thermal.h)
- [`formuladora_electric_motor_thermal.py`](./formuladora_electric_motor_thermal.py)
- [`formuladora_electric_motor_thermal_ctypes.c`](./formuladora_electric_motor_thermal_ctypes.c)
- [`formuladora_electric_motor_thermal_ctypes.dll`](./formuladora_electric_motor_thermal_ctypes.dll)
- [`formuladora_electric_motor_thermal_ctypes.py`](./formuladora_electric_motor_thermal_ctypes.py)
- [`formuladora_electric_motor_thermal_excel.txt`](./formuladora_electric_motor_thermal_excel.txt)
- [`formuladora_electric_motor_thermal_lean.h`](./formuladora_electric_motor_thermal_lean.h)
- [`formuladora_electric_motor_thermal_matlab.m`](./formuladora_electric_motor_thermal_matlab.m)
- [`mex_formuladora_electric_motor_thermal.c`](./mex_formuladora_electric_motor_thermal.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_EXCEL_VBA_es.md`](./README_EXCEL_VBA_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_EXCEL_VBA_pt_BR.md`](./README_EXCEL_VBA_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_EXCEL_VBA_en.md`](./README_EXCEL_VBA_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
