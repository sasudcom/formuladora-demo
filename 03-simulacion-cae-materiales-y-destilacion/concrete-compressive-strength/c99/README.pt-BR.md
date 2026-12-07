**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_concrete_strength_uci165.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `concrete_strength_uci165` — Dosagem Industrial de Concretos — Resistência à Compressão (UCI 165)
- **Cabeçalho:** `formuladora_concrete_strength_uci165.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `07636db6bfcdbf6e5728422d0b12c61060bd2a9594513885c34adc5106893c03`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 8.275e+07] MPa`, código `3`).
- Política fora de faixa: **extrapolação avaliada com advertência** (`quality_code = 2` sinaliza extrapolação mantendo guardas FPU/domínio ativas em código `3`).
- Além da API com retenção (`formuladora_concrete_strength_uci165_step`), este modelo estático expõe também a função pura sem estado `formuladora_concrete_strength_uci165_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Age` | `Age` | `d` | `[0.5, 368.64]` | Idade de cura no ensaio de compressão |
| `in_Cement` | `Cement` | `kg/m**3` | `[97.74, 532.26]` | Dosagem de cimento Portland |
| `in_Fly_Ash` | `Fly Ash` | `kg/m**3` | `[0, 202.101]` | Dosagem de cinza volante |
| `in_Slag` | `Blast Furnace Slag` | `kg/m**3` | `[0, 362.994]` | Dosagem de escória de alto-forno |
| `in_Water` | `Water` | `kg/m**3` | `[120.548, 248.252]` | Dosagem de água de amassamento |
| **`out_Strength`** | `Strength` | `MPa` | *(saída)* | Resistência à compressão uniaxial |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_concrete_strength_uci165.h"

int main(void) {
    formuladora_concrete_strength_uci165_state_t st;
    int q = -1;
    formuladora_concrete_strength_uci165_init(&st, 32.96);
    double y = formuladora_concrete_strength_uci165_step(&st, 28, 149, 0, 236, 176, 1, false, &q);
    printf("y = %.9g [MPa] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Age` [d], `in_Cement` [kg/m**3], `in_Fly_Ash` [kg/m**3], `in_Slag` [kg/m**3], `in_Water` [kg/m**3]) | Saída `double` (64-bit) (`MPa`) | Saída `float` (32-bit) (`MPa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Age=3`, `in_Cement=212.5`, `in_Fly_Ash=100.4`, `in_Slag=0`, `in_Water=159.3` | `12.4727526` | `12.47276` |
| **P50** | `in_Age=28`, `in_Cement=149`, `in_Fly_Ash=0`, `in_Slag=236`, `in_Water=176` | `34.8516281` | `34.85163` |
| **P90** | `in_Age=90`, `in_Cement=380`, `in_Fly_Ash=0`, `in_Slag=0`, `in_Water=228` | `37.3604841` | `37.36048` |


### Variante Ultra-Compacta Sem Estado (`formuladora_concrete_strength_uci165_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_concrete_strength_uci165_fast(..., int *q)` para malhas internas FEM/CFD.
