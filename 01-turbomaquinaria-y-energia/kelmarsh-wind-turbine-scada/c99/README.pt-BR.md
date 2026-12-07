**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_kelmarsh_wind_scada.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Cabeçalho:** `formuladora_kelmarsh_wind_scada.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `ccc113ab043311e77d404a92410eb43750772e9bc42d42bfe32f31aef757cbad`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 11012.5] kW`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_kelmarsh_wind_scada_step`), este modelo estático expõe também a função pura sem estado `formuladora_kelmarsh_wind_scada_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | Temperatura do ar ambiente externo na nacele |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Velocidade horizontal do vento no anemômetro da nacele |
| **`out_P_act`** | `P_act` | `kW` | *(saída)* | Potência elétrica ativa nos terminais do aerogerador |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_kelmarsh_wind_scada.h"

int main(void) {
    formuladora_kelmarsh_wind_scada_state_t st;
    int q = -1;
    formuladora_kelmarsh_wind_scada_init(&st, 494.45598);
    double y = formuladora_kelmarsh_wind_scada_step(&st, 15.04, 6.06016, 600, false, &q);
    printf("y = %.9g [kW] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_T_amb` [degC], `in_v_wind` [m/s]) | Saída `double` (64-bit) (`kW`) | Saída `float` (32-bit) (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `112.144922` | `112.1449` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `454.838531` | `454.8385` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1291.07362` | `1291.074` |


### Variante Ultra-Compacta Sem Estado (`formuladora_kelmarsh_wind_scada_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_kelmarsh_wind_scada_fast(..., int *q)` para malhas internas FEM/CFD.
