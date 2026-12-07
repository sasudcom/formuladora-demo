**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Formuladora SASUD

Tecnología en desarrollo que convierte tablas de datos experimentales, registros operacionales de planta (SCADA) o campañas de simulación numérica (FEM/CFD) en **fórmulas matemáticas explícitas, dimensionalmente consistentes y listas para ejecutarse de forma determinista en producción**.

A partir de una tabla de mediciones y las unidades físicas de cada columna, el sistema:
1. **Busca ecuaciones analíticas cerradas** con cierre dimensional exacto en el Sistema Internacional ($\mathbb{Q}^7$), descartando variables irrelevantes y estimando intervalos de confianza del 95% sobre cada parámetro calibrado.
2. **Evalúa cada candidata fuera de muestra** (interpolación retenida y extrapolación fuera de distribución) bajo estricta simetría de filas de entrenamiento frente a modelos clásicos de *Machine Learning* (`Gradient Boosting`, `Random Forest`, redes neuronales `MLP` y regresión `Ridge`), auditando derivadas parciales simbólicas, colinealidad (`VIF`) y continuidad matemática en la envolvente operativa.
3. **Emite una monografía técnica auditable (`PDF`) y código fuente sin dependencias** — o **bloquea preventivamente la emisión de código** cuando los datos medidos no sostienen una relación físicamente válida.

> **Alcance de este repositorio:** demostración pública de los paquetes reales generados automáticamente sobre **19 casos de estudio abiertos**, identificando explícitamente en cada fila **9 conjuntos de mediciones reales** (SCADA industrial y ensayos de laboratorio: UCI, parque eólico Kelmarsh, bancada hidráulica ZeMA, túnel de viento NASA RP-1218), **2 campañas de simulación 3D por elementos finitos** (`5` formulaciones acopladas) y **8 benchmarks físicos/dinámicos sintéticos de control**. Aquí no se aloja el motor interno de descubrimiento, sino exactamente los entregables finales emitidos en cada corrida.

![Vista previa real de monografía generada (páginas 1 y 2 — subrogado 3D FEM)](./assets/preview_monografia_es.png)
*Páginas 1 y 2 reales de la [monografía del subrogado 3D de elementos finitos para cimentación eólica](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf).*

---

## ¿Por qué buscar una fórmula simbólica cuando ya existe Machine Learning?

Los modelos de caja negra como `XGBoost` / `Gradient Boosting` o las redes neuronales interpolan bien dentro del histórico, pero dejan cuatro cuellos de botella prácticos en ingeniería de procesos, control embebido y simulación numérica:

1. **Extrapolación física más allá del mínimo y máximo históricos:** Los ensambles de árboles son funciones escalonadas constantes a trozos que se aplanan fuera del dominio observado, mientras que las redes neuronales suelen divergir. Cuando una expresión compacta captura el acoplamiento gobernante con unidades cerradas, conserva la escala física en regímenes no vistos:
   - **Simulación 3D FEM** — [*Cimentación circular eólica (`Mr_c`)*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **`6` parámetros** alcanzan **$R^2 = 0.9874$** extrapolando hacia cargas axiales mayores ($N \ge 4400\text{ kN}$) frente a **`0.8073`** de `Gradient Boosting`.
   - **SCADA real de planta (15,039 h)** — [*Turbina de gas industrial*](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/): **`3` parámetros** alcanzan **$R^2 = 0.9906$** en horizonte futuro frente a **`0.9832`** de `Gradient Boosting`.
   - **Benchmarks físicos y dinámicos** — [*Bombas centrífugas*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) (**`5` parám.**, **$R^2 = 0.9959$** vs `0.6663`), [*intercambiador con tiempo muerto $\tau_d = 60\text{ s}$*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) (**`4` parám.**, **$R^2 = 0.9920$** vs `0.4390`) e [*inercia térmica transitoria*](./02-procesos-mineria-y-termica/transient-thermal-inertia/) (**`1` parám.**, **$R^2 = 1.0000$** vs `0.2261`).
2. **Inspeccionabilidad matemática directa:** La ecuación completa cabe en un renglón; el ingeniero verifica el signo de cada derivada parcial $\partial y / \partial x_i$, la incertidumbre de cada constante y la ausencia de singularidades antes de integrar el modelo en planta o diseño.
3. **Ejecución determinista sin dependencias ni memoria dinámica:** Desplegar un entorno Python/ONNX dentro de un barrido PLC de `10 ms` o en el bucle interno de un solver estructural suele ser inviable. Cada ecuación validada se entrega lista en **ISO C99 (`< 2 KB` en su variante `_lean.h`, cero `malloc`, ~`25 ns` por evaluación)**, **IEC 61131-3 (`.st`)**, **`FMI 2.0` (`.fmu`)**, **`MATLAB MEX`**, **`Python`** y **`Excel LAMBDA` / `VBA`**.
4. **Transparencia sobre sus límites y abstención preventiva:** Una fórmula cerrada no gana en todos los conjuntos de datos, y cada expediente expone el compromiso exacto sin maquillaje:
   - Donde una expresión parsimoniosa cede una fracción de ajuste a cambio de simplicidad analítica — como en la [*bancada física ZeMA*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) (`3` parám., $R^2 = 0.9785$ vs `0.9972` de `GBM`) o la [*destilación aeroacústica NASA*](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) ($R^2 = 0.7188$ vs `0.8650`) — ambas métricas quedan a la vista.
   - Donde la ecuación es precisa interpolando pero pierde validez fuera del rango medido ([*SCADA eólico Kelmarsh*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) y [*ciclo combinado UCI 294*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/)), se restringe a `SOLO INTERPOLACIÓN` y el código emitido retiene automáticamente la salida ante excursiones fuera de rango.
   - Donde faltan variables físicas gobernantes ([*$\mathrm{NO}_x$ en turbina de gas*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) sin temperatura de llama) o falla la escala lineal bajo extrapolación severa de cuerda ([*presión acústica NASA en pascales*](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/)), el dictamen es `NO VALIDADO` y **no se emite código ejecutable**.

![Contraste simétrico fuera de muestra en extrapolación 3D FEM](./assets/hero_extrapolacion_es.png)
*Panel diagnóstico del caso 3D FEM (`Mr_c`): paridad fuera de muestra (1a), residuos (1b), comparación simétrica de RMSE en extrapolación frente a `GBM`/`RF`/`MLP`/`Ridge` (2a) y sensibilidad univariada (2b).*

---

## Jerarquía de Directorios por Corrida y Transparencia de Binarios (OT / Ciberseguridad)

En cada estudio validado el primer nivel contiene únicamente el resumen del caso, las monografías `PDF` y el expediente `JSON`, agrupando cada tecnología en su propio subdirectorio (con `README.md` renderizado automáticamente al abrir la carpeta en GitHub):

```text
<caso>/
├── README.md                                  # Síntesis, contraste vs ML y panel diagnóstico inline
├── Formuladora_Monografia_<caso>_es.pdf       # Primer nivel: solo monografías PDF y expediente JSON
├── Formuladora_Monografia_<caso>_pt_BR.pdf
├── Formuladora_Monografia_<caso>_en.pdf
├── formuladora_dossier.json                   # Manifiesto auditable + vectores IEEE-754 + SHA-256
├── plc-iec61131/                              # Texto Estructurado .st (CODESYS / TwinCAT / Studio 5000)
├── c99/                                       # Cabeceras ISO C99 (*.h y *_lean.h < 2 KB)
├── fmu/                                       # Co-simulación FMI 2.0 (*.fmu con sources/ y win64)
├── matlab-mex/                                # Pasarela vectorial C-MEX (mex_*.c) y script *.m
├── python/                                    # Módulo autónomo *.py + subcarpeta nativa ctypes/
└── excel-vba/                                 # Fórmulas Excel 365 LAMBDA (; y ,) + módulo *.bas
```

> **Nota para revisión de Ciberseguridad y Automatización Industrial (OT):** todo binario precompilado para Windows (`python/ctypes/*_ctypes.dll` y `binaries/win64/*.dll` dentro de `fmu/*.fmu`) incluye a su lado el código fuente ISO C99 completo y sin dependencias externas (`*_ctypes.c`, `c99/*.h` y `sources/fmu_model.c` dentro del `.fmu`), enlazado a la misma huella `SHA-256` de `formuladora_dossier.json`. En Linux (`x86_64`/`ARM64`) o entornos restringidos, cualquier `.dll` puede eliminarse y recompilarse localmente desde el `.c` fuente mediante `gcc -std=c99 -O2 -shared -fPIC`.

---

## Catálogo Completo de Demostración

### 1. Turbomaquinaria y Generación de Energía

Turbinas de gas industriales, centrales de ciclo combinado (UCI 294), telemetría SCADA abierta del parque eólico Kelmarsh, bombas centrífugas y descarga compresible en turbinas de vapor.

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)** | `SCADA real (UCI, 15k h)` | VALIDADO | `3` | **`0.9906`** | `0.9832` | [PDF](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)** | `Planta real (UCI 294)` | SOLO INTERPOLACIÓN (Guarda Activa) | `6` | **`0.9270`** *(interp.)* | `0.9567` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas** | `SCADA abierto (Kelmarsh)` | SOLO INTERPOLACIÓN (Guarda Activa) | `4` | **`0.9731`** *(interp.)* | `0.9754` *(interp.)* | [PDF](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |
| **Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento** | `Benchmark físico sintético` | VALIDADO | `5` | **`0.9959`** | `0.6663` | [PDF](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)** | `Benchmark físico sintético` | CORRELACIÓN TENDENCIAL | `5` | **`0.9999`** | `0.6976` | [PDF](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_es.pdf) · [Carpeta](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |

---

### 2. Procesos Industriales, Minería y Sistemas Térmicos

Bancada óleo-hidráulica física ZeMA, emisiones de CO en turbina de gas, concentradoras mineras, intercambiadores con tiempo muerto, reactores CSTR, motores eléctricos e inercia térmica transitoria.

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico** | `Bancada física real (ZeMA)` | VALIDADO | `3` | **`0.9785`** | `0.9972` | [PDF](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape** | `SCADA real (UCI, 15k h)` | CORRELACIÓN TENDENCIAL | `2` | **`0.5888`** | `0.4275` | [PDF](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |
| **Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)** | `Benchmark físico sintético` | VALIDADO | `2` | **`0.9996`** | `0.9983` | [PDF](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Procesos Térmicos — Intercambiador de Calor con Tiempo Muerto en Cañería (τ_d = 60 s)** | `Benchmark dinámico sintético` | VALIDADO | `4` | **`0.9920`** | `0.4390` | [PDF](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR** | `Benchmark físico sintético` | VALIDADO | `3` | **`0.9999`** | `0.9957` | [PDF](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada** | `Benchmark físico sintético` | VALIDADO | `3` | **`0.9998`** | `0.8980` | [PDF](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica** | `Benchmark dinámico sintético` | VALIDADO | `1` | **`1.0000`** | `0.2261` | [PDF](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_es.pdf) · [Carpeta](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |

---

### 3. Simulación CAE 3D, Materiales, Hidráulica de Tuberías y Destilación de Modelos

Subrogados analíticos de elementos finitos 3D (individuales y acoplados de 4 salidas), destilación de un GBDT entrenado sobre ensayos aeroacústicos NASA RP-1218 a ecuación cerrada C99, pérdida de carga en tuberías y caracterización experimental de hormigones (UCI 165).

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Simulación CAE / Elementos Finitos — Momento Flector Radial en Zapata Eólica Circular** | `Simulación 3D FEM (6,224 casos)` | VALIDADO | `6` | **`0.9874`** | `0.8073` | [PDF](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **Simulación CAE / Elementos Finitos — Subrogado Multi-Salida Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)** | `Simulación 3D FEM (6,224 casos)` | VALIDADO | `4 ec.` | **`0.971–0.988`** | `0.807` | [Explorar](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |
| **Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | `Túnel de viento NASA + GBDT` | CORRELACIÓN TENDENCIAL | `4` | **`0.7188`** | `0.8650` | [PDF](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Tuberías Industriales — Pérdida de Carga en Líneas de Proceso** | `Benchmark físico sintético` | VALIDADO | `5` | **`0.9999`** | `0.1639` | [PDF](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)** | `Ensayos de laboratorio (UCI 165)` | CORRELACIÓN TENDENCIAL | `5` | **`0.4975`** | `0.5513` | [PDF](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_es.pdf) · [Carpeta](./03-simulacion-cae-materiales-y-destilacion/concrete-compressive-strength/) |

---

### 4. Compuerta de Seguridad e Integridad Científica (Abstención Preventiva)

Estudios reales donde las variables medidas no cierran los grados de libertad físicos gobernantes o fallan bajo extrapolación severa fuera de muestra: se entrega el diagnóstico completo en PDF y se bloquea toda emisión de código ejecutable.

| Caso de Ingeniería | Origen de Datos | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Entregables |
| :--- | :--- | :--- | :---: | :---: | :---: | :---: |
| **Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de NOx en Escape** | `SCADA real (UCI, 15k h)` | NO VALIDADO — Código Bloqueado | `2` | **`-0.3456`** | `-0.2822` | [PDF](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_es.pdf) · [Carpeta](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **Aeroacústica NASA RP-1218 — Presión Acústica RMS en Pascales (Extrapolación a Cuerda c = 0.3048 m)** | `Túnel de viento (NASA RP-1218)` | NO VALIDADO — Código Bloqueado | `6` | **`-0.6525`** | `0.6963` | [PDF](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_es.pdf) · [Carpeta](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |
