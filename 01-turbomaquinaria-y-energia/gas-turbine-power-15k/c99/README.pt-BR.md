**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_gas_turbine_power_15k.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)
- **Cabeçalho:** `formuladora_gas_turbine_power_15k.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `56e29a3dda225a40ae2f67930111b7fe4df41e56ef3e3f46687e7a2b82200530`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 546.81] MWh`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_gas_turbine_power_15k_step`), este modelo estático expõe também a função pura sem estado `formuladora_gas_turbine_power_15k_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura do ar ambiente |
| `in_CDP` | `CDP` | `bar` | `[9.82334, 15.1331]` | Pressão de descarga do compressor |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de entrada da turbina |
| **`out_TEY`** | `TEY` | `MWh` | *(saída)* | Energia elétrica horária gerada |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_gas_turbine_power_15k.h"

int main(void) {
    formuladora_gas_turbine_power_15k_state_t st;
    int q = -1;
    formuladora_gas_turbine_power_15k_init(&st, 133.77);
    double y = formuladora_gas_turbine_power_15k_step(&st, 1016, 27.628, 12.274, 1094, 3600, false, &q);
    printf("y = %.9g [MWh] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Saída `double` (64-bit) (`MWh`) | Saída `float` (32-bit) (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.381476` | `110.3815` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.716863` | `134.7169` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.189008` | `159.189` |


### Variante Ultra-Compacta Sem Estado (`formuladora_gas_turbine_power_15k_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_gas_turbine_power_15k_fast(..., int *q)` para malhas internas FEM/CFD.
