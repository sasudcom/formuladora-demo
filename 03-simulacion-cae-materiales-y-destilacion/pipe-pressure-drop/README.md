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
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`e0e076a1b397c950cc660d6b...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `5` | **Variables Activas:** `D, L, Q, epsilon, mu, rho`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  delta_p [Pa] = 1.35785*L*Q**2*rho/(D**5*log(0.198543*(epsilon/D)**1.09788 + 4.40011*(D*mu/(Q*rho))**0.982414)**2)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (5 parám.)** | **`0.9999`** | **`1541.47`** | **`730.35`** | `109.99` |
| Gradient Boosting (`GBM`) | `0.1639` | `145011.42` | `73347.74` | `36702.99` |
| Random Forest (`RF`) | `0.1028` | `150218.79` | `84178.83` | `21744.35` |
| Red Neuronal (`MLP`) | `0.9067` | `48451.91` | `16845.09` | `13203.30` |
| Regresión Lineal (`Ridge`) | `0.9510` | `35106.78` | `10698.07` | `8748.50` |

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
