# Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)

- **Português (Brasil):** *Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)*
- **English:** *Combined-Cycle Power Plant — Net Hourly Electrical Output (UCI 294)*
- **Origen de los datos:** `Planta real (UCI 294)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_combined_cycle_plant_es.pdf`)](./Formuladora_Monografia_combined_cycle_plant_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_combined_cycle_plant_pt_BR.pdf`)](./Formuladora_Monografia_combined_cycle_plant_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_combined_cycle_plant_en.pdf`)](./Formuladora_Monografia_combined_cycle_plant_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`7d2731df812c3ed252751db2...`)

## Síntesis Física y Contraste Simétrico (`sealed_id_test — interpolación validada (retención activa fuera de rango)`)

- **Dictamen:** `SOLO INTERPOLACIÓN (Guarda Activa)`
- **Parámetros Calibrados:** `4` | **Variables Activas:** `AP, AT, RH, V`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  PE [MW] = -494.332*(9.73653e-7*AP**2 - 1.06817)**2 + 494.332*(1.14224e-11*AP**2*(AT + 273.15)**2 - 1.02708)**2 + 144325.0/(AT + 273.15) - 13507.5*(0.00342513*AT + 0.01*RH + 0.0204415*V + 0.935573)/AP
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (4 parám.)** | **`0.9275`** | **`4.2764`** | **`3.3846`** | `0.1128` |
| Gradient Boosting (`GBM`) | `0.9567` | `3.3037` | `2.4107` | `0.035` |
| Random Forest (`RF`) | `0.9556` | `3.3459` | `2.4213` | `0.003529` |
| Red Neuronal (`MLP`) | `0.9388` | `3.9282` | `2.9928` | `0.09243` |
| Regresión Lineal (`Ridge`) | `0.9227` | `4.4156` | `3.5104` | `0.09079` |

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
