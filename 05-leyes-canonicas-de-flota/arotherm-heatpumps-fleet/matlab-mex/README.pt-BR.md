**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX (Frota) — `mex_formuladora_fleet_r1_heatpump_arotherm.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r1_heatpump_arotherm` — Flota de bombas de calor aire-agua R290 en operación (15 unidades)
- **Archivos / Files:** `mex_formuladora_fleet_r1_heatpump_arotherm.c`, `formuladora_fleet_r1_heatpump_arotherm_matlab.m` (`../c99/formuladora_fleet_r1_heatpump_arotherm.h`)
- **SHA-256:** `36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de`

---

## 1. Compilação e Autoverificação no MATLAB / GNU Octave
```matlab
run('formuladora_fleet_r1_heatpump_arotherm_matlab.m');
[y, q, shadow_ratio] = mex_formuladora_fleet_r1_heatpump_arotherm(2776.8, 30.17, 7.64, 5000, 0.270047);
% Optional online vigilância contínua de discrepância residual:
% [y, q, shadow_ratio] = mex_formuladora_fleet_r1_heatpump_arotherm(2776.8, 30.17, 7.64, 5000, 0.270047, y_meas_plant);
```
- Suporta avaliação escalar (com estado persistente em malhas Simulink) e avaliação vetorial `N x 1` (com `kappa_m` escalar para um ativo ou vetorial por linha para toda a frota), com tratamento seguro de matrizes vazias `[]`.

## 2. Entradas e Saída
| Entrada MEX | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_heat` | `Q_heat` | `W` | `[560.9, 7279]` | Mean thermal heating power delivered to hydronic circuit |
| `in_T_flow` | `T_flow` | `degC` | `[17.3, 54.18]` | Mean supply water flow temperature |
| `in_T_outside` | `T_outside` | `degC` | `[-8.48, 19.18]` | Mean outdoor ambient air temperature |
| `in_P_nom` | `P_nom` | `W` | `[5000, 10000]` | Nameplate rated thermal capacity of the heat pump unit |
| **`out_P_elec`** | `P_elec` | `W` | *(saída)* | Mean electrical power consumed by the heat pump unit |

## 3. Parâmetros Latentes por Ativo (`kappa_<campo>`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_comp` | `c_comp` | `1` | `[0.231005, 0.40035]` | `[0.183531, 0.40035]` | `0.270047` |

## 4. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_comp=0.231005` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `436.633048` | `436.6331` |
| **K_MIN_P50** | `c_comp=0.231005` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `577.26194` | `577.2621` |
| **K_MIN_P90** | `c_comp=0.231005` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `872.080283` | `872.0811` |
| **K_MED_P10** | `c_comp=0.270047` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `473.22607` | `473.2261` |
| **K_MED_P50** | `c_comp=0.270047` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `628.018128` | `628.0183` |
| **K_MED_P90** | `c_comp=0.270047` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `958.326705` | `958.3276` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
