# Turbina de Gas Industrial — Monitoreo Predictivo de Emisiones de NOx en Escape

- **Português (Brasil):** *Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de NOx na Exaustão*
- **English:** *Industrial Gas Turbine — Predictive Exhaust Nitrogen Oxides (NOx) Emissions Monitoring*
- **Origen de los datos:** `SCADA real (UCI, 15k h)`

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

## Monografías Técnicas y Expediente (`Primer Nivel`)

- **[Monografía en Español (`Formuladora_Monografia_gas_turbine_nox_es.pdf`)](./Formuladora_Monografia_gas_turbine_nox_es.pdf)**
- **[Monografia em Português do Brasil (`Formuladora_Monografia_gas_turbine_nox_pt_BR.pdf`)](./Formuladora_Monografia_gas_turbine_nox_pt_BR.pdf)**
- **[Technical Monograph in English (`Formuladora_Monografia_gas_turbine_nox_en.pdf`)](./Formuladora_Monografia_gas_turbine_nox_en.pdf)**
- **Expediente Auditable (`JSON` + `SHA-256`):** [`formuladora_dossier.json`](./formuladora_dossier.json) (`9b7789df66cd6ca8bb5c1b78...`)

## Síntesis Física y Contraste Simétrico (`test_future`)

- **Dictamen:** `NO VALIDADO — Código Bloqueado`
- **Parámetros Calibrados:** `2` | **Variables Activas:** `AT, AT_lpf, CDP, GTEP, TEY`
- **Ecuación Operativa (Unidades de Ingeniería):**
  ```text
  NOX [mg/m3] = 67.1476*exp(7565.01*log(0.288375*sqrt(CDP)*(1.38811e-10*(AT + 273.15)**4 + 1.17414e-5*(AT_lpf + 273.15)**2)/((0.00342657*AT_lpf + 0.935968)**3.77956*(0.00747496*TEY + 1.91365e-20*(AT + 273.15)**4*(AT_lpf + 273.15)**4)))/(CDP*GTEP**2))
  ```

| Estimador (Mismas Filas de Entrenamiento) | $R^2$ Externo | RMSE | MAE | Sesgo Medio |
| :--- | :---: | :---: | :---: | :---: |
| **Ecuación Seleccionada (2 parám.)** | **`-0.2570`** | **`11.8583`** | **`10.5193`** | `-9.7087` |
| Gradient Boosting (`GBM`) | `-0.2822` | `11.9764` | `10.6939` | `-9.2151` |
| Random Forest (`RF`) | `-0.2525` | `11.8370` | `10.3295` | `-9.6558` |
| Red Neuronal (`MLP`) | `-0.7178` | `13.8625` | `11.2344` | `-9.6859` |
| Regresión Lineal (`Ridge`) | `0.1233` | `9.9034` | `7.9275` | `-5.4855` |

## Diagnóstico Gráfico Fuera de Muestra

![Diagnóstico fuera de muestra](./assets/diagnostico.png)

## Bloqueo Preventivo de Código Ejecutable

> Al no superarse la validación cuantitativa fuera de muestra (`NO_VALIDADO`), se bloqueó preventivamente la emisión de subdirectorios ejecutables (`plc-iec61131/`, `c99/`, `fmu/`, `matlab-mex/`, `python/`, `excel-vba/`), conservando únicamente las monografías de diagnóstico físico.
