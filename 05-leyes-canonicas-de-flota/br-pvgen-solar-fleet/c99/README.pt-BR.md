**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ (Frota) — `formuladora_fleet_r2_br_pvgen_solar.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Cabeçalho:** `formuladora_fleet_r2_br_pvgen_solar.h` (ISO C99, `extern "C"`, zero `malloc`)
- **Política fora de faixa:** `hold`
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Portas de Entrada e Saída
| Arg C | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_poa` | `G_poa` | `W/m**2` | `[80.0734, 1384.43]` | Plane-of-array solar irradiance |
| `in_A_array` | `A_array` | `m2` | `[6150.58, 31040.8]` | Total active PV module area of the plant |
| `in_P_nom` | `P_nom` | `W` | `[1e+06, 5e+06]` | Nameplate installed active AC power capacity of the plant |
| **`out_P_ac`** | `P_ac` | `W` | *(saída)* | Total plant active AC power output |

## 2. Parâmetros Latentes por Ativo (`formuladora_fleet_r2_br_pvgen_solar_asset_params_t`)
*Lei homogênea universal (`p_s = 0`): não há parâmetros locais por ativo; todas as unidades compartilham as constantes universais de classe.*

## 3. Exemplo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_fleet_r2_br_pvgen_solar.h"

int main(void) {
    formuladora_fleet_r2_br_pvgen_solar_state_t st;
    formuladora_fleet_r2_br_pvgen_solar_asset_params_t ap = formuladora_fleet_r2_br_pvgen_solar_default_params();
    /* Homogeneous law (p_s = 0) */
    int q = -1;
    formuladora_fleet_r2_br_pvgen_solar_init(&st, 1379505.1);
    double y = formuladora_fleet_r2_br_pvgen_solar_step(&st, &ap, 961.27995, 24602.308, 4000000, false, 0.0, &q);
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
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional ou saída fora de `[0, 2.89543e+07] W`; retém última saída válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parâmetro `kappa_m` fora da banda crível do prior; retém última saída válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilância contínua de discrepância residual* (`log_relative`, `> 2.2 * sigma`, warmup `20` ciclos): anomalia estrutural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fora da banda histórica observada porém dentro da banda autorizada; avalia normalmente com aviso. |

## 5. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
