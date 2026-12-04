**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_gas_turbine_co_kinetics.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão
- **Cabeçalho:** `formuladora_gas_turbine_co_kinetics.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `d13be89eaca8f30a87e9a0a01f1c3bd0b29ea76e536d75958c6c153f7161b37e`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[0, 264.616] mg/m3`, código `3`).
- Política fora de faixa: **retenção segura** (`quality_code = 2` congela `last_valid_out`).
- Além da API com retenção (`formuladora_gas_turbine_co_kinetics_step`), este modelo estático expõe também a função pura sem estado `formuladora_gas_turbine_co_kinetics_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura do ar ambiente na admissão do compressor |
| `in_TAT` | `TAT` | `degC` | `[512.068, 550.992]` | Temperatura de exaustão da turbina após expansão |
| `in_TEY` | `TEY` | `MWh` | `[99.4256, 175.354]` | Energia elétrica horária líquida gerada |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustão na entrada da turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(saída)* | Concentração mássica de monóxido de carbono (CO) na exaustão |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_gas_turbine_co_kinetics.h"

int main(void) {
    formuladora_gas_turbine_co_kinetics_state_t st;
    int q = -1;
    formuladora_gas_turbine_co_kinetics_init(&st, 1.5242);
    double y = formuladora_gas_turbine_co_kinetics_step(&st, 1016.4, 13.615, 550.16, 132.57, 1084.7, 3600, false, &q);
    printf("y = %.9g [mg/m3] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | Saída `double` (64-bit) (`mg/m3`) | Saída `float` (32-bit) (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |


### Variante Ultra-Compacta Sem Estado (`formuladora_gas_turbine_co_kinetics_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_gas_turbine_co_kinetics_fast(..., int *q)` para malhas internas FEM/CFD.
