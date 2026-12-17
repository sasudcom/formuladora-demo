**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Formuladora SASUD

**Formuladora** es un motor de ingeniería físico-matemática desarrollado por **SASUD (Sistemas Avanzados de Sudameira)** que convierte datos experimentales, registros operacionales de planta (SCADA) o campañas de simulación numérica (FEM/CFD) en **leyes matemáticas cerradas, dimensionalmente consistentes y listas para ejecutarse de forma determinista en producción** — tanto para **equipos individuales y subrogados CAE** como para **flotas completas de activos industriales**.

A partir de tablas de mediciones y las unidades físicas de cada variable, Formuladora:
1. **Encuentra ecuaciones analíticas explícitas** con cierre dimensional exacto en el Sistema Internacional ($\mathbb{Q}^7$), descartando señales irrelevantes y cuantificando la incertidumbre (IC 95 %) de cada constante física.
2. **Modela flotas completas con una sola ley canónica:** cuando una organización opera decenas de máquinas de la misma familia (compresores, bombas de calor, centrales solares, aerogeneradores), en lugar de generar fórmulas distintas e incompatibles por equipo, Formuladora separa **constantes universales de la clase** (congeladas para toda la flota) de **un puñado mínimo de parámetros físicos específicos por unidad** (volumen muerto, factor de compresión, rendimiento aerodinámico o resistencia térmica) que se calibran rápidamente en equipos nuevos y permiten comparar salud y degradación entre unidades en una base física común.
3. **Audita cada ecuación estrictamente fuera de muestra** (interpolación, extrapolación y unidades nuevas nunca vistas durante el entrenamiento) bajo simetría exacta frente a modelos clásicos de *Machine Learning* (`Gradient Boosting`, `Random Forest`, redes neuronales `MLP` y regresión `Ridge`), verificando derivadas parciales simbólicas, colinealidad (`VIF`) y continuidad en la envolvente operativa.
4. **Entrega una monografía de cálculo auditable (`PDF` trilingüe) y código fuente determinista sin dependencias** — o **bloquea preventivamente toda emisión de código** cuando las mediciones disponibles no sostienen una ley físicamente válida.

> **Alcance de este repositorio:** vitrina pública de los paquetes reales generados automáticamente sobre **23 casos de estudio abiertos**: **19 casos individuales y subrogados 3D FEM acoplados** + **4 flotas completas de hardware real medido en planta o laboratorio** (en total **13 conjuntos de mediciones reales**, **2 campañas de simulación 3D por elementos finitos** con `5` formulaciones acopladas y **8 benchmarks físicos/dinámicos sintéticos de control**). Aquí se publican únicamente los entregables resultantes; el motor interno y la capa de integración de servicio no forman parte de este repositorio.

![Vista previa real de monografía generada (páginas 1 y 2 — subrogado 3D FEM)](./assets/preview_monografia_es.png)
*Páginas 1 y 2 reales de la [monografía del subrogado 3D de elementos finitos para cimentación eólica](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf).*

---

## ¿Por qué una fórmula física explícita cuando ya existe Machine Learning?

Los modelos de caja negra como `Gradient Boosting` o las redes neuronales interpolan bien dentro del histórico, pero presentan cuatro cuellos de botella críticos en ingeniería industrial, automatización embebida y simulación numérica:

1. **Extrapolación física más allá del histórico observado:** Los ensambles de árboles son funciones escalonadas que se aplanan fuera de los límites vistos y las redes neuronales suelen divergir. Cuando una ecuación compacta captura el acoplamiento gobernante con unidades cerradas, preserva la escala física en regímenes inéditos:
   - **Simulación 3D FEM** — [*Cimentación circular eólica (`Mr_c`)*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **`4` parámetros** alcanzan **$R^2 = 0.9251$** extrapolando hacia cargas axiales mayores ($N \ge 4400\text{ kN}$) frente a **`0.8073`** de `Gradient Boosting`.
   - **SCADA real de planta (15,039 h)** — [*Turbina de gas industrial*](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/): **`4` parámetros** alcanzan **$R^2 = 0.9936$** en horizonte futuro frente a **`0.9832`** de `Gradient Boosting`.
   - **Benchmarks físicos y dinámicos** — [*Bombas centrífugas*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) (**`6` parám.**, **$R^2 = 0.9988$** vs `0.6663`), [*intercambiador con tiempo muerto $\tau_d = 60\text{ s}$*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) (**`2` parám.**, **$R^2 = 0.9916$** vs `0.4390`) e [*inercia térmica transitoria*](./02-procesos-mineria-y-termica/transient-thermal-inertia/) (**`2` parám.**, **$R^2 = 1.0000$** vs `0.2261`).
2. **Inspeccionabilidad matemática directa:** La ecuación completa cabe en un renglón; el ingeniero verifica el signo de cada derivada parcial $\partial y / \partial x_i$, los intervalos de confianza y la ausencia de singularidades antes de desplegarla en planta o en un solver.
3. **Ejecución determinista sin dependencias ni memoria dinámica:** Desplegar Python u ONNX dentro de un barrido PLC de `10 ms` o en el bucle interno de un solver estructural suele ser inviable. Cada ley validada se entrega lista en **ISO C99 (`< 2 KB` en su variante `_lean.h`, cero `malloc`)**, **IEC 61131-3 (`.st`)**, **`FMI 2.0` (`.fmu`)**, **`MATLAB MEX`**, **`Python`** y **`Excel LAMBDA` / `VBA`**.
4. **Transparencia sobre límites y abstención preventiva:** Una fórmula cerrada no gana en todos los problemas, y cada memoria expone el compromiso sin maquillaje:
   - Donde una expresión compacta cede una fracción de ajuste a cambio de simplicidad analítica — como en la [*bancada física ZeMA*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) ($R^2 = 0.9795$ vs `0.9972` de `GBM`) o el [*parque eólico Penmanshiel*](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) ($R^2 = 0.9921$ vs `0.9969`) — ambas métricas se muestran lado a lado.
   - Donde la ecuación solo es fiable dentro de la envolvente medida ([*Kelmarsh individual*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) y [*ciclo combinado UCI 294*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/)), queda etiquetada `SOLO INTERPOLACIÓN` y el código retiene automáticamente la salida ante excursiones fuera de rango.
   - Donde faltan variables gobernantes ([*$\mathrm{NO}_x$ en turbina de gas*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/)) o falla la escala lineal bajo extrapolación severa ([*presión acústica NASA en pascales*](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/)), el dictamen es `NO VALIDADO` y **se bloquea toda emisión de código ejecutable**.

![Contraste simétrico fuera de muestra en extrapolación 3D FEM](./assets/hero_extrapolacion_es.png)
*Panel diagnóstico del caso 3D FEM (`Mr_c`): paridad fuera de muestra (1a), residuos (1b), comparación simétrica de RMSE en extrapolación frente a `GBM`/`RF`/`MLP`/`Ridge` (2a) y sensibilidad univariada (2b).*

---

## Leyes Canónicas de Flota: Una Sola Física para Toda la Familia de Equipos

En operación industrial real una planta rara vez opera un único equipo aislado, sino **flotas completas** de bombas, compresores, aerogeneradores, centrales solares o sistemas térmicos. Ajustar una ecuación independiente por unidad produce fórmulas distintas que impiden comparar salud entre activos; entrenar un modelo global único oculta el desgaste individual de cada máquina.

El modo de **Flotas** de Formuladora resuelve este problema identificando una **ley canónica común** con dos niveles explícitos:
- **Constantes universales de clase (congeladas):** describen la física compartida por toda la familia de equipos.
- **Parámetros físicos por unidad (calibrables):** un conjunto mínimo (o cero, cuando la flota es físicamente homogénea) de coeficientes interpretables que se calibran rápidamente en equipos nuevos sin reentrenar la ley, permiten distinguir deriva paramétrica (desgaste/ensuciamiento) frente a anomalía estructural (falla mecánica o de sensor), y habilitan el seguimiento evolutivo de cada activo a lo largo del tiempo.

Resultados sobre **4 flotas completas de hardware real** evaluadas ciegamente en unidades completamente inéditas:
- **Bombas de calor aire-agua R290 (15 unidades reales, Reino Unido):** [`arotherm-heatpumps-fleet`](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/) — `3` constantes de clase + `1` parámetro físico por unidad alcanzan **$R^2 = 0.9611$ (`RMSE = 71.1 W`)** en 4 unidades nuevas frente a **`0.9145` (`105.4 W`)** de la ley homogénea y **`0.9109` (`107.6 W`)** de `Gradient Boosting` entrenado con los mismos datos de puesta en servicio.
- **Compresores reciprocantes multi-refrigerante (18 unidades reales, ETH Zürich):** [`eth-compressors-fleet`](./05-leyes-canonicas-de-flota/eth-compressors-fleet/) — `3` constantes de clase + `1` parámetro de volumen muerto por compresor alcanzan **$R^2 = 0.9484$ (`RMSE = 0.0203`)** en compresores inéditos frente a **`0.8934`** de la ley homogénea y **`0.8003` (`0.0400`)** de `Gradient Boosting` (la mitad de error).
- **Plantas solares fotovoltaicas con seguidor (16 centrales reales, Brasil):** [`br-pvgen-solar-fleet`](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/) — confirma automáticamente que la flota es físicamente homogénea (`3` constantes de clase, `0` parámetros por planta) y logra **$R^2 = 0.9208$** en 4 centrales nuevas frente a **`0.8974`** de `Gradient Boosting` con calibración local.
- **Parque eólico Penmanshiel (14 aerogeneradores reales de 2.05 MW, Escocia):** [`penmanshiel-wind-fleet`](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) — cubre la envolvente completa (`3.5–22 m/s`, incluida saturación nominal) con **$R^2 = 0.9921$ (`58.7 kW`)** en 4 turbinas inéditas e incluye el [reporte real de seguimiento operativo en 12 meses](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/seguimiento-salud/) de la turbina ciega `WT13`.

![Diagnóstico de flota en 15 bombas de calor R290 reales](./assets/hero_flota_es.png)
*Panel real de la flota de [15 bombas de calor aire-agua R290](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/): paridad en desarrollo y unidades selladas con mediana de $R^2$ por unidad (1a), parámetro característico por unidad con IC 95 % y bandas operativas (1b), contraste simétrico de RMSE global en unidades inéditas frente a ley homogénea y ML (2a) y mapa bidimensional de salud de flota (2b).*

---

## Jerarquía de Directorios por Corrida y Transparencia de Binarios (OT / Ciberseguridad)

En cada estudio validado el primer nivel contiene únicamente el resumen del caso, las monografías `PDF` trilingües y el expediente auditable `JSON`, agrupando cada tecnología en su propio subdirectorio (con `README.md` renderizado automáticamente en GitHub):

```text
<caso>/
├── README.md                                  # Síntesis, contraste vs ML y panel diagnóstico inline
├── Formuladora_Monografia_<caso>_es.pdf       # Primer nivel: monografías PDF (o Formuladora_Flota_*.pdf)
├── Formuladora_Monografia_<caso>_pt_BR.pdf
├── Formuladora_Monografia_<caso>_en.pdf
├── formuladora_dossier.json                   # Manifiesto auditable + vectores IEEE-754 + SHA-256
├── plc-iec61131/                              # Texto Estructurado .st (CODESYS / TwinCAT / Studio 5000)
├── c99/                                       # Cabeceras ISO C99 (*.h y *_lean.h)
├── fmu/                                       # Co-simulación FMI 2.0 (*.fmu con sources/ y win64)
├── matlab-mex/                                # Pasarela vectorial C-MEX (mex_*.c) y script *.m
├── python/                                    # Módulo autónomo *.py + subcarpeta nativa ctypes/
└── excel-vba/                                 # Fórmulas Excel 365 LAMBDA (; y ,) + módulo *.bas
```

> **Nota para revisión de Ciberseguridad y Automatización Industrial (OT):** todo binario precompilado para Windows (`python/ctypes/*_ctypes.dll` y `binaries/win64/*.dll` dentro de `fmu/*.fmu`) incluye a su lado el código fuente ISO C99 completo y sin dependencias externas (`*_ctypes.c`, `c99/*.h` y `sources/fmu_model.c` dentro del `.fmu`), enlazado a la misma huella `SHA-256` del expediente `JSON`. En Linux (`x86_64`/`ARM64`) o entornos restringidos, cualquier `.dll` puede eliminarse y recompilarse localmente desde el `.c` fuente mediante `gcc -std=c99 -O2 -shared -fPIC`.

---

## Catálogo Completo de Demostración

### 1. Turbomaquinaria y Generación de Energía

Turbinas de gas industriales, centrales de ciclo combinado (UCI 294), telemetría SCADA abierta del parque eólico Kelmarsh, bombas centrífugas y descarga compresible en turbinas de vapor.

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)** | `SCADA real (UCI, 15k h)` | VALIDADO | `4` | **`0.9936`** | `0.9832` | [PDF](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)** | `Planta real (UCI 294)` | SOLO INTERPOLACIÓN (Guarda Activa) | `4` | **`0.9236`** *(interp.)* | `0.9567` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas** | `SCADA abierto (Kelmarsh)` | SOLO INTERPOLACIÓN (Guarda Activa) | `3` | **`0.9740`** *(interp.)* | `0.9754` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |
| **Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento** | `Benchmark físico sintético` | VALIDADO | `6` | **`0.9988`** | `0.6663` | [PDF](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)** | `Benchmark físico sintético` | CORRELACIÓN TENDENCIAL | `2` | **`0.9999`** | `0.6976` | [PDF](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |

---

### 2. Procesos Industriales, Minería y Sistemas Térmicos

Bancada óleo-hidráulica física ZeMA, emisiones de CO en turbina de gas, concentradoras mineras, intercambiadores con tiempo muerto, reactores CSTR, motores eléctricos e inercia térmica transitoria.

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico** | `Bancada física real (ZeMA)` | VALIDADO | `4` | **`0.9795`** | `0.9972` | [PDF](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape** | `SCADA real (UCI, 15k h)` | CORRELACIÓN TENDENCIAL | `2` | **`0.6115`** | `0.4275` | [PDF](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |
| **Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)** | `Benchmark físico sintético` | VALIDADO | `2` | **`0.9996`** | `0.9983` | [PDF](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Procesos Térmicos — Intercambiador de Calor con Tiempo Muerto en Cañería (τ_d = 60 s)** | `Benchmark dinámico sintético` | VALIDADO | `2` | **`0.9916`** | `0.4390` | [PDF](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR** | `Benchmark físico sintético` | VALIDADO | `3` | **`0.9999`** | `0.9957` | [PDF](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada** | `Benchmark físico sintético` | VALIDADO | `5` | **`0.9991`** | `0.8980` | [PDF](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica** | `Benchmark dinámico sintético` | VALIDADO | `2` | **`1.0000`** | `0.2261` | [PDF](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |

---

### 3. Simulación CAE 3D, Materiales, Hidráulica de Tuberías y Destilación de Modelos

Subrogados analíticos de elementos finitos 3D (individuales y acoplados de 4 salidas), destilación de un GBDT entrenado sobre ensayos aeroacústicos NASA RP-1218 a ecuación cerrada C99, pérdida de carga en tuberías y caracterización experimental de hormigones (UCI 165).

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Simulación CAE / Elementos Finitos — Momento Flector Radial en Zapata Eólica Circular** | `Simulación 3D FEM (6,224 casos)` | VALIDADO | `4` | **`0.9251`** | `0.8073` | [PDF](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **Simulación CAE / Elementos Finitos — Subrogado Multi-Salida Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)** | `Simulación 3D FEM (6,224 casos)` | VALIDADO | `4 ec.` | **`0.927–0.991`** | `0.807` | [Explorar](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |
| **Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | `Túnel de viento NASA + GBDT` | CORRELACIÓN TENDENCIAL | `2` | **`0.7154`** | `0.8650` | [PDF](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Tuberías Industriales — Pérdida de Carga en Líneas de Proceso** | `Benchmark físico sintético` | VALIDADO | `4` | **`0.9997`** | `0.1639` | [PDF](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)** | `Ensayos de laboratorio (UCI 165)` | CORRELACIÓN TENDENCIAL | `5` | **`0.5202`** | `0.5513` | [PDF](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/) |

---

### 4. Compuerta de Seguridad e Integridad Científica (Abstención Preventiva)

Estudios reales donde las variables medidas no cierran los grados de libertad físicos gobernantes o fallan bajo extrapolación severa fuera de muestra: se entrega el diagnóstico completo en PDF y se bloquea toda emisión de código ejecutable.

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :--- |
| **Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de NOx en Escape** | `SCADA real (UCI, 15k h)` | NO VALIDADO — Código Bloqueado | `5` | **`-0.1139`** | `-0.2822` | [PDF](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_es.pdf) · [Carpeta](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **Aeroacústica NASA RP-1218 — Presión Acústica RMS en Pascales (Extrapolación a Cuerda c = 0.3048 m)** | `Túnel de viento (NASA RP-1218)` | NO VALIDADO — Código Bloqueado | `2` | **`-1.4105`** | `0.6963` | [PDF](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_es.pdf) · [Carpeta](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |

---

### 5. Leyes Canónicas de Flota (Hardware Real Multi-Unidad)

Cuatro flotas completas de equipos reales medidos en operación o laboratorio, evaluadas ciegamente sobre **unidades completamente inéditas** con puesta en servicio simétrica frente a la ley homogénea y modelos de *Machine Learning*.

| Flota de Ingeniería | Origen de Datos (Hardware Real) | Dictamen | Estructura (Clase + /Unid.) | $R^2$ Flota (Ciego) | $R^2$ Homog. | $R^2$ GBM (+com.) | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: | :--- |
| **Bombas de Calor Aire-Agua R290 (15 unidades)** | `SCADA campo real (UK)` | VALIDADO | `3 + 1` | **`0.9611`** | `0.9145` | `0.9109` | [PDF](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/Formuladora_Flota_r1_heatpump_arotherm_es.pdf) · [Carpeta](./05-leyes-canonicas-de-flota/arotherm-heatpumps-fleet/) |
| **Compresores Reciprocantes Multi-Refrigerante (18 configuraciones)** | `Banco experimental real (ETH Zürich)` | VALIDADO | `3 + 1` | **`0.9484`** | `0.8934` | `0.8003` | [PDF](./05-leyes-canonicas-de-flota/eth-compressors-fleet/Formuladora_Flota_r5_eth_exp_compressors_es.pdf) · [Carpeta](./05-leyes-canonicas-de-flota/eth-compressors-fleet/) |
| **Plantas Solares Fotovoltaicas con Seguidor en Brasil (16 centrales)** | `Telemetría real (BR-PVGen)` | VALIDADO | `3 + 0` *(homog.)* | **`0.9208`** | `0.9208` | `0.8974` | [PDF](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/Formuladora_Flota_r2_br_pvgen_solar_es.pdf) · [Carpeta](./05-leyes-canonicas-de-flota/br-pvgen-solar-fleet/) |
| **Parque Eólico Penmanshiel — Senvion MM82 2.05 MW (14 turbinas, 3.5–22 m/s)** | `SCADA abierto real (Escocia)` | VALIDADO | `3 + 1` | **`0.9921`** | `0.9916` | `0.9969` | [PDF](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/Formuladora_Flota_r4_penmanshiel_full_es.pdf) · [Seguimiento WT13](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/seguimiento-salud/) · [Carpeta](./05-leyes-canonicas-de-flota/penmanshiel-wind-fleet/) |
