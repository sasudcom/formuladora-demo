**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ (Frota) — `formuladora_fleet_r1_heatpump_arotherm.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso:** `r1_heatpump_arotherm` — Flota de bombas de calor aire-agua R290 en operación (15 unidades)
- **Cabeçalho:** `formuladora_fleet_r1_heatpump_arotherm.h` (ISO C99, `extern "C"`, zero `malloc`)
- **Política fora de faixa:** `hold`
- **SHA-256:** `36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de`

---

## 1. Portas de Entrada e Saída
| Arg C | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_heat` | `Q_heat` | `W` | `[560.9, 7279]` | Mean thermal heating power delivered to hydronic circuit |
| `in_T_flow` | `T_flow` | `degC` | `[17.3, 54.18]` | Mean supply water flow temperature |
| `in_T_outside` | `T_outside` | `degC` | `[-8.48, 19.18]` | Mean outdoor ambient air temperature |
| `in_P_nom` | `P_nom` | `W` | `[5000, 10000]` | Nameplate rated thermal capacity of the heat pump unit |
| **`out_P_elec`** | `P_elec` | `W` | *(saída)* | Mean electrical power consumed by the heat pump unit |

## 2. Parâmetros Latentes por Ativo (`formuladora_fleet_r1_heatpump_arotherm_asset_params_t`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_comp` | `c_comp` | `1` | `[0.231005, 0.40035]` | `[0.183531, 0.40035]` | `0.270047` |

## 3. Exemplo de Uso e Compilação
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

## 4. Códigos de Qualidade e vigilância contínua de discrepância residual (`quality_code`)
| Código | Estado | Ação |
| :---: | :--- | :--- |
| `0` | `OK` | Avaliação nominal válida. |
| `1` | `NAN_OR_INF_HOLD` | Entrada ou parâmetro `kappa_m` não finito (`NaN`/`Inf`); retém última saída válida. |
| `2` | `OUT_OF_RANGE` | Entrada fora da faixa treinada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional ou saída fora de `[0, 8120.42] W`; retém última saída válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parâmetro `kappa_m` fora da banda crível do prior; retém última saída válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilância contínua de discrepância residual* (`mse`, `> 2.2 * sigma`, warmup `20` ciclos): anomalia estrutural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fora da banda histórica observada porém dentro da banda autorizada; avalia normalmente com aviso. |

## 5. Vetores Determinísticos Produto (`X x kappa`)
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
