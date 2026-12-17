**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración Python Autónomo (Flota) — `formuladora_fleet_r2_br_pvgen_solar.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Módulo:** `formuladora_fleet_r2_br_pvgen_solar.py` (solo biblioteca estándar Python; cero dependencias)
- **Política fuera de rango:** `hold`
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Ejemplo Rápido con `AssetParams` y vigilancia continua de discrepancia residual
```python
from formuladora_fleet_r2_br_pvgen_solar import AssetParams, FleetModelState, step

state = FleetModelState()
params = AssetParams()
y_pred, quality, shadow_ratio = step(state, params, in_G_poa=631.778, in_A_array=15525.5, in_P_nom=2.5e+06, y_meas_plant=None)
print(y_pred, quality, shadow_ratio)
```

## 2. Puertos de Entrada y Salida
| Arg Python | Variable | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_poa` | `G_poa` | `W/m**2` | `[80.0734, 1384.43]` | Plane-of-array solar irradiance |
| `in_A_array` | `A_array` | `m2` | `[6150.58, 31040.8]` | Total active PV module area of the plant |
| `in_P_nom` | `P_nom` | `W` | `[1e+06, 5e+06]` | Nameplate installed active AC power capacity of the plant |
| **`out_P_ac`** | `P_ac` | `W` | *(salida)* | Total plant active AC power output |

## 3. Parámetros Latentes por Activo (`AssetParams`)
*Ley homogénea universal (`p_s = 0`): sin parámetros locales por activo; todas las máquinas comparten las constantes universales de clase.*

## 4. Códigos de Calidad (`quality`)
| Código | Estado | Comportamiento |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida. |
| `1` | `NAN_OR_INF_HOLD` | Entrada o parámetro `kappa_m` no finito (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional activada o salida fuera de `[0, 2.89543e+07] W`; retiene última salida válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parámetro `kappa_m` fuera de la banda creíble del prior; retiene última salida válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilancia continua de discrepancia residual* (`log_relative`, `> 2.2 * sigma`, warmup `20` ciclos): discrepancia estructural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fuera de la banda observada histórica pero dentro de la banda autorizada; evalúa con aviso. |

## 5. Vectores Deterministas Producto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Salida 64-bit (`W`) | Salida 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Comisionamiento de Activos Nuevos (`kappa_m`)
Calibre `kappa_m` para una máquina nueva (few-shot SCADA o zero-shot de placa) y obtenga los bloques listos para pegar:
```bash
el flujo de comisionamiento de flota de Formuladora
```
