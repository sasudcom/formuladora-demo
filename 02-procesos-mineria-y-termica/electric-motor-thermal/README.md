# Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada

- **Português (Brasil):** *Máquinas Elétricas — Temperatura Estacionária de Enrolamentos sob Convecção Forçada*
- **English:** *Electrical Machines — Steady-State Winding Temperature Under Forced Convection*
- **Origen de los datos:** `Benchmark físico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_electric_motor_thermal_es.pdf`)](./Formuladora_Monografia_electric_motor_thermal_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_electric_motor_thermal_pt_BR.pdf`)](./Formuladora_Monografia_electric_motor_thermal_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_electric_motor_thermal_en.pdf`)](./Formuladora_Monografia_electric_motor_thermal_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`640dfd35b024595149033adc...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `5` | **Variables Activas:** `G_base, G_forced, I, P_other, R_amb, T_amb, alpha_R, v_air, v_rated`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  T_w [K] = T_amb + (I**2*R_amb + 0.989092*P_other)*(2.23884*I**2*R_amb*alpha_R/(1.1033*G_base + 1.11207*G_forced*(v_air/v_rated)**0.714331) + 1)/(1.1033*G_base + 1.11207*G_forced*(v_air/v_rated)**0.714331)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (5 parám.)** | **`0.9995`** | **`0.7376`** | **`0.5287`** | `-0.07192` |
| Gradient Boosting (`GBM`) | `0.8980` | `10.9153` | `7.0285` | `1.9399` |
| Random Forest (`RF`) | `0.8661` | `12.5052` | `8.3970` | `0.8859` |
| Red Neuronal (`MLP`) | `0.9565` | `7.1268` | `5.1536` | `-0.6529` |
| Regresión Lineal (`Ridge`) | `0.8648` | `12.5694` | `9.1338` | `2.2470` |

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
