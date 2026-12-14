# Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)

- **Português (Brasil):** *Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)*
- **English:** *Industrial Gas Turbine — Hourly Electrical Energy Generation (15,039 rows, 2011–2015)*
- **Origen de los datos:** `SCADA real (UCI, 15k h)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_gas_turbine_power_15k_es.pdf`)](./Formuladora_Monografia_gas_turbine_power_15k_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_gas_turbine_power_15k_pt_BR.pdf`)](./Formuladora_Monografia_gas_turbine_power_15k_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_gas_turbine_power_15k_en.pdf`)](./Formuladora_Monografia_gas_turbine_power_15k_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`7f9a3f1bd366ec8e16d76f26...`)

## Síntesis Física y Contraste Simétrico (`test_future`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `4` | **Variables Activas:** `AP, AT, CDP, TIT`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  TEY [MWh] = 18.2313*CDP*((3392.84*sqrt(CDP/AP) - 1.4301e+7*CDP**2/AP**2)*exp(-1000.0*CDP/AP) + (-1.76542*AT + TIT - 209.074)/(TIT + 273.15))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (4 parám.)** | **`0.9936`** | **`1.1977`** | **`0.9348`** | `0.1770` |
| Gradient Boosting (`GBM`) | `0.9832` | `1.9385` | `1.5771` | `1.3656` |
| Random Forest (`RF`) | `0.9821` | `2.0025` | `1.5976` | `1.3725` |
| Red Neuronal (`MLP`) | `0.9341` | `3.8432` | `3.6126` | `3.5749` |
| Regresión Lineal (`Ridge`) | `0.9395` | `3.6831` | `3.5225` | `3.4946` |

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
