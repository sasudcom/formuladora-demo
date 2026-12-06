**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_centrifugal_pump_power.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `centrifugal_pump_power` — Bombas Centrífugas Industriais — Potência Elétrica de Acionamento
- **Cabeçalho:** `formuladora_centrifugal_pump_power.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `a38be65f55904b8c62b2f0f91aee8b103419a6896c3caebe53e1951cdd795baa`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 4.60542e+11] W`, código `3`).
- Política fora de faixa: **extrapolação avaliada com advertência** (`quality_code = 2` sinaliza extrapolação mantendo guardas FPU/domínio ativas em código `3`).
- Além da API com retenção (`formuladora_centrifugal_pump_power_step`), este modelo estático expõe também a função pura sem estado `formuladora_centrifugal_pump_power_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_D` | `D` | `m` | `[0.227449, 0.480383]` | Diâmetro do rotor |
| `in_Q` | `Q` | `m**3/s` | `[0.00429272, 0.709234]` | Vazão volumétrica na bomba |
| `in_delta_p` | `delta_p` | `Pa` | `[8062.97, 583181]` | Incremento de pressão na bomba |
| `in_mu` | `mu` | `Pa*s` | `[0.000486265, 0.00775513]` | Viscosidade dinâmica do fluido |
| `in_n` | `n` | `1/s` | `[19.6143, 58.3653]` | Frequência de rotação do eixo |
| `in_rho` | `rho` | `kg/m**3` | `[846.54, 1083.83]` | Massa específica do fluido |
| **`out_P_el`** | `P_el` | `W` | *(saída)* | Potência elétrica de acionamento |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_centrifugal_pump_power.h"

int main(void) {
    formuladora_centrifugal_pump_power_state_t st;
    int q = -1;
    formuladora_centrifugal_pump_power_init(&st, 16724.667);
    double y = formuladora_centrifugal_pump_power_step(&st, 0.27515807, 0.094909044, 142982.18, 0.0038454819, 53.736723, 945.28459, 1, false, &q);
    printf("y = %.9g [W] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_D` [m], `in_Q` [m**3/s], `in_delta_p` [Pa], `in_mu` [Pa*s], `in_n` [1/s], `in_rho` [kg/m**3]) | Saída `double` (64-bit) (`W`) | Saída `float` (32-bit) (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_D=0.28975801`, `in_Q=0.048114868`, `in_delta_p=37430.79`, `in_mu=0.0020111979`, `in_n=27.160059`, `in_rho=855.70278` | `2251.98447` | `2251.984` |
| **P50** | `in_D=0.27515807`, `in_Q=0.094909044`, `in_delta_p=142982.18`, `in_mu=0.0038454819`, `in_n=53.736723`, `in_rho=945.28459` | `17270.7409` | `17270.74` |
| **P90** | `in_D=0.36200592`, `in_Q=0.2977663`, `in_delta_p=281216.71`, `in_mu=0.0016534576`, `in_n=56.312182`, `in_rho=1026.983` | `115253.225` | `115253.2` |


### Variante Ultra-Compacta Sem Estado (`formuladora_centrifugal_pump_power_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_centrifugal_pump_power_fast(..., int *q)` para malhas internas FEM/CFD.
