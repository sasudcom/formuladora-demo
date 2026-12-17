**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración ISO C99 / C++ (Flota) — `formuladora_fleet_r4_penmanshiel_full.h`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Archivo:** `formuladora_fleet_r4_penmanshiel_full.h` (ISO C99, `extern "C"`, cero `malloc`)
- **Política fuera de rango:** `hold`
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Puertos de Entrada y Salida
| Arg C | Variable | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_v_wind` | `v_wind` | `m/s` | `[3.5, 21.81]` | Velocidad horizontal de viento en anemómetro de góndola |
| `in_T_amb` | `T_amb` | `degC` | `[-2.99, 28.24]` | Temperatura del aire ambiente exterior en góndola |
| **`out_P_act`** | `P_act` | `kW` | *(salida)* | Potencia eléctrica activa en bornes del aerogenerador |

## 2. Parámetros Latentes por Activo (`formuladora_fleet_r4_penmanshiel_full_asset_params_t`)
| Parámetro `kappa_m` | Campo | Unid. SI | Banda Flota (aviso `8`) | Banda Retención (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 3. Ejemplo de Uso y Compilación
```c
#include <stdio.h>
#include "formuladora_fleet_r4_penmanshiel_full.h"

int main(void) {
    formuladora_fleet_r4_penmanshiel_full_state_t st;
    formuladora_fleet_r4_penmanshiel_full_asset_params_t ap = formuladora_fleet_r4_penmanshiel_full_default_params();
    ap.c_2 = -0.48176929;
    int q = -1;
    formuladora_fleet_r4_penmanshiel_full_init(&st, 594.59003);
    double y = formuladora_fleet_r4_penmanshiel_full_step(&st, &ap, 7.16, 3.07, false, 0.0, &q);
    printf("y = %.9g [kW] (quality = %d)\n", y, q);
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
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional activada o salida fuera de `[0, 5122.74] kW`; retiene última salida válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parámetro `kappa_m` fuera de la banda creíble del prior; retiene última salida válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilancia continua de discrepancia residual* (`mse`, `> 2.2 * sigma`, warmup `20` ciclos): discrepancia estructural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fuera de la banda observada histórica pero dentro de la banda autorizada; evalúa con aviso. |

## 5. Vectores Deterministas Producto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Salida 64-bit (`kW`) | Salida 32-bit (`kW`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_2=-0.493313` | `in_v_wind=4.82`, `in_T_amb=10.72` | `127.439333` | `127.4393` |
| **K_MIN_P50** | `c_2=-0.493313` | `in_v_wind=7.16`, `in_T_amb=3.07` | `551.972457` | `551.9724` |
| **K_MIN_P90** | `c_2=-0.493313` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1803.94344` | `1803.943` |
| **K_MED_P10** | `c_2=-0.481769` | `in_v_wind=4.82`, `in_T_amb=10.72` | `132.928212` | `132.9282` |
| **K_MED_P50** | `c_2=-0.481769` | `in_v_wind=7.16`, `in_T_amb=3.07` | `571.633243` | `571.6331` |
| **K_MED_P90** | `c_2=-0.481769` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1820.64064` | `1820.64` |

## Comisionamiento de Activos Nuevos (`kappa_m`)
Calibre `kappa_m` para una máquina nueva (few-shot SCADA o zero-shot de placa) y obtenga los bloques listos para pegar:
```bash
el flujo de comisionamiento de flota de Formuladora
```
