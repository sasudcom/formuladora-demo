# Compresores Reciprocantes Multi-Refrigerante (ETH Zürich) — Eficiencia Volumétrica de Flota (18 configuraciones)

- **Português (Brasil):** *Compressores Alternativos Multirrefrigerante (ETH Zürich) — Eficiência Volumétrica de Frota (18 configurações)*
- **English:** *Multi-Refrigerant Reciprocating Compressors (ETH Zürich) — Fleet Volumetric Efficiency Law (18 units)*
- **Origen de los datos:** `Banco experimental real (ETH Zürich, 18 compresores)`
- **Partición de flota sin fugas:** `15` unidades de desarrollo + `3` unidades completamente inéditas reservadas para puesta en servicio y evaluación ciega

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas de Flota y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Flota_r5_eth_exp_compressors_es.pdf`)](./Formuladora_Flota_r5_eth_exp_compressors_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Flota_r5_eth_exp_compressors_pt_BR.pdf`)](./Formuladora_Flota_r5_eth_exp_compressors_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Flota_r5_eth_exp_compressors_en.pdf`)](./Formuladora_Flota_r5_eth_exp_compressors_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_fleet_dossier.json`](./formuladora_fleet_dossier.json) (`d90cb3bd006fdd8909a80b44...`)

## Síntesis Física y Contraste Simétrico en Unidades Nuevas Selladas

- **Dictamen:** `VALIDADO`
- **Estructura de Parámetros:** `3` constantes universales de clase (congeladas) + `1` parámetro específico por unidad (fracción de volumen muerto por unidad ($c_{\mathrm{cl},m}$))
- **Variables Activas:** `p_suc, p_dis, T_suc` | **Unidad de Salida:** `1`
- **Constantes Universales de Clase (congeladas, SI):** `c0 = 0.960222`, `c_T = -0.306612`, `k_leak = 5.0249e-08 [m*kg^-1*s^2]`
- **Parámetro Calibrable por Unidad:** `c_cl` (banda observada de flota `[0.02377, 0.03786]`, banda de puesta en servicio `[0.01794, 0.06046]`)
- **Ley Canónica Simbólica (SI):**
  ```text
  eta_vol = c0*(-c_cl*(p_dis/p_suc - 1.0) + 1.0) - c_T*(T_suc/ref_T_suc - 1.0) - k_leak*(p_dis - p_suc)
  ```

| Estimador (Evaluación Ciega Combinada en Unidades Nuevas — Mismas Filas) | $R^2$ Ciego | RMSE (1) | MAE (1) | Sesgo Medio (1) |
| :--- | :---: | :---: | :---: | :---: |
| **Ley Canónica de Flota (3 clase + 1/unidad)** | **`0.9484`** | **`0.02033`** | **`0.01518`** | `-0.007262` |
| Ley Física Homogénea (sin calibración por unidad) | `0.8934` | `0.02922` | `0.02242` | `-0.02015` |
| Gradient Boosting (`GBM`, desarrollo + puesta en servicio) | `0.8003` | `0.03998` | `0.02772` | `-0.001291` |
| Gradient Boosting (`GBM`, solo desarrollo) | `0.7712` | `0.04279` | `0.03416` | `+0.003783` |
| Random Forest (`RF`) | `0.7391` | `0.0457` | `0.03113` | `+0.004826` |
| Red Neuronal (`MLP`) | `0.7692` | `0.04298` | `0.03317` | `-0.007672` |
| Regresión Lineal (`Ridge`) | `0.5840` | `0.05771` | `0.04482` | `-0.02454` |

## Diagnóstico Gráfico de Flota (Paridad, Parámetros por Unidad, Contraste vs. ML y Salud 2D)

![Diagnóstico de flota](./assets/diagnostico.png)
*Nota: el recuadro del panel (1a) reporta la mediana del $R^2$ calculado por unidad individual; la tabla superior y el panel (2a) contrastan el $R^2$ y el RMSE globales sobre el conjunto combinado de unidades inéditas bajo exactamente las mismas filas para todos los estimadores.*

## Módulos Ejecutables por Tecnología

| Directorio | Tecnología | Entorno / Contenido |
| :--- | :--- | :--- |
| [**`plc-iec61131/`**](./plc-iec61131/) | PLC / Automatización (`IEC 61131-3 .st`) | Bloque parametrizable por unidad para CODESYS 3.5, TwinCAT 3 y Studio 5000 *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`c99/`**](./c99/) | ISO C99 (`*.h`) | Cabecera parametrizable por unidad, cero `malloc` y vigilancia residual continua *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`fmu/`**](./fmu/) | Co-Simulación `FMI 2.0` (`*.fmu`) | Parámetros universales fijos y parámetros ajustables por unidad (`sources/` + `win64`) *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`matlab-mex/`**](./matlab-mex/) | MATLAB / Simulink (`mex_*.c` + `*.m`) | Pasarela vectorial C-MEX parametrizada por activo y autocomprobación *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`python/`**](./python/) | Python y puente nativo `ctypes/` | Módulo autónomo + librería compartida C99/DLL *(incluye `README` en `es`, `pt-BR`, `en`)* |
| [**`excel-vba/`**](./excel-vba/) | Hojas de Cálculo (`LAMBDA` + `*.bas`) | Fórmulas Excel 365 (`;` y `,`) y módulo VBA parametrizado por máquina *(incluye `README` en `es`, `pt-BR`, `en`)* |
