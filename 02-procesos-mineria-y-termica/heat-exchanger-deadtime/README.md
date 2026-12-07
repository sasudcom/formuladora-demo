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
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`4e17782752405ba8b617e5de...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `4` | **Variables Activas:** `T_cold_in, T_hot_in, m_dot_cold, m_dot_hot`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Q_duty [kW] = 3.74769*m_dot_hot*(1 - exp(-1.61915*m_dot_cold**0.601586*(1/m_dot_hot)**0.576824))*(-T_cold_in + T_hot_in)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (4 parám.)** | **`0.9920`** | **`60.6506`** | **`33.9235`** | `5.1227` |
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
