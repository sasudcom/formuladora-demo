# Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR

- **Português (Brasil):** *Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR*
- **English:** *Chemical Processing — Continuous CSTR Molar Production Rate*
- **Origen de los datos:** `Benchmark físico sintético`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_chemical_reactor_cstr_es.pdf`)](./Formuladora_Monografia_chemical_reactor_cstr_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_chemical_reactor_cstr_pt_BR.pdf`)](./Formuladora_Monografia_chemical_reactor_cstr_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_chemical_reactor_cstr_en.pdf`)](./Formuladora_Monografia_chemical_reactor_cstr_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`875825512a55093ef1716d8b...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `VALIDADO`
- **Parámetros Calibrados:** `3` | **Variables Activas:** `C_A0, F_feed, T_react, V_liq`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  r_prod [mol/s] = 1.66667e-5*C_A0*F_feed*(0.00281754*T_react + (0.34501 - 0.00281754*T_react)*(0.00281754*T_react - 0.117434*sqrt(F_feed/V_liq)/(0.00281754*T_react + 0.522343) + 7.93851e-6*(T_react + 273.15)**2 + 0.76961) + 0.560851)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (3 parám.)** | **`0.9997`** | **`0.002929`** | **`0.002199`** | `-0.000233` |
| Gradient Boosting (`GBM`) | `0.9957` | `0.01188` | `0.008175` | `0.000821` |
| Random Forest (`RF`) | `0.9886` | `0.01929` | `0.0129` | `0.002894` |
| Red Neuronal (`MLP`) | `0.9968` | `0.01029` | `0.008104` | `-0.001744` |
| Regresión Lineal (`Ridge`) | `0.9217` | `0.05045` | `0.03921` | `0.006654` |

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
