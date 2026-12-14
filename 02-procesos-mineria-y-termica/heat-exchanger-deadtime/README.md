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
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`6bc053c8bd618c30bb739f42...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `2` | **Variables Activas:** `T_cold_in, T_hot_in, m_dot_cold, m_dot_hot`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Q_duty [kW] = 0.001*(-T_cold_in + T_hot_in)/(0.000252877/m_dot_hot + 7.40587e-5/m_dot_cold)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (2 parám.)** | **`0.9916`** | **`62.0239`** | **`34.8515`** | `9.3178` |
| Gradient Boosting (`GBM`) | `0.4390` | `507.4790` | `376.9372` | `363.7168` |
| Random Forest (`RF`) | `0.3965` | `526.3545` | `394.3010` | `382.6840` |
| Red Neuronal (`MLP`) | `0.9034` | `210.5421` | `157.8569` | `144.8181` |
| Regresión Lineal (`Ridge`) | `0.9448` | `159.1440` | `116.2304` | `99.0625` |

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
