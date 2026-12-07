**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_mining_slurry_tms.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `mining_slurry_tms` — Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)
- **Cabeçalho:** `formuladora_mining_slurry_tms.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `d2a2ac134fb80d413904bfc4f007b602a0200179072b071330717859f70f4b52`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 6408.56] t/h`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_mining_slurry_tms_step`), este modelo estático expõe também a função pura sem estado `formuladora_mining_slurry_tms_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Vazão volumétrica de polpa |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Pressão diferencial em laço vertical compensada por água |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Perda de carga por atrito em trecho horizontal |
| **`out_TMS`** | `TMS` | `t/h` | *(saída)* | Tonelagem mássica horária de sólidos secos |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_mining_slurry_tms.h"

int main(void) {
    formuladora_mining_slurry_tms_state_t st;
    int q = -1;
    formuladora_mining_slurry_tms_init(&st, 398.32575);
    double y = formuladora_mining_slurry_tms_step(&st, 1077.472, 7.41057, 5.19248, 1, false, &q);
    printf("y = %.9g [t/h] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Saída `double` (64-bit) (`t/h`) | Saída `float` (32-bit) (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1658` |


### Variante Ultra-Compacta Sem Estado (`formuladora_mining_slurry_tms_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_mining_slurry_tms_fast(..., int *q)` para malhas internas FEM/CFD.
