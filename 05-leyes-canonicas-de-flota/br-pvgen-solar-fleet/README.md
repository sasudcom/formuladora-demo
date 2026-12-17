# Plantas Solares Fotovoltaicas con Seguidor en Brasil (BR-PVGen) — Potencia AC de Flota (16 centrales)

- **Português (Brasil):** *Usinas Solares Fotovoltaicas com Seguidor no Brasil (BR-PVGen) — Potência AC de Frota (16 usinas)*
- **English:** *Utility-Scale Tracking Solar PV Plants in Brazil (BR-PVGen) — Fleet AC Power Law (16 plants)*
- **Origen de los datos:** `Telemetría real de planta (BR-PVGen Brasil, 16 centrales FV)`
- **Partición de flota sin fugas:** `12` unidades de desarrollo + `4` unidades completamente inéditas reservadas para puesta en servicio y evaluación ciega

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas de Flota y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Flota_r2_br_pvgen_solar_es.pdf`)](./Formuladora_Flota_r2_br_pvgen_solar_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Flota_r2_br_pvgen_solar_pt_BR.pdf`)](./Formuladora_Flota_r2_br_pvgen_solar_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Flota_r2_br_pvgen_solar_en.pdf`)](./Formuladora_Flota_r2_br_pvgen_solar_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_fleet_dossier.json`](./formuladora_fleet_dossier.json) (`adeacec2bed076e106e05090...`)

## Síntesis Física y Contraste Simétrico en Unidades Nuevas Selladas

- **Dictamen:** `VALIDADO`
- **Estructura de Parámetros:** `3` constantes universales de clase (congeladas) · **ley homogénea validada** (`0` parámetros específicos por unidad)
- **Variables Activas:** `G_poa, A_array, P_nom` | **Unidad de Salida:** `W`
- **Constantes Universales de Clase (congeladas, SI):** `c_rs = 0.195373`, `eta_eff = 0.210309`, `k_clip = 8.97803`
- **Ley Canónica Simbólica (SI):**
  ```text
  P_ac = A_array*G_poa*eta_eff/((G_poa*c_rs/ref_G_poa + 1)*((A_array*G_poa*eta_eff/(P_nom*(G_poa*c_rs/ref_G_poa + 1)))**k_clip + 1)**(1/k_clip))
  ```

| Estimador (Evaluación Ciega Combinada en Unidades Nuevas — Mismas Filas) | $R^2$ Ciego | RMSE (W) | MAE (W) | Sesgo Medio (W) |
| :--- | :---: | :---: | :---: | :---: |
| **Ley Canónica de Flota (3 clase + 0/unidad)** | **`0.9208`** | **`3.476e+05`** | **`2.117e+05`** | `+3.175e+04` |
| Gradient Boosting (`GBM`, desarrollo + puesta en servicio) | `0.8974` | `3.958e+05` | `2.629e+05` | `+1.375e+05` |
| Gradient Boosting (`GBM`, solo desarrollo) | `0.9185` | `3.527e+05` | `2.2e+05` | `-2020` |
| Random Forest (`RF`) | `0.9127` | `3.65e+05` | `2.298e+05` | `+939.4` |
| Red Neuronal (`MLP`) | `0.8850` | `4.189e+05` | `2.737e+05` | `+2.017e+04` |
| Regresión Lineal (`Ridge`) | `0.9082` | `3.743e+05` | `2.462e+05` | `+7.342e+04` |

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
