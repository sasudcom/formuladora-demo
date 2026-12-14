**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_combined_cycle_plant.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `combined_cycle_plant` — Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)
- **Cabeçalho:** `formuladora_combined_cycle_plant.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `727df5ebf247a323c4ef6ff2c0a656086feaafc70af633ba5f1d7b5d5ba0433c`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 873.26] MW`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_combined_cycle_plant_step`), este modelo estático expõe também a função pura sem estado `formuladora_combined_cycle_plant_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura do ar ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Umidade relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Pressão de vácuo de exaustão da turbina a vapor |
| **`out_PE`** | `PE` | `MW` | *(saída)* | Potência elétrica líquida horária gerada |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_combined_cycle_plant.h"

int main(void) {
    formuladora_combined_cycle_plant_state_t st;
    int q = -1;
    formuladora_combined_cycle_plant_init(&st, 455.6);
    double y = formuladora_combined_cycle_plant_step(&st, 1012.89, 19.4, 75.53, 49.69, 1, false, &q);
    printf("y = %.9g [MW] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Saída `double` (64-bit) (`MW`) | Saída `float` (32-bit) (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.544666` | `441.5446` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.95096` | `454.951` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.199047` | `473.199` |


### Variante Ultra-Compacta Sem Estado (`formuladora_combined_cycle_plant_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_combined_cycle_plant_fast(..., int *q)` para malhas internas FEM/CFD.
