**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_electric_motor_thermal.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `electric_motor_thermal` — Máquinas Elétricas — Temperatura Estacionária de Enrolamentos sob Convecção Forçada
- **Cabeçalho:** `formuladora_electric_motor_thermal.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 1161.5] K`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_electric_motor_thermal_step`), este modelo estático expõe também a função pura sem estado `formuladora_electric_motor_thermal_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_base` | `G_base` | `W/K` | `[13.3088, 30.045]` | Condutância térmica basal por convecção natural |
| `in_G_forced` | `G_forced` | `W/K` | `[8.84845, 24.0596]` | Condutância térmica nominal por convecção forçada |
| `in_I` | `I` | `A` | `[19.0632, 107.292]` | Corrente elétrica eficaz do enrolamento |
| `in_P_other` | `P_other` | `W` | `[32.3918, 285]` | Dissipação térmica auxiliar no núcleo e perdas mecânicas |
| `in_R_amb` | `R_amb` | `ohm` | `[0.100579, 0.343439]` | Resistência elétrica do enrolamento à temperatura ambiente |
| `in_T_amb` | `T_amb` | `K` | `[277.151, 316.627]` | Temperatura do ar ambiente de resfriamento |
| `in_alpha_R` | `alpha_R` | `1/K` | `[0.00376093, 0.00408973]` | Coeficiente térmico de resistência do enrolamento |
| `in_v_air` | `v_air` | `m/s` | `[0.376148, 6.12306]` | Velocidade medida do ar de resfriamento |
| `in_v_rated` | `v_rated` | `m/s` | `[1.98594, 5.09963]` | Velocidade nominal de referência do ar de resfriamento |
| **`out_T_w`** | `T_w` | `K` | *(saída)* | Temperatura estacionária do enrolamento do estator |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_electric_motor_thermal.h"

int main(void) {
    formuladora_electric_motor_thermal_state_t st;
    int q = -1;
    formuladora_electric_motor_thermal_init(&st, 328.24051);
    double y = formuladora_electric_motor_thermal_step(&st, 18.562168, 15.859757, 51.179722, 114.2631, 0.16297017, 309.00746, 0.0039378816, 1.4011417, 2.5833302, 1, false, &q);
    printf("y = %.9g [K] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | Saída `double` (64-bit) (`K`) | Saída `float` (32-bit) (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.073612` | `301.0736` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `327.946864` | `327.9468` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.776377` | `374.7764` |


### Variante Ultra-Compacta Sem Estado (`formuladora_electric_motor_thermal_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_electric_motor_thermal_fast(..., int *q)` para malhas internas FEM/CFD.
