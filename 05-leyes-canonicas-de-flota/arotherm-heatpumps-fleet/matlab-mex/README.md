**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía MATLAB / Simulink MEX (Flota) — `mex_formuladora_fleet_r1_heatpump_arotherm.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso / Case:** `r1_heatpump_arotherm` — Flota de bombas de calor aire-agua R290 en operación (15 unidades)
- **Archivos / Files:** `mex_formuladora_fleet_r1_heatpump_arotherm.c`, `formuladora_fleet_r1_heatpump_arotherm_matlab.m` (`../c99/formuladora_fleet_r1_heatpump_arotherm.h`)
- **SHA-256:** `36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
```matlab
run('formuladora_fleet_r1_heatpump_arotherm_matlab.m');
[y, q, shadow_ratio] = mex_formuladora_fleet_r1_heatpump_arotherm(2776.8, 30.17, 7.64, 5000, 0.270047);
% Optional online vigilancia continua de discrepancia residual:
% [y, q, shadow_ratio] = mex_formuladora_fleet_r1_heatpump_arotherm(2776.8, 30.17, 7.64, 5000, 0.270047, y_meas_plant);
```
- Soporta evaluación escalar (con estado persistente en lazos Simulink) y evaluación vectorizada `N x 1` (con `kappa_m` escalar para un activo o vectorial por fila para toda la flota), con manejo seguro de arreglos vacíos `[]`.

## 2. Entradas y Salida
| Entrada MEX | Variable | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_heat` | `Q_heat` | `W` | `[560.9, 7279]` | Mean thermal heating power delivered to hydronic circuit |
| `in_T_flow` | `T_flow` | `degC` | `[17.3, 54.18]` | Mean supply water flow temperature |
| `in_T_outside` | `T_outside` | `degC` | `[-8.48, 19.18]` | Mean outdoor ambient air temperature |
| `in_P_nom` | `P_nom` | `W` | `[5000, 10000]` | Nameplate rated thermal capacity of the heat pump unit |
| **`out_P_elec`** | `P_elec` | `W` | *(salida)* | Mean electrical power consumed by the heat pump unit |

## 3. Parámetros Latentes por Activo (`kappa_<campo>`)
| Parámetro `kappa_m` | Campo | Unid. SI | Banda Flota (aviso `8`) | Banda Retención (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_comp` | `c_comp` | `1` | `[0.231005, 0.40035]` | `[0.183531, 0.40035]` | `0.270047` |

## 4. Vectores Deterministas Producto (`X x kappa`)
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
