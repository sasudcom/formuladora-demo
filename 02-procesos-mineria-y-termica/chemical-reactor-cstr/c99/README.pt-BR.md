**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_chemical_reactor_cstr.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Indústria Química — Taxa Molar de Produção em Reator Contínuo CSTR
- **Cabeçalho:** `formuladora_chemical_reactor_cstr.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `fd001d852146d408f2fa77eac223d7e2afa6e080b656d47239f830357354e9ff`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 5.89815] mol/s`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_chemical_reactor_cstr_step`), este modelo estático expõe também a função pura sem estado `formuladora_chemical_reactor_cstr_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Concentração molar do reagente na entrada |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Vazão volumétrica de alimentação líquida |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Temperatura interna do líquido no reator |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Volume ativo de retenção líquida no vaso |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(saída)* | Taxa molar líquida de geração de produto |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_chemical_reactor_cstr.h"

int main(void) {
    formuladora_chemical_reactor_cstr_state_t st;
    int q = -1;
    formuladora_chemical_reactor_cstr_init(&st, 0.2433);
    double y = formuladora_chemical_reactor_cstr_step(&st, 249.312, 64.1818, 109.429, 1.0688, 1, false, &q);
    printf("y = %.9g [mol/s] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Saída `double` (64-bit) (`mol/s`) | Saída `float` (32-bit) (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234068` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122798` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625737` | `0.5126257` |


### Variante Ultra-Compacta Sem Estado (`formuladora_chemical_reactor_cstr_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_chemical_reactor_cstr_fast(..., int *q)` para malhas internas FEM/CFD.
