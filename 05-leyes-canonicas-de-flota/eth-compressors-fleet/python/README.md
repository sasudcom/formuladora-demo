**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración Python Autónomo (Flota) — `formuladora_fleet_r5_eth_exp_compressors.py`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Módulo:** `formuladora_fleet_r5_eth_exp_compressors.py` (solo biblioteca estándar Python; cero dependencias)
- **Política fuera de rango:** `hold`
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Ejemplo Rápido con `AssetParams` y vigilancia continua de discrepancia residual
```python
from formuladora_fleet_r5_eth_exp_compressors import AssetParams, FleetModelState, step

state = FleetModelState()
params = AssetParams(c_cl=0.0338438)
y_pred, quality, shadow_ratio = step(state, params, in_p_suc=3.0131, in_p_dis=15.6339, in_T_suc=56.725, y_meas_plant=None)
print(y_pred, quality, shadow_ratio)
```

## 2. Puertos de Entrada y Salida
| Arg Python | Variable | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_p_suc` | `p_suc` | `bar` | `[0.4726, 45.2266]` | Compressor suction pressure |
| `in_p_dis` | `p_dis` | `bar` | `[2.1003, 95.1423]` | Presión de descarga del compresor |
| `in_T_suc` | `T_suc` | `degC` | `[3.45, 102.09]` | Suction gas temperature at compressor inlet |
| **`out_eta_vol`** | `eta_vol` | `1` | *(salida)* | Measured compressor volumetric efficiency |

## 3. Parámetros Latentes por Activo (`AssetParams`)
| Parámetro `kappa_m` | Campo | Unid. SI | Banda Flota (aviso `8`) | Banda Retención (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 4. Códigos de Calidad (`quality`)
| Código | Estado | Comportamiento |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida. |
| `1` | `NAN_OR_INF_HOLD` | Entrada o parámetro `kappa_m` no finito (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional activada o salida fuera de `[-1.4922, 2.549] 1`; retiene última salida válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parámetro `kappa_m` fuera de la banda creíble del prior; retiene última salida válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilancia continua de discrepancia residual* (`mse`, `> 2.2 * sigma`, warmup `20` ciclos): discrepancia estructural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fuera de la banda observada histórica pero dentro de la banda autorizada; evalúa con aviso. |

## 5. Vectores Deterministas Producto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Salida 64-bit (`1`) | Salida 32-bit (`1`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_cl=0.0237747` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.607843798` | `0.6078438` |
| **K_MIN_P50** | `c_cl=0.0237747` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.822880503` | `0.8228805` |
| **K_MIN_P90** | `c_cl=0.0237747` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.833394101` | `0.8333942` |
| **K_MED_P10** | `c_cl=0.0338438` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.528719715` | `0.5287197` |
| **K_MED_P50** | `c_cl=0.0338438` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.781938069` | `0.7819381` |
| **K_MED_P90** | `c_cl=0.0338438` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.80885086` | `0.8088509` |

## Comisionamiento de Activos Nuevos (`kappa_m`)
Calibre `kappa_m` para una máquina nueva (few-shot SCADA o zero-shot de placa) y obtenga los bloques listos para pegar:
```bash
el flujo de comisionamiento de flota de Formuladora
```
