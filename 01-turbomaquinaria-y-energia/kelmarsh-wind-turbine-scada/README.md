# Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas

- **Português (Brasil):** *Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas*
- **English:** *Senvion MM92 Wind Turbine (Kelmarsh Wind Farm) — Cross-Turbine IEC 61400-12-1 Power Curve*
- **Origen de los datos:** `SCADA abierto (Kelmarsh)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_kelmarsh_wind_scada_es.pdf`)](./Formuladora_Monografia_kelmarsh_wind_scada_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_kelmarsh_wind_scada_pt_BR.pdf`)](./Formuladora_Monografia_kelmarsh_wind_scada_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_kelmarsh_wind_scada_en.pdf`)](./Formuladora_Monografia_kelmarsh_wind_scada_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`ccc113ab043311e77d404a92...`)

## Síntesis Física y Contraste Simétrico (`test_id — interpolación validada (retención activa fuera de rango)`)

- **Dictamen:** `SOLO INTERPOLACIÓN (Guarda Activa)`
- **Parámetros Calibrados:** `4` | **Variables Activas:** `T_amb, v_wind`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  P_act [kW] = 15.1112*v_wind**2*(0.162193*v_wind - 0.400768)/(0.162193*v_wind*(0.00352423*T_amb + 0.350031) + 0.314149)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (4 parám.)** | **`0.9731`** | **`73.3918`** | **`54.4817`** | `-4.1529` |
| Gradient Boosting (`GBM`) | `0.9754` | `70.1375` | `51.9457` | `-4.9585` |
| Random Forest (`RF`) | `0.9737` | `72.5441` | `53.5300` | `-3.8166` |
| Red Neuronal (`MLP`) | `0.9750` | `70.6925` | `53.1577` | `-12.0591` |
| Regresión Lineal (`Ridge`) | `0.9526` | `97.3436` | `78.3066` | `-3.1486` |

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
