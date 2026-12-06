# Procesos Térmicos — Intercambiador de Calor con Tiempo Muerto en Cañería (τ_d = 60 s)

- **Português (Brasil):** *Processos Térmicos — Trocador de Calor com Tempo Morto em Tubulação (τ_d = 60 s)*
- **English:** *Thermal Processes — Industrial Heat Exchanger with Piping Dead-Time (τ_d = 60 s)*
- **Origen de los datos:** `Benchmark dinámico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_heat_exchanger_deadtime_es.pdf`)](./Formuladora_Monografia_heat_exchanger_deadtime_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_heat_exchanger_deadtime_pt_BR.pdf`)](./Formuladora_Monografia_heat_exchanger_deadtime_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_heat_exchanger_deadtime_en.pdf`)](./Formuladora_Monografia_heat_exchanger_deadtime_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`81401064f933b426ce34ba6c...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `5` | **Variables Activas:** `T_cold_in, T_hot_in, m_dot_cold, m_dot_hot`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Q_duty [kW] = 169.915*m_dot_hot*(((T_hot_in + 273.15)/(T_cold_in + 273.15) - 0.111472*m_dot_hot/m_dot_cold)**3 - 0.581376*(T_hot_in + 273.15)**2*(((T_hot_in + 273.15)/(T_cold_in + 273.15) - 0.111472*m_dot_hot/m_dot_cold)**3)**3.49923*log(0.699603*(T_hot_in + 273.15)/(T_cold_in + 273.15))**2/(T_cold_in + 273.15)**2)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (5 parám.)** | **`0.9783`** | **`99.8674`** | **`66.6316`** | `55.2354` |
| Gradient Boosting (`GBM`) | `0.4390` | `507.48` | `376.94` | `363.72` |
| Random Forest (`RF`) | `0.3965` | `526.35` | `394.30` | `382.68` |
| Red Neuronal (`MLP`) | `0.9034` | `210.54` | `157.86` | `144.82` |
| Regresión Lineal (`Ridge`) | `0.9448` | `159.14` | `116.23` | `99.0625` |

## Diagnóstico Gráfico Fuera de Muestra

![Diagnóstico fuera de muestra](./assets/diagnostico.png)

## Módulos Ejecutables por Tecnología

| Directorio | Tecnología | Entorno / Contenido |
| :--- | :--- | :--- |
| [**`plc-iec61131/`**](./plc-iec61131/) | PLC / Automatización (`IEC 61131-3 .st`) | CODESYS 3.5, TwinCAT 3, Studio 5000 *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`c99/`**](./c99/) | ISO C99 (`*.h` y `*_lean.h`) | Sistemas embebidos, gateways C/C++ y solvers FEM/CFD *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`fmu/`**](./fmu/) | Co-Simulación `FMI 2.0` (`*.fmu`) | Simulink, ANSYS, OpenModelica, FMPy (`sources/` + `win64`) *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`matlab-mex/`**](./matlab-mex/) | MATLAB / Simulink (`mex_*.c` + `*.m`) | Pasarela C-MEX escalar/vectorial y autocomprobación *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`python/`**](./python/) | Python y puente nativo `ctypes/` | Módulo autónomo sin dependencias + subcarpeta `ctypes/` C99/DLL *(incluye `README` en `es`, `pt-BR`, `en`)* |
