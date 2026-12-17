# Bombas de Calor Aire-Agua R290 (OpenEnergyMonitor UK) — Demanda Eléctrica de Flota (15 unidades)

- **Português (Brasil):** *Bombas de Calor Ar-Água R290 (OpenEnergyMonitor UK) — Demanda Elétrica de Frota (15 unidades)*
- **English:** *R290 Air-to-Water Heat Pumps (OpenEnergyMonitor UK) — Fleet Electrical Power Law (15 units)*
- **Origen de los datos:** `SCADA real de campo (OpenEnergyMonitor UK, 15 bombas de calor)`
- **Partición de flota sin fugas:** `11` unidades de desarrollo + `4` unidades completamente inéditas reservadas para puesta en servicio y evaluación ciega

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas de Flota y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Flota_r1_heatpump_arotherm_es.pdf`)](./Formuladora_Flota_r1_heatpump_arotherm_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Flota_r1_heatpump_arotherm_pt_BR.pdf`)](./Formuladora_Flota_r1_heatpump_arotherm_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Flota_r1_heatpump_arotherm_en.pdf`)](./Formuladora_Flota_r1_heatpump_arotherm_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_fleet_dossier.json`](./formuladora_fleet_dossier.json) (`36bd1194638bcea389ef70a3...`)

## Síntesis Física y Contraste Simétrico en Unidades Nuevas Selladas

- **Dictamen:** `VALIDADO`
- **Estructura de Parámetros:** `3` constantes universales de clase (congeladas) + `1` parámetro específico por unidad (factor de trabajo específico de compresión por unidad ($c_{\mathrm{comp},m}$))
- **Variables Activas:** `Q_heat, T_flow, T_outside, P_nom` | **Unidad de Salida:** `W`
- **Constantes Universales de Clase (congeladas, SI):** `c_aux = 0.020335`, `c_plr = 0.0742854`, `gamma = 5`
- **Parámetro Calibrable por Unidad:** `c_comp` (banda observada de flota `[0.231, 0.4004]`, banda de puesta en servicio `[0.1835, 0.4004]`)
- **Ley Canónica Simbólica (SI):**
  ```text
  P_elec = P_nom*c_aux + Q_heat*c_comp*((T_flow/T_outside)**gamma - 1.0) + Q_heat**2*c_plr/P_nom
  ```

| Estimador (Evaluación Ciega Combinada en Unidades Nuevas — Mismas Filas) | $R^2$ Ciego | RMSE (W) | MAE (W) | Sesgo Medio (W) |
| :--- | :---: | :---: | :---: | :---: |
| **Ley Canónica de Flota (3 clase + 1/unidad)** | **`0.9611`** | **`71.06`** | **`53.25`** | `-20.35` |
| Ley Física Homogénea (sin calibración por unidad) | `0.9145` | `105.4` | `77.08` | `+56.31` |
| Gradient Boosting (`GBM`, desarrollo + puesta en servicio) | `0.9109` | `107.6` | `62.1` | `-24.17` |
| Gradient Boosting (`GBM`, solo desarrollo) | `0.8772` | `126.3` | `71.85` | `+59.45` |
| Random Forest (`RF`) | `0.8745` | `127.7` | `73.1` | `+64.12` |
| Red Neuronal (`MLP`) | `0.9218` | `100.8` | `71.18` | `+70.14` |
| Regresión Lineal (`Ridge`) | `0.8041` | `159.6` | `103` | `+80.17` |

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
