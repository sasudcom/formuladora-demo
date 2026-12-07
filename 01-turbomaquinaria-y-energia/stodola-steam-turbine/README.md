# Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)

- **Português (Brasil):** *Turbomáquinas Térmicas — Descarga Compressível Elíptica com Estrangulamento (Lei de Stodola)*
- **English:** *Thermal Turbomachinery — Choked Elliptic Compressible Steam Flow (Stodola Law)*
- **Origen de los datos:** `Benchmark físico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_stodola_steam_turbine_es.pdf`)](./Formuladora_Monografia_stodola_steam_turbine_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_stodola_steam_turbine_pt_BR.pdf`)](./Formuladora_Monografia_stodola_steam_turbine_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_stodola_steam_turbine_en.pdf`)](./Formuladora_Monografia_stodola_steam_turbine_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`4be902b4468c200802a88bdb...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL`
- **Parámetros Calibrados:** `5` | **Variables Activas:** `x1, x2, x3, x4`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  y [kg/s] = sqrt(x1)*sqrt(x3)*x4*((0.681041*x1/x2 - 0.656917)/(x1/x2 - 0.950125) - 0.308836/(x1**2/x2**2 - 0.279545))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (5 parám.)** | **`0.9999`** | **`0.02002`** | **`0.01008`** | `-0.000528` |
| Gradient Boosting (`GBM`) | `0.6976` | `1.1137` | `0.748` | `-0.5117` |
| Random Forest (`RF`) | `0.6502` | `1.1979` | `0.8551` | `-0.4761` |
| Red Neuronal (`MLP`) | `0.9844` | `0.2532` | `0.1848` | `-0.009992` |
| Regresión Lineal (`Ridge`) | `0.7584` | `0.9955` | `0.7338` | `-0.2924` |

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
