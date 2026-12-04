# Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento

- **Português (Brasil):** *Bombas Centrífugas Industriais — Potência Elétrica de Acionamento*
- **English:** *Industrial Centrifugal Pumps — Drive Electrical Power*
- **Origen de los datos:** `Benchmark físico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_centrifugal_pump_power_es.pdf`)](./Formuladora_Monografia_centrifugal_pump_power_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_centrifugal_pump_power_pt_BR.pdf`)](./Formuladora_Monografia_centrifugal_pump_power_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_centrifugal_pump_power_en.pdf`)](./Formuladora_Monografia_centrifugal_pump_power_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`926c4a274fd96ac94f327e10...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `3` | **Variables Activas:** `D, Q, delta_p, n`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  P_el [W] = Q*delta_p*(1.53107 + Q**3*(-17.7454 + 118.333*Q/(D**3*n))**3/(D**9*n**3))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (3 parám.)** | **`0.9968`** | **`11950.40`** | **`3285.24`** | `2795.29` |
| Gradient Boosting (`GBM`) | `0.6663` | `121350.99` | `30542.11` | `29184.75` |
| Random Forest (`RF`) | `0.6577` | `122907.91` | `32360.39` | `31133.88` |
| Red Neuronal (`MLP`) | `0.9739` | `33933.76` | `11008.38` | `9314.89` |
| Regresión Lineal (`Ridge`) | `0.9980` | `9381.03` | `2787.64` | `2616.14` |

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
