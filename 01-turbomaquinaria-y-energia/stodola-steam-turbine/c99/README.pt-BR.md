**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_stodola_steam_turbine.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `stodola_steam_turbine` — Turbomáquinas Térmicas — Descarga Compressível Elíptica com Estrangulamento (Lei de Stodola)
- **Cabeçalho:** `formuladora_stodola_steam_turbine.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `4be902b4468c200802a88bdb610b11fec580952d475dc2cd0e0c107a5e02c6dc`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 69.8608] kg/s`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_stodola_steam_turbine_step`), este modelo estático expõe também a função pura sem estado `formuladora_stodola_steam_turbine_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `Pa` | `[390042, 1.6048e+06]` | Canal anónimo x1 |
| `in_x2` | `x2` | `Pa` | `[43859.5, 1.26563e+06]` | Canal anónimo x2 |
| `in_x3` | `x3` | `kg/m3` | `[3.4013, 14.1031]` | Canal anónimo x3 |
| `in_x4` | `x4` | `m2` | `[0.000765893, 0.00452802]` | Canal anónimo x4 |
| **`out_y`** | `y` | `kg/s` | *(saída)* | Objetivo anónimo y |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_stodola_steam_turbine.h"

int main(void) {
    formuladora_stodola_steam_turbine_state_t st;
    int q = -1;
    formuladora_stodola_steam_turbine_init(&st, 3.4436868);
    double y = formuladora_stodola_steam_turbine_step(&st, 436297.43, 351468.01, 9.7164864, 0.0041355656, 1, false, &q);
    printf("y = %.9g [kg/s] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | Saída `double` (64-bit) (`kg/s`) | Saída `float` (32-bit) (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |


### Variante Ultra-Compacta Sem Estado (`formuladora_stodola_steam_turbine_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_stodola_steam_turbine_fast(..., int *q)` para malhas internas FEM/CFD.
