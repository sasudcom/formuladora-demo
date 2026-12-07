**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_pipe_pressure_drop.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `pipe_pressure_drop` — Tubulações Industriais — Perda de Carga em Linhas de Processo
- **Cabeçalho:** `formuladora_pipe_pressure_drop.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `e0ca27a7c428cfb89ccce78674101e1b67b0038a0a6cdd51768a47497031e9f4`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 3.38374e+11] Pa`, código `3`).
- Política fora de faixa: **extrapolação avaliada com advertência** (`quality_code = 2` sinaliza extrapolação mantendo guardas FPU/domínio ativas em código `3`).
- Além da API com retenção (`formuladora_pipe_pressure_drop_step`), este modelo estático expõe também a função pura sem estado `formuladora_pipe_pressure_drop_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.0820927, 0.199319]` | Diâmetro interno da tubulação |
| `in_L` | `L` | `m` | `[59.8831, 236.807]` | Comprimento do trecho de tubulação |
| `in_Q` | `Q` | `m**3/s` | `[0.00236067, 0.124064]` | Vazão volumétrica |
| `in_epsilon` | `epsilon` | `m` | `[4.96346e-06, 0.000401615]` | Altura de rugosidade absoluta da parede da tubulação |
| `in_mu` | `mu` | `Pa*s` | `[0.000526163, 0.00536211]` | Viscosidade dinâmica do fluido |
| `in_rho` | `rho` | `kg/m**3` | `[876.771, 1065.91]` | Massa específica do fluido |
| **`out_delta_p`** | `delta_p` | `Pa` | *(saída)* | Perda de carga ao longo da tubulação |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_pipe_pressure_drop.h"

int main(void) {
    formuladora_pipe_pressure_drop_state_t st;
    int q = -1;
    formuladora_pipe_pressure_drop_init(&st, 36191.179);
    double y = formuladora_pipe_pressure_drop_step(&st, 0.17214983, 80.546088, 0.072166053, 1.8515309e-05, 0.00411156, 899.96863, 1, false, &q);
    printf("y = %.9g [Pa] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_D` [m], `in_L` [m], `in_Q` [m**3/s], `in_epsilon` [m], `in_mu` [Pa*s], `in_rho` [kg/m**3]) | Saída `double` (64-bit) (`Pa`) | Saída `float` (32-bit) (`Pa`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.011550758`, `in_epsilon=3.7035593e-05`, `in_mu=0.00090282183`, `in_rho=942.44496` | `7165.06104` | `7165.062` |
| **P50** | `in_D=0.17214983`, `in_L=80.546088`, `in_Q=0.072166053`, `in_epsilon=1.8515309e-05`, `in_mu=0.00411156`, `in_rho=899.96863` | `36746.4208` | `36746.41` |
| **P90** | `in_D=0.14500255`, `in_L=235.07238`, `in_Q=0.052352309`, `in_epsilon=3.7035593e-05`, `in_mu=0.0011733231`, `in_rho=1015.4257` | `135238.554` | `135238.6` |


### Variante Ultra-Compacta Sem Estado (`formuladora_pipe_pressure_drop_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_pipe_pressure_drop_fast(..., int *q)` para malhas internas FEM/CFD.
