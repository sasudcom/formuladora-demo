# Parque Eólico Penmanshiel (Escocia) — Aerogeneradores Senvion MM82 de 2.05 MW en Envolvente Completa (14 unidades)

- **Português (Brasil):** *Parque Eólico Penmanshiel (Escócia) — Aerogeradores Senvion MM82 de 2,05 MW em Envelope Completo (14 unidades)*
- **English:** *Penmanshiel Wind Farm (Scotland) — 2.05 MW Senvion MM82 Full-Envelope Fleet Law (14 turbines)*
- **Origen de los datos:** `SCADA real abierto (Penmanshiel, 14 turbinas, 3.5–22 m/s)`
- **Partición de flota sin fugas:** `10` unidades de desarrollo + `4` unidades completamente inéditas reservadas para puesta en servicio y evaluación ciega

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas de Flota y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Flota_r4_penmanshiel_full_es.pdf`)](./Formuladora_Flota_r4_penmanshiel_full_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Flota_r4_penmanshiel_full_pt_BR.pdf`)](./Formuladora_Flota_r4_penmanshiel_full_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Flota_r4_penmanshiel_full_en.pdf`)](./Formuladora_Flota_r4_penmanshiel_full_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_fleet_dossier.json`](./formuladora_fleet_dossier.json) (`9b7de9bf9da3b5c91c96a906...`)

## Síntesis Física y Contraste Simétrico en Unidades Nuevas Selladas

- **Dictamen:** `VALIDADO`
- **Estructura de Parámetros:** `3` constantes universales de clase (congeladas) + `1` parámetro específico por unidad (parámetro aerodinámico específico por turbina ($c_{2,m}$))
- **Variables Activas:** `v_wind, T_amb` | **Unidad de Salida:** `kW`
- **Constantes Universales de Clase (congeladas, SI):** `c_1 = -0.999541`, `c_3 = 0.052769`, `c_4 = 0.753075`
- **Parámetro Calibrable por Unidad:** `c_2` (banda observada de flota `[-0.4933, -0.4575]`, banda de puesta en servicio `[-0.5232, -0.4319]`)
- **Ley Canónica Simbólica (SI):**
  ```text
  P_act = P_rated*(c_1 + exp((c_3 + R_rotor**2*c_4*rho_std*v_wind**3/P_rated)/(c_2 - log(T_amb/T_std))))**2
  ```

| Estimador (Evaluación Ciega Combinada en Unidades Nuevas — Mismas Filas) | $R^2$ Ciego | RMSE (kW) | MAE (kW) | Sesgo Medio (kW) |
| :--- | :---: | :---: | :---: | :---: |
| **Ley Canónica de Flota (3 clase + 1/unidad)** | **`0.9921`** | **`58.69`** | **`43.86`** | `-4.17` |
| Ley Física Homogénea (sin calibración por unidad) | `0.9916` | `60.72` | `45.5` | `+12.72` |
| Gradient Boosting (`GBM`, desarrollo + puesta en servicio) | `0.9969` | `36.54` | `23.38` | `-0.01611` |
| Gradient Boosting (`GBM`, solo desarrollo) | `0.9968` | `37.14` | `23.63` | `+5.947` |
| Random Forest (`RF`) | `0.9966` | `38.38` | `24.33` | `+5.666` |
| Red Neuronal (`MLP`) | `0.9949` | `46.98` | `33.06` | `+11.32` |
| Regresión Lineal (`Ridge`) | `0.9486` | `149.7` | `112` | `+10.4` |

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
| [**`seguimiento-salud/`**](./seguimiento-salud/) | Seguimiento Evolutivo (`PDF` + `PNG`) | Evolución cronológica en 12 meses reales de la turbina ciega `WT13` (`es`, `pt-BR`, `en`) |
