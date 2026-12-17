**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ (Frota) — `formuladora_fleet_r5_eth_exp_compressors.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Cabeçalho:** `formuladora_fleet_r5_eth_exp_compressors.h` (ISO C99, `extern "C"`, zero `malloc`)
- **Política fora de faixa:** `hold`
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Portas de Entrada e Saída
| Arg C | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_p_suc` | `p_suc` | `bar` | `[0.4726, 45.2266]` | Compressor suction pressure |
| `in_p_dis` | `p_dis` | `bar` | `[2.1003, 95.1423]` | Pressão de descarga do compressor |
| `in_T_suc` | `T_suc` | `degC` | `[3.45, 102.09]` | Suction gas temperature at compressor inlet |
| **`out_eta_vol`** | `eta_vol` | `1` | *(saída)* | Measured compressor volumetric efficiency |

## 2. Parâmetros Latentes por Ativo (`formuladora_fleet_r5_eth_exp_compressors_asset_params_t`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 3. Exemplo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_fleet_r5_eth_exp_compressors.h"

int main(void) {
    formuladora_fleet_r5_eth_exp_compressors_state_t st;
    formuladora_fleet_r5_eth_exp_compressors_asset_params_t ap = formuladora_fleet_r5_eth_exp_compressors_default_params();
    ap.c_cl = 0.033843767;
    int q = -1;
    formuladora_fleet_r5_eth_exp_compressors_init(&st, 0.774);
    double y = formuladora_fleet_r5_eth_exp_compressors_step(&st, &ap, 3.0789, 16.1168, 86.27, false, 0.0, &q);
    printf("y = %.9g [1] (quality = %d)\n", y, q);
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
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional ou saída fora de `[-1.4922, 2.549] 1`; retém última saída válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parâmetro `kappa_m` fora da banda crível do prior; retém última saída válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilância contínua de discrepância residual* (`mse`, `> 2.2 * sigma`, warmup `20` ciclos): anomalia estrutural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fora da banda histórica observada porém dentro da banda autorizada; avalia normalmente com aviso. |

## 5. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`1`) | Saída 32-bit (`1`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_cl=0.0237747` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.607843798` | `0.6078438` |
| **K_MIN_P50** | `c_cl=0.0237747` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.822880503` | `0.8228805` |
| **K_MIN_P90** | `c_cl=0.0237747` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.833394101` | `0.8333942` |
| **K_MED_P10** | `c_cl=0.0338438` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.528719715` | `0.5287197` |
| **K_MED_P50** | `c_cl=0.0338438` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.781938069` | `0.7819381` |
| **K_MED_P90** | `c_cl=0.0338438` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.80885086` | `0.8088509` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
