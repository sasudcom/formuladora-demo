# Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)

- **Português (Brasil):** *Destilação de ML em Equação Fechada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)*
- **English:** *ML-to-Closed-Form Distillation — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)*
- **Origen de los datos:** `Túnel de viento NASA + GBDT`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_nasa_airfoil_ml_distilled_es.pdf`)](./Formuladora_Monografia_nasa_airfoil_ml_distilled_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_nasa_airfoil_ml_distilled_pt_BR.pdf`)](./Formuladora_Monografia_nasa_airfoil_ml_distilled_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_nasa_airfoil_ml_distilled_en.pdf`)](./Formuladora_Monografia_nasa_airfoil_ml_distilled_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`291d57c13225b3bbb84c0674...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL`
- **Parámetros Calibrados:** `4` | **Variables Activas:** `U_inf, alpha, c, delta_star, f`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  SSPL [dB] = -0.113015*U_inf/(delta_star*f) - 0.124101*alpha*(-0.0429697*alpha - log(c*f/U_inf))**2 + (0.0174533*alpha - 11.6103)**2 - log(c*f/U_inf)**2
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (4 parám.)** | **`0.7188`** | **`3.2453`** | **`2.4813`** | `-1.9051` |
| Gradient Boosting (`GBM`) | `0.8650` | `2.2487` | `1.7691` | `-1.3338` |
| Random Forest (`RF`) | `0.8322` | `2.5068` | `1.9369` | `-1.5597` |
| Red Neuronal (`MLP`) | `0.5780` | `3.9754` | `3.2832` | `-3.2036` |
| Regresión Lineal (`Ridge`) | `0.7153` | `3.2655` | `2.5612` | `0.635` |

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
