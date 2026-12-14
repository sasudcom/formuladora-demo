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
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`276470f4bd24bf9bed33860c...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `4` | **Variables Activas:** `D, L, Q, epsilon, mu, rho`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  delta_p [Pa] = 1.12632*L*Q**2*rho/(D**5*log(4.31878*(D*mu/(Q*rho))**0.909251 + 0.219916*epsilon/D)**2)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (4 parám.)** | **`0.9997`** | **`2550.5244`** | **`893.5049`** | `453.1970` |
| Gradient Boosting (`GBM`) | `0.1639` | `145011.4202` | `73347.7428` | `36702.9947` |
| Random Forest (`RF`) | `0.1028` | `150218.7886` | `84178.8334` | `21744.3502` |
| Red Neuronal (`MLP`) | `0.9067` | `48451.9094` | `16845.0941` | `13203.2998` |
| Regresión Lineal (`Ridge`) | `0.9510` | `35106.7818` | `10698.0729` | `8748.5046` |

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
