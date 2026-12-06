# Dosificación Industrial de Hormigones — Resistencia a Compresión (UCI 165)

- **Português (Brasil):** *Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)*
- **English:** *Industrial Concrete Mix Design — Uniaxial Compressive Strength (UCI 165)*
- **Origen de los datos:** `Ensayos de laboratorio (UCI 165)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_concrete_strength_uci165_es.pdf`)](./Formuladora_Monografia_concrete_strength_uci165_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_concrete_strength_uci165_pt_BR.pdf`)](./Formuladora_Monografia_concrete_strength_uci165_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_concrete_strength_uci165_en.pdf`)](./Formuladora_Monografia_concrete_strength_uci165_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`89926b743307f5a3c2d6628d...`)

## Síntesis Física y Contraste Simétrico (`sealed_ood_extrapolation`)

- **Dictamen:** `NO VALIDADO — Código Bloqueado`
- **Parámetros Calibrados:** `5` | **Variables Activas:** `Age, Cement, Coarse_Agg, Fine_Agg, Slag, Superplasticizer, Water`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  Strength [MPa] = 0.0308676*Slag - 2.73085*(1.38204 - 0.181818*Superplasticizer)**2 + 30515.8*(134352.0*Cement/(Coarse_Agg*Water**2) + 0.227779)/(Fine_Agg*sqrt(0.004*Cement + 0.0287474*Coarse_Agg/Age))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (5 parám.)** | **`0.2565`** | **`13.1100`** | **`9.8532`** | `2.1896` |
| Gradient Boosting (`GBM`) | `0.5513` | `10.1845` | `9.0371` | `4.7784` |
| Random Forest (`RF`) | `0.4075` | `11.7029` | `10.3172` | `7.9207` |
| Red Neuronal (`MLP`) | `0.5269` | `10.4574` | `8.1376` | `0.1207` |
| Regresión Lineal (`Ridge`) | `0.0538` | `14.7893` | `12.0703` | `-2.7991` |

## Diagnóstico Gráfico Fuera de Muestra

![Diagnóstico fuera de muestra](./assets/diagnostico.png)

## Bloqueo Preventivo de Código Ejecutable

> Al no superarse la validación cuantitativa fuera de muestra (`NO_VALIDADO`) (en interpolación `sealed_id_test` alcanzó $R^2 = 0.7584$, pero cayó en extrapolación `sealed_ood_extrapolation` a $R^2 = 0.2565$), se bloqueó preventivamente la emisión de subdirectorios ejecutables (`plc-iec61131/`, `c99/`, `fmu/`, `matlab-mex/`, `python/`, `excel-vba/`), conservando únicamente las monografías de diagnóstico físico.
