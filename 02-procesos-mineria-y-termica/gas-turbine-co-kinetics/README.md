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
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`ca2959ab3eaf1943593cd09f...`)

## Síntesis Física y Contraste Simétrico (`test_future`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL`
- **Parámetros Calibrados:** `2` | **Variables Activas:** `AH, TIT`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  CO [mg/m3] = 4.77597e-20*(0.01*AH + 1)*exp(60357.3/(TIT + 273.15))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (2 parám.)** | **`0.5888`** | **`1.4039`** | **`0.8663`** | `0.0384` |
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
