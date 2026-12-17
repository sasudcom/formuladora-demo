**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía MATLAB / Simulink MEX (Flota) — `mex_formuladora_fleet_r2_br_pvgen_solar.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Archivos / Files:** `mex_formuladora_fleet_r2_br_pvgen_solar.c`, `formuladora_fleet_r2_br_pvgen_solar_matlab.m` (`../c99/formuladora_fleet_r2_br_pvgen_solar.h`)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
```matlab
run('formuladora_fleet_r2_br_pvgen_solar_matlab.m');
[y, q, shadow_ratio] = mex_formuladora_fleet_r2_br_pvgen_solar(631.778, 15525.5, 2.5e+06);
% Optional online vigilancia continua de discrepancia residual:
% [y, q, shadow_ratio] = mex_formuladora_fleet_r2_br_pvgen_solar(631.778, 15525.5, 2.5e+06, y_meas_plant);
```
- Soporta evaluación escalar (con estado persistente en lazos Simulink) y evaluación vectorizada `N x 1` (con `kappa_m` escalar para un activo o vectorial por fila para toda la flota), con manejo seguro de arreglos vacíos `[]`.

## 2. Entradas y Salida
| Entrada MEX | Variable | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_poa` | `G_poa` | `W/m**2` | `[80.0734, 1384.43]` | Plane-of-array solar irradiance |
| `in_A_array` | `A_array` | `m2` | `[6150.58, 31040.8]` | Total active PV module area of the plant |
| `in_P_nom` | `P_nom` | `W` | `[1e+06, 5e+06]` | Nameplate installed active AC power capacity of the plant |
| **`out_P_ac`** | `P_ac` | `W` | *(salida)* | Total plant active AC power output |

## 3. Parámetros Latentes por Activo (`kappa_<campo>`)
*Ley homogénea universal (`p_s = 0`): sin parámetros locales por activo; todas las máquinas comparten las constantes universales de clase.*

## 4. Vectores Deterministas Producto (`X x kappa`)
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
