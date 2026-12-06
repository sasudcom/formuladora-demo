# Aeroacústica NASA RP-1218 — Presión Acústica RMS en Pascales (Extrapolación a Cuerda c = 0.3048 m)

- **Português (Brasil):** *Aeroacústica NASA RP-1218 — Pressão Acústica RMS em Pascais (Extrapolação para Corda c = 0.3048 m)*
- **English:** *NASA RP-1218 Aeroacoustics — RMS Acoustic Pressure in Pascals (Chord Extrapolation c = 0.3048 m)*
- **Origen de los datos:** `Túnel de viento (NASA RP-1218)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_nasa_airfoil_pascals_ood_es.pdf`)](./Formuladora_Monografia_nasa_airfoil_pascals_ood_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_nasa_airfoil_pascals_ood_pt_BR.pdf`)](./Formuladora_Monografia_nasa_airfoil_pascals_ood_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_nasa_airfoil_pascals_ood_en.pdf`)](./Formuladora_Monografia_nasa_airfoil_pascals_ood_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`de8ad43368d97bd0d490c8e2...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `NO VALIDADO — Código Bloqueado`
- **Parámetros Calibrados:** `5` | **Variables Activas:** `U_inf, alpha, c, delta_star, f`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  p_rms [Pa] = 5.78147*U_inf*(0.962908 - 0.958304*exp(15.1713*(-log(c*f/U_inf) + c*f/U_inf)/((1 - 0.0174533*alpha)*(-c/delta_star - 10.7322))))*(exp(15.1713*(-log(c*f/U_inf) + c*f/U_inf)/((1 - 0.0174533*alpha)*(-c/delta_star - 10.7322))) + 0.0387059)
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (5 parám.)** | **`-0.6519`** | **`23.1283`** | **`15.9819`** | `-12.7600` |
| Gradient Boosting (`GBM`) | `0.6963` | `9.9173` | `6.9238` | `-5.2412` |
| Random Forest (`RF`) | `0.7591` | `8.8326` | `6.5098` | `-4.6028` |
| Red Neuronal (`MLP`) | `0.9364` | `4.5402` | `3.4412` | `-2.0603` |
| Regresión Lineal (`Ridge`) | `0.3889` | `14.0672` | `10.3561` | `-3.6170` |

## Diagnóstico Gráfico Fuera de Muestra

![Diagnóstico fuera de muestra](./assets/diagnostico.png)

## Bloqueo Preventivo de Código Ejecutable

> Al no superarse la validación cuantitativa fuera de muestra (`NO_VALIDADO`) (en interpolación `sealed_id_test` alcanzó $R^2 = 0.4819$, pero cayó en extrapolación `sealed_ood_extrapolation` a $R^2 = -0.6519$), se bloqueó preventivamente la emisión de subdirectorios ejecutables (`plc-iec61131/`, `c99/`, `fmu/`, `matlab-mex/`, `python/`, `excel-vba/`), conservando únicamente las monografías de diagnóstico físico.
