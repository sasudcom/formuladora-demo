# Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico

- **Português (Brasil):** *Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica*
- **English:** *ZeMA Physical Hydraulic Test Rig — Full-Cycle Power & Internal Leakage / Thermal Fault Extrapolation*
- **Origen de los datos:** `Bancada física real (ZeMA)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_zema_hydraulic_testbench_es.pdf`)](./Formuladora_Monografia_zema_hydraulic_testbench_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_zema_hydraulic_testbench_pt_BR.pdf`)](./Formuladora_Monografia_zema_hydraulic_testbench_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_zema_hydraulic_testbench_en.pdf`)](./Formuladora_Monografia_zema_hydraulic_testbench_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`75cc9e58d6bcb861f9babe61...`)

## Síntesis Física y Contraste Simétrico (`test_ood`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `3` | **Variables Activas:** `P_pump, T_oil`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  P_elec [W] = 30.498*P_pump**0.86644 - 1767.34*log(0.00313605*T_oil + 0.856613)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (3 parám.)** | **`0.9785`** | **`42.6586`** | **`42.0900`** | `42.0900` |
| Gradient Boosting (`GBM`) | `0.9972` | `15.3036` | `12.9237` | `11.2173` |
| Random Forest (`RF`) | `0.9911` | `27.5181` | `21.2971` | `17.8143` |
| Red Neuronal (`MLP`) | `0.8456` | `114.34` | `76.8122` | `76.7973` |
| Regresión Lineal (`Ridge`) | `0.5746` | `189.82` | `121.18` | `-82.4956` |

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
