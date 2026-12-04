# Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape

- **Português (Brasil):** *Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão*
- **English:** *Industrial Gas Turbine — Predictive Exhaust Carbon Monoxide (CO) Emissions Monitoring*
- **Origen de los datos:** `SCADA real (UCI, 15k h)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_gas_turbine_co_kinetics_es.pdf`)](./Formuladora_Monografia_gas_turbine_co_kinetics_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_gas_turbine_co_kinetics_pt_BR.pdf`)](./Formuladora_Monografia_gas_turbine_co_kinetics_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_gas_turbine_co_kinetics_en.pdf`)](./Formuladora_Monografia_gas_turbine_co_kinetics_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`d13be89eaca8f30a87e9a0a0...`)

## Síntesis Física y Contraste Simétrico (`test_future`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL`
- **Parámetros Calibrados:** `4` | **Variables Activas:** `AP, AT, TAT, TEY, TIT`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  CO [mg/m3] = 4.79091e+25*AP**4*(0.00747496*TEY - 6.67409)/(TEY**4*(AT + 273.15)**4*(TAT + 273.15)**3*(TIT + 273.15)**3) - 3.94311e+28*AP**4*(1.88499e-7*TEY**3 - 6.22329)/(TEY**4*(AT + 273.15)**4*(TAT + 273.15)**4*(TIT + 273.15)**3)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (4 parám.)** | **`0.6154`** | **`1.3578`** | **`0.818`** | `0.4588` |
| Gradient Boosting (`GBM`) | `0.4275` | `1.6565` | `0.923` | `0.2894` |
| Random Forest (`RF`) | `0.5704` | `1.4350` | `0.8516` | `0.1156` |
| Red Neuronal (`MLP`) | `0.5533` | `1.4633` | `0.9589` | `-0.09892` |
| Regresión Lineal (`Ridge`) | `0.2345` | `1.9155` | `1.3163` | `1.0720` |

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
| [**`excel-vba/`**](./excel-vba/) | Hojas de Cálculo (`LAMBDA` + `*.bas`) | Fórmulas Excel 365 (`;` y `,`) y módulo VBA clásico *(incluye `README` en `es`, `pt-BR`, `en`)* |
