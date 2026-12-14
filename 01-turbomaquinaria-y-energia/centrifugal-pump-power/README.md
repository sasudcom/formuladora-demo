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
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`90caf6e0839ff60778e0e6c3...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `6` | **Variables Activas:** `D, Q, delta_p, mu, n, rho`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  P_el [W] = 0.00251444*D**5*n**3*rho + Q*delta_p*(144476.0*(mu/(D**2*n*rho))**1.19162 + 112.289*(-0.0718327 + Q/(D**3*n))**2 + 1.18557)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (6 parám.)** | **`0.9988`** | **`7418.8396`** | **`2089.5269`** | `1933.9381` |
| Gradient Boosting (`GBM`) | `0.6663` | `121350.9935` | `30542.1148` | `29184.7538` |
| Random Forest (`RF`) | `0.6577` | `122907.9101` | `32360.3875` | `31133.8800` |
| Red Neuronal (`MLP`) | `0.9739` | `33933.7583` | `11008.3788` | `9314.8857` |
| Regresión Lineal (`Ridge`) | `0.9980` | `9381.0331` | `2787.6365` | `2616.1441` |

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
