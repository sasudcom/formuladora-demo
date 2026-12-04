# Tuberías Industriales — Pérdida de Carga en Líneas de Proceso

- **Português (Brasil):** *Tubulações Industriais — Perda de Carga em Linhas de Processo*
- **English:** *Industrial Piping — Frictional Pressure Drop Across Process Lines*
- **Origen de los datos:** `Benchmark físico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_pipe_pressure_drop_es.pdf`)](./Formuladora_Monografia_pipe_pressure_drop_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_pipe_pressure_drop_pt_BR.pdf`)](./Formuladora_Monografia_pipe_pressure_drop_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_pipe_pressure_drop_en.pdf`)](./Formuladora_Monografia_pipe_pressure_drop_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`db9f7970e351a0a4efe779fa...`)

## Síntesis Física y Contraste Simétrico (`sealed_id_test — interpolación validada (retención activa fuera de rango)`)

- **Dictamen:** `SOLO INTERPOLACIÓN (Guarda Activa)`
- **Parámetros Calibrados:** `2` | **Variables Activas:** `D, L, Q, epsilon, mu, rho`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  delta_p [Pa] = 0.0980023*L*Q**2*rho/(D**4*(-0.250417*D*(-28.947*Q + 27001.0*epsilon + 581.044*mu) + 6.89641*D))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (2 parám.)** | **`0.9823`** | **`9861.84`** | **`4897.61`** | `2093.14` |
| Gradient Boosting (`GBM`) | `0.0678` | `71513.46` | `40301.74` | `30012.49` |
| Random Forest (`RF`) | `0.0053` | `73872.68` | `42203.02` | `31353.80` |
| Red Neuronal (`MLP`) | `0.9845` | `9235.41` | `4527.04` | `80.2324` |
| Regresión Lineal (`Ridge`) | `0.9922` | `6544.35` | `3274.98` | `1251.64` |

## Diagnóstico Gráfico Fuera de Muestra

![Diagnóstico fuera de muestra](./assets/diagnostico.png)

## Módulos Ejecutables por Tecnología

| Directorio | Tecnología | Entorno / Contenido |
| :--- | :--- | :--- |
| [**`c99/`**](./c99/) | ISO C99 (`*.h` y `*_lean.h`) | Sistemas embebidos, gateways C/C++ y solvers FEM/CFD *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`fmu/`**](./fmu/) | Co-Simulación `FMI 2.0` (`*.fmu`) | Simulink, ANSYS, OpenModelica, FMPy (`sources/` + `win64`) *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`matlab-mex/`**](./matlab-mex/) | MATLAB / Simulink (`mex_*.c` + `*.m`) | Pasarela C-MEX escalar/vectorial y autocomprobación *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`python/`**](./python/) | Python y puente nativo `ctypes/` | Módulo autónomo sin dependencias + subcarpeta `ctypes/` C99/DLL *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`excel-vba/`**](./excel-vba/) | Hojas de Cálculo (`LAMBDA` + `*.bas`) | Fórmulas Excel 365 (`;` y `,`) y módulo VBA clásico *(incluye `README` en `es`, `pt-BR`, `en`)* |
