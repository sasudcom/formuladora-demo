**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía MATLAB / Simulink MEX (Flota) — `mex_formuladora_fleet_r4_penmanshiel_full.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso / Case:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Archivos / Files:** `mex_formuladora_fleet_r4_penmanshiel_full.c`, `formuladora_fleet_r4_penmanshiel_full_matlab.m` (`../c99/formuladora_fleet_r4_penmanshiel_full.h`)
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
```matlab
run('formuladora_fleet_r4_penmanshiel_full_matlab.m');
[y, q, shadow_ratio] = mex_formuladora_fleet_r4_penmanshiel_full(7.34, 10.04, -0.481769);
% Optional online vigilancia continua de discrepancia residual:
% [y, q, shadow_ratio] = mex_formuladora_fleet_r4_penmanshiel_full(7.34, 10.04, -0.481769, y_meas_plant);
```
- Soporta evaluación escalar (con estado persistente en lazos Simulink) y evaluación vectorizada `N x 1` (con `kappa_m` escalar para un activo o vectorial por fila para toda la flota), con manejo seguro de arreglos vacíos `[]`.

## 2. Entradas y Salida
| Entrada MEX | Variable | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_v_wind` | `v_wind` | `m/s` | `[3.5, 21.81]` | Velocidad horizontal de viento en anemómetro de góndola |
| `in_T_amb` | `T_amb` | `degC` | `[-2.99, 28.24]` | Temperatura del aire ambiente exterior en góndola |
| **`out_P_act`** | `P_act` | `kW` | *(salida)* | Potencia eléctrica activa en bornes del aerogenerador |

## 3. Parámetros Latentes por Activo (`kappa_<campo>`)
| Parámetro `kappa_m` | Campo | Unid. SI | Banda Flota (aviso `8`) | Banda Retención (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 4. Vectores Deterministas Producto (`X x kappa`)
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
