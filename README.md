**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Formuladora SASUD — Ecuaciones Físicas Explícitas y Código Determinista a partir de Datos

**Formuladora SASUD** es una tecnología en desarrollo por **SASUD** que transforma tablas de datos experimentales, registros operacionales de planta (SCADA) o campañas de simulación numérica (FEM/CFD) en **fórmulas matemáticas explícitas, dimensionalmente consistentes y listas para ejecutarse de forma determinista en producción**.

A partir de un conjunto de datos tabulares y las unidades físicas de cada variable, **Formuladora SASUD**:
1. **Busca ecuaciones analíticas cerradas** con cierre dimensional exacto en el Sistema Internacional ($\mathbb{Q}^7$), descartando regresores irrelevantes y estimando intervalos de confianza del 95% sobre cada parámetro calibrado.
2. **Evalúa cada ecuación fuera de muestra** (interpolación retenida y extrapolación fuera de distribución) bajo estricta simetría de filas de entrenamiento frente a modelos clásicos de *Machine Learning* (`Gradient Boosting`, `Random Forest`, redes neuronales `MLP` y regresión `Ridge`), auditando además derivadas parciales simbólicas, colinealidad (`VIF`) y continuidad matemática (ausencia de polos o raíces inválidas en la envolvente operativa).
3. **Emite una monografía técnica auditable (`PDF`) y código fuente sin dependencias** — o **bloquea preventivamente la emisión de código** cuando los datos disponibles no sostienen una relación físicamente válida.

> **Qué contiene este repositorio:** una demostración pública e íntegra de los entregables generados automáticamente por **Formuladora SASUD** sobre **19 casos de estudio construidos con datasets públicos y benchmarks abiertos** (repositorio UCI, telemetría SCADA abierta del parque eólico Kelmarsh, banco óleo-hidráulico físico ZeMA, ensayos aeroacústicos NASA RP-1218 y simulaciones 3D por elementos finitos). Aquí no se aloja el motor interno de descubrimiento, sino exactamente los paquetes finales que produce el sistema en cada corrida (`66` monografías PDF en tres idiomas y todos los módulos ejecutables compilados y verificados).

---

## ¿Por qué buscar una fórmula simbólica cuando ya existe Machine Learning?

Los modelos de caja negra como `XGBoost` / `Gradient Boosting` o las redes neuronales resuelven bien la interpolación estadística, pero dejan cuatro problemas abiertos en ingeniería de procesos, control embebido y simulación numérica:

1. **Extrapolación física fuera del rango histórico:** Los ensambles de árboles son funciones escalonadas constantes a trozos —fuera del mínimo y máximo históricos se aplanan—, mientras que las redes neuronales suelen divergir fuera de la variedad de entrenamiento. Cuando una ecuación compacta captura el mecanismo físico con unidades cerradas, proyecta la tendencia más allá de la muestra de calibración:
   - [*Bombas centrífugas industriales*](./01-turbomaquinaria-y-energia/centrifugal-pump-power/): una ecuación de **3 parámetros** alcanza **$R^2 = 0.9968$** en extrapolación frente a **`0.6663`** de `Gradient Boosting`.
   - [*Subrogado 3D de elementos finitos en cimentación eólica*](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/): **5 parámetros** logran **$R^2 = 0.9767$** al extrapolar hacia cargas axiales mayores ($N \ge 4400\text{ kN}$) frente a **`0.8073`** de `Gradient Boosting`.
   - [*Intercambiador de calor con tiempo muerto $\tau_d = 60\text{ s}$*](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) e [*inercia térmica transitoria*](./02-procesos-mineria-y-termica/transient-thermal-inertia/): ecuaciones dinámicas causales de **5 y 3 parámetros** alcanzan **$R^2 = 0.9783$** y **$1.0000$** frente a **`0.4390`** y **`0.2261`** de `Gradient Boosting`.
2. **Inspeccionabilidad matemática de una sola línea:** Un ingeniero puede leer la fórmula completa, verificar el signo físico de cada derivada parcial $\partial y / \partial x_i$, revisar la incertidumbre de cada constante y archivar una memoria de cálculo formal (`PDF`) antes de conectar una inferencia a un sistema de supervisión o diseño.
3. **Despliegue determinista sin dependencias ni memoria dinámica:** Ejecutar un entorno Python/ONNX dentro de un ciclo de barrido PLC de `10 ms`, en el bucle interno de un solver de elementos finitos o en una planilla técnica compartida suele ser inviable. Una ecuación de 2 a 5 parámetros se compila directamente en una cabecera **ISO C99 `< 2 KB`** (`0` `malloc`, ~`25 ns` por evaluación), un bloque funcional **IEC 61131-3 (`.st`)**, una unidad **`FMI 2.0` (`.fmu`)**, **`MATLAB MEX`** o una fórmula **`Excel LAMBDA`** pura.
4. **Honestidad sobre sus límites y abstención preventiva:** Una fórmula cerrada no gana en todos los problemas, y los resultados se reportan sin maquillaje:
   - Cuando una ecuación de 3 parámetros cede una fracción de ajuste frente a un ensamble a cambio de simplicidad analítica (p. ej., [*banco hidráulico ZeMA*](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/), $R^2 = 0.9831$ vs `0.9972` de `GBM`; [*destilación aeroacústica NASA*](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/), $R^2 = 0.7948$ vs `0.8650`), ambas cifras quedan expuestas lado a lado.
   - Cuando la ecuación es precisa interpolando pero pierde validez fuera del dominio observado (p. ej., [*SCADA eólico Kelmarsh*](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/), $R^2_{\text{interp}} = 0.9732$; [*ciclo combinado UCI 294*](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/), $R^2_{\text{interp}} = 0.9275$), se clasifica como `VALIDADO SOLO EN INTERPOLACIÓN` y el código emitido retiene automáticamente la salida ante excursiones fuera de rango.
   - Cuando las variables medidas no contienen los grados de libertad físicos gobernantes (p. ej., [*emisiones de $\mathrm{NO}_x$ en turbina de gas*](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) sin temperatura de llama ni inyección de agua, $R^2 = -0.1532$) o fallan bajo extrapolación severa de mezcla ([*hormigón UCI 165*](./04-compuerta-seguridad-no-validado/concrete-compressive-strength/)), **Formuladora SASUD** emite `NO VALIDADO` y **se niega a generar código ejecutable**, entregando únicamente la monografía de diagnóstico.

---

## Qué incluye cada paquete generado (cómo recorrer el repositorio)

Al abrir cualquiera de las carpetas validadas del catálogo encontrarás el conjunto completo de artefactos emitidos en esa corrida:

- **Monografías técnicas (`Formuladora_Monografia_<caso>_{es,pt_BR,en}.pdf`):** memoria de cálculo de 5 a 7 páginas con nomenclatura y conversión exacta al SI, ecuación simbólica y operativa en unidades prácticas, tabla de parámetros con IC 95%, derivadas parciales simbólicas y `VIF`, comparación simétrica frente a `GBM`/`RF`/`MLP`/`Ridge`, propagación de deriva de sensores ($\pm 1\%$) y vectores exactos IEEE-754 en 64 y 32 bits (`P10 / P50 / P90`).
- **Módulos de código determinista verificados numéricamente:**
  - **PLC / Automatización (`FB_*.st`):** bloque funcional en Texto Estructurado `IEC 61131-3` con colas circulares `FIFO` $\mathcal{O}(1)$ para tiempo muerto, filtros `ZOH`, guardas operativas y banderas de calidad (`CODESYS 3.5`, `TwinCAT 3`, `Studio 5000`), emitido en casos de sensores virtuales en línea.
  - **ISO C99 (`formuladora_<caso>.h` y `*_lean.h < 2 KB`):** cabecera completa con reversión transaccional de estado y cabecera minimalista sin estado `< 2 KB` para bucles internos FEM/CFD o microcontroladores.
  - **Co-Simulación `FMI 2.0` (`formuladora_<caso>.fmu`):** paquete binario `.fmu` con los 34 símbolos C obligatorios de la norma FMI 2.0 y `modelDescription.xml` validado (`Simulink`, `ANSYS`, `OpenModelica`, `FMPy`).
  - **MATLAB / Simulink (`mex_*.c` + `*_matlab.m`), Python (`*.py` + `*_ctypes.dll`) y Hojas de Cálculo (`*_excel.txt` `LAMBDA` + módulo VBA `*.bas`).**
  - **Guías `README` específicas (`es`, `pt-BR`, `en`) y manifiesto `formuladora_dossier.json`** enlazados por la misma huella criptográfica `SHA-256`.

---

## Catálogo de Demostración sobre Datasets Públicos

### 1. Turbomaquinaria y Generación de Energía

Bombas centrífugas, turbinas de gas y vapor, centrales de ciclo combinado (UCI 294) y telemetría SCADA abierta del parque eólico Kelmarsh.

| Caso de Ingeniería | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Monografía PDF | Paquete Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Bombas Centrífugas Industriales — Potencia Eléctrica de Accionamiento** | VALIDADO (Dominio y Extrapolación Evaluada) | `3` | **`0.9968`** | `0.6663` | [PDF (es)](./01-turbomaquinaria-y-energia/centrifugal-pump-power/Formuladora_Monografia_centrifugal_pump_power_es.pdf) | [Carpeta](./01-turbomaquinaria-y-energia/centrifugal-pump-power/) |
| **Turbina de Gas Industrial — Generación Eléctrica Horaria (15,039 filas, 2011–2015)** | VALIDADO (Dominio y Extrapolación Evaluada) | `2` | **`0.9892`** | `0.9832` | [PDF (es)](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/Formuladora_Monografia_gas_turbine_power_15k_es.pdf) | [Carpeta](./01-turbomaquinaria-y-energia/gas-turbine-power-15k/) |
| **Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)** | CORRELACIÓN TENDENCIAL ACOTADA | `5` | **`0.9999`** | `0.6976` | [PDF (es)](./01-turbomaquinaria-y-energia/stodola-steam-turbine/Formuladora_Monografia_stodola_steam_turbine_es.pdf) | [Carpeta](./01-turbomaquinaria-y-energia/stodola-steam-turbine/) |
| **Central Termoeléctrica de Ciclo Combinado — Potencia Neta Horaria (UCI 294)** | VALIDADO SOLO EN INTERPOLACIÓN (Guarda Activa) | `4` | **`0.9275`** *(interp.)* | `0.9567` *(interp.)* | [PDF (es)](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/Formuladora_Monografia_combined_cycle_plant_es.pdf) | [Carpeta](./01-turbomaquinaria-y-energia/combined-cycle-power-plant/) |
| **Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas** | VALIDADO SOLO EN INTERPOLACIÓN (Guarda Activa) | `2` | **`0.9732`** *(interp.)* | `0.9754` *(interp.)* | [PDF (es)](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/Formuladora_Monografia_kelmarsh_wind_scada_es.pdf) | [Carpeta](./01-turbomaquinaria-y-energia/kelmarsh-wind-turbine-scada/) |

---

### 2. Procesos Industriales, Minería y Sistemas Térmicos

Concentradoras mineras, intercambiadores con tiempo muerto e inercia dinámica, banco óleo-hidráulico físico ZeMA, reactores CSTR y máquinas eléctricas.

| Caso de Ingeniería | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Monografía PDF | Paquete Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)** | VALIDADO (Dominio y Extrapolación Evaluada) | `2` | **`0.9996`** | `0.9983` | [PDF (es)](./02-procesos-mineria-y-termica/mining-slurry-density-tms/Formuladora_Monografia_mining_slurry_tms_es.pdf) | [Carpeta](./02-procesos-mineria-y-termica/mining-slurry-density-tms/) |
| **Procesos Térmicos — Intercambiador de Calor con Tiempo Muerto en Cañería (τ_d = 60 s)** | VALIDADO (Dominio y Extrapolación Evaluada) | `5` | **`0.9783`** | `0.4390` | [PDF (es)](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/Formuladora_Monografia_heat_exchanger_deadtime_es.pdf) | [Carpeta](./02-procesos-mineria-y-termica/heat-exchanger-deadtime/) |
| **Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico** | VALIDADO (Dominio y Extrapolación Evaluada) | `3` | **`0.9831`** | `0.9972` | [PDF (es)](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/Formuladora_Monografia_zema_hydraulic_testbench_es.pdf) | [Carpeta](./02-procesos-mineria-y-termica/zema-hydraulic-testbench/) |
| **Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR** | VALIDADO (Dominio y Extrapolación Evaluada) | `3` | **`0.9997`** | `0.9957` | [PDF (es)](./02-procesos-mineria-y-termica/chemical-reactor-cstr/Formuladora_Monografia_chemical_reactor_cstr_es.pdf) | [Carpeta](./02-procesos-mineria-y-termica/chemical-reactor-cstr/) |
| **Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada** | VALIDADO (Dominio y Extrapolación Evaluada) | `3` | **`0.9998`** | `0.8980` | [PDF (es)](./02-procesos-mineria-y-termica/electric-motor-thermal/Formuladora_Monografia_electric_motor_thermal_es.pdf) | [Carpeta](./02-procesos-mineria-y-termica/electric-motor-thermal/) |
| **Sistemas Térmicos — Acumulación Térmica Transitoria con Inercia Dinámica** | VALIDADO (Dominio y Extrapolación Evaluada) | `2` | **`1.0000`** | `0.2261` | [PDF (es)](./02-procesos-mineria-y-termica/transient-thermal-inertia/Formuladora_Monografia_transient_thermal_inertia_es.pdf) | [Carpeta](./02-procesos-mineria-y-termica/transient-thermal-inertia/) |
| **Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de CO en Escape** | CORRELACIÓN TENDENCIAL ACOTADA | `4` | **`0.6154`** | `0.4275` | [PDF (es)](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/Formuladora_Monografia_gas_turbine_co_kinetics_es.pdf) | [Carpeta](./02-procesos-mineria-y-termica/gas-turbine-co-kinetics/) |

---

### 3. Simulación CAE 3D, Hidráulica de Tuberías y Destilación de Modelos

Subrogados analíticos de elementos finitos 3D (individuales y acoplados de 4 salidas), pérdida de carga en tuberías y destilación de un modelo GBDT sobre ensayos aeroacústicos NASA RP-1218 a ecuación cerrada C99.

| Caso de Ingeniería | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Monografía PDF | Paquete Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Simulación CAE / Elementos Finitos — Momento Flector Radial en Zapata Eólica Circular** | VALIDADO (Dominio y Extrapolación Evaluada) | `6` | **`0.9767`** | `0.8073` | [PDF (es)](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/Formuladora_Monografia_fem_wind_foundation_mrc_es.pdf) | [Carpeta](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-mrc/) |
| **Tuberías Industriales — Pérdida de Carga en Líneas de Proceso** | VALIDADO SOLO EN INTERPOLACIÓN (Guarda Activa) | `2` | **`0.9823`** *(interp.)* | `0.0678` *(interp.)* | [PDF (es)](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/Formuladora_Monografia_pipe_pressure_drop_es.pdf) | [Carpeta](./03-simulacion-cae-materiales-y-destilacion/pipe-pressure-drop/) |
| **Destilación de ML a Ecuación Cerrada — NASA Airfoil Self-Noise (GBDT -> C99, OOD c = 0.3048 m)** | CORRELACIÓN TENDENCIAL ACOTADA | `4` | **`0.7948`** | `0.8650` | [PDF (es)](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/Formuladora_Monografia_nasa_airfoil_ml_distilled_es.pdf) | [Carpeta](./03-simulacion-cae-materiales-y-destilacion/nasa-airfoil-ml-distillation/) |
| **Simulación CAE / Elementos Finitos — Subrogado Multi-Salida Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)** | VALIDADO (Dominio y Extrapolación Evaluada) | `4 ec.` | **`0.972–0.988`** | `0.807` | [4 PDFs](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) | [Explorar](./03-simulacion-cae-materiales-y-destilacion/fem-wind-foundation-multi4/) |

---

### 4. Compuerta de Seguridad e Integridad Científica (Abstención Preventiva)

Casos donde los sensores disponibles no observan los grados de libertad físicos gobernantes o el ajuste falla bajo extrapolación severa fuera de muestra: Formuladora SASUD documenta la causa raíz en la monografía y bloquea preventivamente toda emisión de código ejecutable.

| Caso de Ingeniería | Dictamen | Parám. | $R^2$ Ecuación | $R^2$ GBM | Monografía PDF | Paquete Completo |
| :--- | :--- | :---: | :---: | :---: | :---: | :---: |
| **Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)** | NO VALIDADO — Emisión Ejecutable Bloqueada | `5` | **`0.2565`** | `0.5513` | [PDF (es)](./04-compuerta-seguridad-no-validado/concrete-compressive-strength/Formuladora_Monografia_concrete_strength_uci165_es.pdf) | [Carpeta](./04-compuerta-seguridad-no-validado/concrete-compressive-strength/) |
| **Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de NOx en Escape** | NO VALIDADO — Emisión Ejecutable Bloqueada | `1` | **`-0.1532`** | `-0.2822` | [PDF (es)](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/Formuladora_Monografia_gas_turbine_nox_es.pdf) | [Carpeta](./04-compuerta-seguridad-no-validado/gas-turbine-nox-abstained/) |
| **Aeroacústica NASA RP-1218 — Presión Acústica RMS en Pascales (Extrapolación a Cuerda c = 0.3048 m)** | NO VALIDADO — Emisión Ejecutable Bloqueada | `6` | **`-0.7624`** | `0.6963` | [PDF (es)](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/Formuladora_Monografia_nasa_airfoil_pascals_ood_es.pdf) | [Carpeta](./04-compuerta-seguridad-no-validado/nasa-airfoil-pascals-abstained/) |

---

## Trazabilidad Criptográfica (`SHA-256`)

Todos los archivos de un mismo paquete comparten el resumen `dossier_sha256` calculado sobre `formuladora_dossier.json` e impreso tanto en el pie de las monografías `.pdf` como en los encabezados de `.st`, `.h`, `.c`, `.fmu`, `.py`, `.m` y `.bas`, garantizando correspondencia exacta entre la ecuación auditada en papel y el código desplegado.

---
© **SASUD** · Tecnología **Formuladora SASUD**. Todos los derechos reservados.
