# Simulación CAE / Elementos Finitos — Momento Flector Radial en Zapata Eólica Circular

- **Português (Brasil):** *Simulação CAE / Elementos Finitos — Momento Fletor Radial em Sapata Eólica Circular*
- **English:** *CAE / 3D Finite Element Simulation — Circular Wind Foundation Radial Bending Moment*
- **Origen de los datos:** `Simulación 3D FEM (6,224 casos)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf`)](./Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf`)](./Formuladora_Monografia_fem_wind_foundation_mrc_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf`)](./Formuladora_Monografia_fem_wind_foundation_mrc_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`d79d6a20c00b2e6d1a9969a3...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `6` | **Variables Activas:** `Dbot, Esoil, H1, N, ecc`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Mr_c [MN*m/m] = 3.75321e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.0921548*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N) - 0.142072*(2.62911e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.064554*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N))*((2.62911e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.064554*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N))*log(0.05*Dbot) + log(0.833333*H1))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (6 parám.)** | **`0.9874`** | **`0.3144`** | **`0.2028`** | `0.04663` |
| Gradient Boosting (`GBM`) | `0.8073` | `1.2286` | `0.9641` | `0.931` |
| Random Forest (`RF`) | `0.7418` | `1.4220` | `1.1293` | `1.1252` |
| Red Neuronal (`MLP`) | `0.9118` | `0.8311` | `0.6249` | `0.3464` |
| Regresión Lineal (`Ridge`) | `0.5828` | `1.8077` | `1.5228` | `0.2394` |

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
