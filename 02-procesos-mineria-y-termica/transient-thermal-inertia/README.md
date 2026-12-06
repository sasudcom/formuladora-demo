# Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica

- **Português (Brasil):** *Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica*
- **English:** *Thermal Systems — Transient Thermal Energy Accumulation with Dynamic Inertia*
- **Origen de los datos:** `Benchmark dinámico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_transient_thermal_inertia_es.pdf`)](./Formuladora_Monografia_transient_thermal_inertia_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_transient_thermal_inertia_pt_BR.pdf`)](./Formuladora_Monografia_transient_thermal_inertia_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_transient_thermal_inertia_en.pdf`)](./Formuladora_Monografia_transient_thermal_inertia_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`d2a69325204168a5c656be0a...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `2` | **Variables Activas:** `x1, x2, x2_lpf, x3`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  y [K] = x1 + x2_lpf*(0.00012474*x1*x3/x2 + 0.997874)/x3
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (2 parám.)** | **`1.0000`** | **`0.1757`** | **`0.1468`** | `0.05024` |
| Gradient Boosting (`GBM`) | `0.2261` | `22.5850` | `17.6167` | `17.6167` |
| Random Forest (`RF`) | `0.2019` | `22.9347` | `18.1473` | `18.1473` |
| Red Neuronal (`MLP`) | `0.9186` | `7.3263` | `6.1161` | `2.8350` |
| Regresión Lineal (`Ridge`) | `0.9998` | `0.3491` | `0.2684` | `0.1102` |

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
