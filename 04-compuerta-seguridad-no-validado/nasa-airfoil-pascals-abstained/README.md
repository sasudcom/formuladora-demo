# Aeroacústica NASA RP-1218 — Presión Acústica RMS en Pascales (Extrapolación a Cuerda c = 0.3048 m)

- **Português (Brasil):** *Aeroacústica NASA RP-1218 — Pressão Acústica RMS em Pascais (Extrapolação para Corda c = 0.3048 m)*
- **English:** *NASA RP-1218 Aeroacoustics — RMS Acoustic Pressure in Pascals (Chord Extrapolation c = 0.3048 m)*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_nasa_airfoil_pascals_ood_es.pdf`)](./Formuladora_Monografia_nasa_airfoil_pascals_ood_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_nasa_airfoil_pascals_ood_pt_BR.pdf`)](./Formuladora_Monografia_nasa_airfoil_pascals_ood_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_nasa_airfoil_pascals_ood_en.pdf`)](./Formuladora_Monografia_nasa_airfoil_pascals_ood_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`4120a526faa8cb171f060338...`)

## Síntesis Física y Contraste Fuera de Muestra (`sealed_ood_extrapolation`)

- **Dictamen:** `NO VALIDADO — Emisión Ejecutable Bloqueada`
- **Parámetros Calibrados:** `6` | **Variables Gobernantes Activas:** `U_inf, alpha, c, delta_star, f`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  p_rms [Pa] = 2.29406*U_inf*((0.911963 - 1.91462*exp(9.38978*(-log(c*f/U_inf) - 0.441963 + c*f/U_inf)/((1 - 0.0174533*alpha)*(-c/delta_star - 6.15355))))**3 + 1)*(exp(9.38978*(-log(c*f/U_inf) - 0.441963 + c*f/U_inf)/((1 - 0.0174533*alpha)*(-c/delta_star - 6.15355))) + 0.0459815)
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (6 parám.)** | **`-0.7624`** | **`23.8900`** | **`16.8181`** | `-13.8597` |
| Gradient Boosting (`GBM`) | `0.6963` | `9.9173` | `6.9238` | `-5.2412` |
| Random Forest (`RF`) | `0.7591` | `8.8326` | `6.5098` | `-4.6028` |
| Red Neuronal (`MLP`) | `0.9364` | `4.5402` | `3.4412` | `-2.0603` |
| Regresión Lineal (`Ridge`) | `0.3889` | `14.0672` | `10.3561` | `-3.6170` |

## Bloqueo Preventivo de Código Ejecutable

> Al no superarse la compuerta cuantitativa de validación fuera de muestra (`NO_VALIDADO`) (en interpolación interna `sealed_id_test` alcanzó $R^2 = 0.4843$, pero degradó en extrapolación sellada `sealed_ood_extrapolation` a $R^2 = -0.7624$), **Formuladora SASUD** bloqueó preventivamente la emisión de módulos ejecutables (`.st`, `.h`, `.fmu`, `.py`, `.bas`) documentando el diagnóstico físico completo en las monografías PDF.
