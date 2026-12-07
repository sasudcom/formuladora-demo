# Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)

- **Português (Brasil):** *Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)*
- **English:** *Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)*
- **Origen de los datos:** `Ensayos de laboratorio (UCI 165)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_concrete_strength_uci165_es.pdf`)](./Formuladora_Monografia_concrete_strength_uci165_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_concrete_strength_uci165_pt_BR.pdf`)](./Formuladora_Monografia_concrete_strength_uci165_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_concrete_strength_uci165_en.pdf`)](./Formuladora_Monografia_concrete_strength_uci165_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`07636db6bfcdbf6e5728422d...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `CORRELACIÓN TENDENCIAL`
- **Parámetros Calibrados:** `5` | **Variables Activas:** `Age, Cement, Fly_Ash, Slag, Water`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Strength [MPa] = 244.418*((Cement + 0.576753*Fly_Ash + 0.745783*Slag)/(Cement + 0.576753*Fly_Ash + 0.745783*Slag + Water))**3.4637*exp(-2.37469*(1/Age)**0.5)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (5 parám.)** | **`0.4975`** | **`10.7775`** | **`9.2666`** | `1.9568` |
| Gradient Boosting (`GBM`) | `0.5513` | `10.1845` | `9.0371` | `4.7784` |
| Random Forest (`RF`) | `0.4075` | `11.7029` | `10.3172` | `7.9207` |
| Red Neuronal (`MLP`) | `0.5269` | `10.4574` | `8.1376` | `0.1207` |
| Regresión Lineal (`Ridge`) | `0.0538` | `14.7893` | `12.0703` | `-2.7991` |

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
