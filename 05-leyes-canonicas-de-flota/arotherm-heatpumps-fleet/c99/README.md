**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ (Flota) — `formuladora_fleet_r1_heatpump_arotherm.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso:** `r1_heatpump_arotherm` — Flota de bombas de calor aire-agua R290 en operación (15 unidades)
- **Archivo:** `formuladora_fleet_r1_heatpump_arotherm.h` (ISO C99, `extern "C"`, cero `malloc`)
- **Política fuera de rango:** `hold`
- **SHA-256:** `36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de`

---

## 1. Puertos de Entrada y Salida
| Arg C | Variable | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_heat` | `Q_heat` | `W` | `[560.9, 7279]` | Mean thermal heating power delivered to hydronic circuit |
| `in_T_flow` | `T_flow` | `degC` | `[17.3, 54.18]` | Mean supply water flow temperature |
| `in_T_outside` | `T_outside` | `degC` | `[-8.48, 19.18]` | Mean outdoor ambient air temperature |
| `in_P_nom` | `P_nom` | `W` | `[5000, 10000]` | Nameplate rated thermal capacity of the heat pump unit |
| **`out_P_elec`** | `P_elec` | `W` | *(salida)* | Mean electrical power consumed by the heat pump unit |

## 2. Parámetros Latentes por Activo (`formuladora_fleet_r1_heatpump_arotherm_asset_params_t`)
| Parámetro `kappa_m` | Campo | Unid. SI | Banda Flota (aviso `8`) | Banda Retención (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_comp` | `c_comp` | `1` | `[0.231005, 0.40035]` | `[0.183531, 0.40035]` | `0.270047` |

## 3. Ejemplo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_fleet_r1_heatpump_arotherm.h"

int main(void) {
    formuladora_fleet_r1_heatpump_arotherm_state_t st;
    formuladora_fleet_r1_heatpump_arotherm_asset_params_t ap = formuladora_fleet_r1_heatpump_arotherm_default_params();
    ap.c_comp = 0.27004734;
    int q = -1;
    formuladora_fleet_r1_heatpump_arotherm_init(&st, 596.15);
    double y = formuladora_fleet_r1_heatpump_arotherm_step(&st, &ap, 3561.4, 28.81, 10.59, 7000, false, 0.0, &q);
    printf("y = %.9g [W] (quality = %d)\n", y, q);
    return 0;
}
```
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o fleet_app
```

## 4. Códigos de Calidad y vigilancia continua de discrepancia residual (`quality_code`)
| Código | Estado | Comportamiento |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida. |
| `1` | `NAN_OR_INF_HOLD` | Entrada o parámetro `kappa_m` no finito (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional activada o salida fuera de `[0, 8120.42] W`; retiene última salida válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parámetro `kappa_m` fuera de la banda creíble del prior; retiene última salida válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilancia continua de discrepancia residual* (`mse`, `> 2.2 * sigma`, warmup `20` ciclos): discrepancia estructural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fuera de la banda observada histórica pero dentro de la banda autorizada; evalúa con aviso. |

## 5. Vectores Deterministas Producto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Salida 64-bit (`W`) | Salida 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_comp=0.231005` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `436.633048` | `436.6331` |
| **K_MIN_P50** | `c_comp=0.231005` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `577.26194` | `577.2621` |
| **K_MIN_P90** | `c_comp=0.231005` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `872.080283` | `872.0811` |
| **K_MED_P10** | `c_comp=0.270047` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `473.22607` | `473.2261` |
| **K_MED_P50** | `c_comp=0.270047` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `628.018128` | `628.0183` |
| **K_MED_P90** | `c_comp=0.270047` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `958.326705` | `958.3276` |

## Comisionamiento de Activos Nuevos (`kappa_m`)
Calibre `kappa_m` para una máquina nueva (few-shot SCADA o zero-shot de placa) y obtenga los bloques listos para pegar:
```bash
el flujo de comisionamiento de flota de Formuladora
```
