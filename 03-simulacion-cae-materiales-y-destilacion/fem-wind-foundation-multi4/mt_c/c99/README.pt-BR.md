**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_fem_wind_foundation_mt_c.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mt_c` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mt_c
- **Cabeçalho:** `formuladora_fem_wind_foundation_mt_c.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `aa3dbeef963d17b25991d7a31eebc6b6d08fd3118a19ac947a59c8a65f3fa229`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[-1.0203e+06, 4.31276e+06] MN*m/m`, código `3`).
- Política fora de faixa: **extrapolação avaliada com advertência** (`quality_code = 2` sinaliza extrapolação mantendo guardas FPU/domínio ativas em código `3`).
- Além da API com retenção (`formuladora_fem_wind_foundation_mt_c_step`), este modelo estático expõe também a função pura sem estado `formuladora_fem_wind_foundation_mt_c_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diâmetro inferior da sapata circular |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espessura da borda perimetral da sapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura da zona tronco-cônica da sapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical da torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidade da carga de tombamento (M/N) |
| **`out_Mt_c`** | `Mt_c` | `MN*m/m` | *(saída)* | Momento fletor tangencial máximo por unidade de largura (face comprimida) |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_fem_wind_foundation_mt_c.h"

int main(void) {
    formuladora_fem_wind_foundation_mt_c_state_t st;
    int q = -1;
    formuladora_fem_wind_foundation_mt_c_init(&st, 1.1016659);
    double y = formuladora_fem_wind_foundation_mt_c_step(&st, 17, 1.6, 1, 2000, 18, 1, false, &q);
    printf("y = %.9g [MN*m/m] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m]) | Saída `double` (64-bit) (`MN*m/m`) | Saída `float` (32-bit) (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=23`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=0` | `0.0272733346` | `0.02727334` |
| **P50** | `in_Dbot=17`, `in_H1=1.6`, `in_H2=1`, `in_N=2000`, `in_ecc=18` | `1.06260238` | `1.062602` |
| **P90** | `in_Dbot=23`, `in_H1=1.2`, `in_H2=2`, `in_N=2000`, `in_ecc=26` | `1.72831301` | `1.728313` |


### Variante Ultra-Compacta Sem Estado (`formuladora_fem_wind_foundation_mt_c_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_fem_wind_foundation_mt_c_fast(..., int *q)` para malhas internas FEM/CFD.
