# Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de NOx en Escape

- **Português (Brasil):** *Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de NOx na Exaustão*
- **English:** *Industrial Gas Turbine — Predictive Exhaust Nitrogen Oxides (NOx) Emissions Monitoring*
- **Tecnología:** `Formuladora SASUD` *(en desarrollo por SASUD)*

**[⬅ Volver al Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas Completas (`PDF`)

- **[Monografía en Español (`Formuladora_Monografia_gas_turbine_nox_es.pdf`)](./Formuladora_Monografia_gas_turbine_nox_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_gas_turbine_nox_pt_BR.pdf`)](./Formuladora_Monografia_gas_turbine_nox_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_gas_turbine_nox_en.pdf`)](./Formuladora_Monografia_gas_turbine_nox_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`5b64b01873b01d05e3a5d55d...`)

## Síntesis Física y Contraste Fuera de Muestra (`test_future`)

- **Dictamen:** `NO VALIDADO — Emisión Ejecutable Bloqueada`
- **Parámetros Calibrados:** `1` | **Variables Gobernantes Activas:** `AH, AT, AT_lpf, TEY, TIT`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  NOX [mg/m3] = 3.57009e-5*(TIT + 273.15)**2*exp(5.26166e+17*AH*(1.38811e-10*(AT + 273.15)**4 + 1.17414e-5*(AT_lpf + 273.15)**2)**2*log(7.25373e+9*(1.38811e-10*(AT + 273.15)**4 + 1.17414e-5*(AT_lpf + 273.15)**2)/((AT_lpf + 273.15)**4*(0.00747496*TEY + 1.91365e-20*(AT + 273.15)**4*(AT_lpf + 273.15)**4)))/((AT_lpf + 273.15)**8*(0.00747496*TEY + 1.91365e-20*(AT + 273.15)**4*(AT_lpf + 273.15)**4)**2))
  ```

| Estimador (Entrenamiento Simétrico) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Formuladora SASUD (1 parám.)** | **`-0.1532`** | **`11.3581`** | **`9.9460`** | `-8.7590` |
| Gradient Boosting (`GBM`) | `-0.2822` | `11.9764` | `10.6939` | `-9.2151` |
| Random Forest (`RF`) | `-0.2525` | `11.8370` | `10.3295` | `-9.6558` |
| Red Neuronal (`MLP`) | `-0.7178` | `13.8625` | `11.2344` | `-9.6859` |
| Regresión Lineal (`Ridge`) | `0.1233` | `9.9034` | `7.9275` | `-5.4855` |

## Bloqueo Preventivo de Código Ejecutable

> Al no superarse la compuerta cuantitativa de validación fuera de muestra (`NO_VALIDADO`), **Formuladora SASUD** bloqueó preventivamente la emisión de módulos ejecutables (`.st`, `.h`, `.fmu`, `.py`, `.bas`) documentando el diagnóstico físico completo en las monografías PDF.
