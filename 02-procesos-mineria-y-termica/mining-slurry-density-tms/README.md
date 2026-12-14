# Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)

- **Português (Brasil):** *Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)*
- **English:** *Mineral Processing — Nuclear-Free Hydrocyclone Dry Solids Mass Tonnage (TMS)*
- **Origen de los datos:** `Benchmark físico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_mining_slurry_tms_es.pdf`)](./Formuladora_Monografia_mining_slurry_tms_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_mining_slurry_tms_pt_BR.pdf`)](./Formuladora_Monografia_mining_slurry_tms_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_mining_slurry_tms_en.pdf`)](./Formuladora_Monografia_mining_slurry_tms_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`e8b00d2e088d86d3349fcb81...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `2` | **Variables Activas:** `Q_pulp, dP_exc, dP_fric`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  TMS [t/h] = 6.4911e-5*Q_pulp*dP_exc*Abs((1000.0*dP_exc - 338.333*dP_fric)/dP_exc)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (2 parám.)** | **`0.9996`** | **`4.4128`** | **`3.5263`** | `-0.0625` |
| Gradient Boosting (`GBM`) | `0.9983` | `9.4558` | `7.1106` | `0.4755` |
| Random Forest (`RF`) | `0.9978` | `10.6044` | `7.7392` | `0.9745` |
| Red Neuronal (`MLP`) | `0.9977` | `10.8751` | `8.4609` | `0.9578` |
| Regresión Lineal (`Ridge`) | `0.9721` | `38.1407` | `31.1147` | `5.0786` |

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
