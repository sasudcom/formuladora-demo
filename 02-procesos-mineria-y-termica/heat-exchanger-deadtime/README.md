# Procesos Térmicos — Intercambiador de Calor con Tiempo Muerto en Cañería (τ_d = 60 s)

- **Português (Brasil):** *Processos Térmicos — Trocador de Calor com Tempo Morto em Tubulação (τ_d = 60 s)*
- **English:** *Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_heat_exchanger_deadtime_es.pdf`)](./Formuladora_Monografia_heat_exchanger_deadtime_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_heat_exchanger_deadtime_pt_BR.pdf`)](./Formuladora_Monografia_heat_exchanger_deadtime_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_heat_exchanger_deadtime_en.pdf`)](./Formuladora_Monografia_heat_exchanger_deadtime_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`a706eefe0a02cc7ad6cd9e7f...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO (Dominio y Extrapolación Evaluada)`
- **Parámetros Calibrados:** `5` | **Variables Gobernantes Activas:** `T_cold_in, T_hot_in, m_dot_cold, m_dot_hot`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Q_duty [kW] = 169.915*m_dot_hot*(((T_hot_in + 273.15)/(T_cold_in + 273.15) - 0.111472*m_dot_hot/m_dot_cold)**3 - 0.581376*(T_hot_in + 273.15)**2*(((T_hot_in + 273.15)/(T_cold_in + 273.15) - 0.111472*m_dot_hot/m_dot_cold)**3)**3.49923*log(0.699603*(T_hot_in + 273.15)/(T_cold_in + 273.15))**2/(T_cold_in + 273.15)**2)
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (5 parám.)** | **`0.9783`** | **`99.8674`** | **`66.6316`** | `55.2354` |
| Gradient Boosting (`GBM`) | `0.4390` | `507.48` | `376.94` | `363.72` |
| Random Forest (`RF`) | `0.3965` | `526.35` | `394.30` | `382.68` |
| Red Neuronal (`MLP`) | `0.9034` | `210.54` | `157.86` | `144.82` |
| Regresión Lineal (`Ridge`) | `0.9448` | `159.14` | `116.23` | `99.0625` |

## Módulos Ejecutables y Guías de Integración

- [`FB_FM_HeatExchangerDeadtime.st`](./FB_FM_HeatExchangerDeadtime.st)
- [`formuladora_heat_exchanger_deadtime.fmu`](./formuladora_heat_exchanger_deadtime.fmu)
- [`formuladora_heat_exchanger_deadtime.h`](./formuladora_heat_exchanger_deadtime.h)
- [`formuladora_heat_exchanger_deadtime.py`](./formuladora_heat_exchanger_deadtime.py)
- [`formuladora_heat_exchanger_deadtime_ctypes.c`](./formuladora_heat_exchanger_deadtime_ctypes.c)
- [`formuladora_heat_exchanger_deadtime_ctypes.dll`](./formuladora_heat_exchanger_deadtime_ctypes.dll)
- [`formuladora_heat_exchanger_deadtime_ctypes.py`](./formuladora_heat_exchanger_deadtime_ctypes.py)
- [`formuladora_heat_exchanger_deadtime_matlab.m`](./formuladora_heat_exchanger_deadtime_matlab.m)
- [`mex_formuladora_heat_exchanger_deadtime.c`](./mex_formuladora_heat_exchanger_deadtime.c)

### Guías Técnicas por Idioma (`README`)
- **Español:** [`README_C99_es.md`](./README_C99_es.md) · [`README_CTYPES_es.md`](./README_CTYPES_es.md) · [`README_FMU_es.md`](./README_FMU_es.md) · [`README_MATLAB_MEX_es.md`](./README_MATLAB_MEX_es.md) · [`README_PLC_CODESYS_es.md`](./README_PLC_CODESYS_es.md) · [`README_PYTHON_es.md`](./README_PYTHON_es.md)
- **Português (Brasil):** [`README_C99_pt_BR.md`](./README_C99_pt_BR.md) · [`README_CTYPES_pt_BR.md`](./README_CTYPES_pt_BR.md) · [`README_FMU_pt_BR.md`](./README_FMU_pt_BR.md) · [`README_MATLAB_MEX_pt_BR.md`](./README_MATLAB_MEX_pt_BR.md) · [`README_PLC_CODESYS_pt_BR.md`](./README_PLC_CODESYS_pt_BR.md) · [`README_PYTHON_pt_BR.md`](./README_PYTHON_pt_BR.md)
- **English:** [`README_C99_en.md`](./README_C99_en.md) · [`README_CTYPES_en.md`](./README_CTYPES_en.md) · [`README_FMU_en.md`](./README_FMU_en.md) · [`README_MATLAB_MEX_en.md`](./README_MATLAB_MEX_en.md) · [`README_PLC_CODESYS_en.md`](./README_PLC_CODESYS_en.md) · [`README_PYTHON_en.md`](./README_PYTHON_en.md)
