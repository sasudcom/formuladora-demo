**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração ISO C99 / C++ — `formuladora_fem_wind_foundation_mr_t.h`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `fem_wind_foundation_mr_t` — Simulação CAE / Elementos Finitos — Momentos Fletores Acoplados em Sapata Eólica Circular — Mr_t
- **Cabeçalho:** `formuladora_fem_wind_foundation_mr_t.h` (somente `<math.h>`, `<stdbool.h>`, `<stddef.h>`, compatível `extern "C"`)
- **Impressão Digital SHA-256 do Dossiê:** `b48e625b10a9ef2895f2017cdd2a85dbe29ebb4954c090a43034a7c4ae96eda3`

---

## 1. Arquitetura e Segurança de Ponteiros
- Zero alocação dinâmica (`malloc` inexistente); seguro para firmware embarcado, *gateways* industriais Linux, extensões MATLAB/Simulink MEX e bibliotecas Python `ctypes`.
- Proteção integral contra ponteiros nulos (`state == NULL` retorna valor seguro com código `5`; `quality_code == NULL` é aceito com segurança em todas as ramificações) e envoltória de sanidade da saída (`[-5.36615e+06, 1.25165e+06] MN*m/m`, código `3`).
- Política fora de faixa: **extrapolação avaliada com advertência** (`quality_code = 2` sinaliza extrapolação mantendo guardas FPU/domínio ativas em código `3`).
- Além da API com retenção (`formuladora_fem_wind_foundation_mr_t_step`), este modelo estático expõe também a função pura sem estado `formuladora_fem_wind_foundation_mr_t_eval(...)`.

## 2. Argumentos de Entrada e Saída
| Argumento C | Tag Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Dbot` | `Dbot` | `m` | `[16.94, 23.06]` | Diâmetro inferior da sapata circular |
| `in_Esoil` | `Esoil` | `MPa` | `[24.0645, 119.487]` | Módulo de elasticidade do solo de fundação |
| `in_H1` | `H1` | `m` | `[0.792, 1.608]` | Espessura da borda perimetral da sapata |
| `in_H2` | `H2` | `m` | `[0.99, 2.01]` | Altura da zona tronco-cônica da sapata |
| `in_N` | `N` | `kN` | `[1976.09, 4414.74]` | Carga axial vertical da torre eólica |
| `in_ecc` | `ecc` | `m` | `[0, 26.26]` | Excentricidade da carga de tombamento (M/N) |
| `in_gammaG` | `gammaG` | `1` | `[0.898, 1.102]` | Fator parcial de peso próprio permanente |
| **`out_Mr_t`** | `Mr_t` | `MN*m/m` | *(saída)* | Momento fletor radial máximo por unidade de largura (face tracionada) |

## 3. Exemplo Mínimo de Uso e Compilação
```c
#include <stdio.h>
#include "formuladora_fem_wind_foundation_mr_t.h"

int main(void) {
    formuladora_fem_wind_foundation_mr_t_state_t st;
    int q = -1;
    formuladora_fem_wind_foundation_mr_t_init(&st, -1.3497295);
    double y = formuladora_fem_wind_foundation_mr_t_step(&st, 23, 25, 0.8, 1.5, 2000, 18, 0.9, 1, false, &q);
    printf("y = %.9g [MN*m/m] (quality = %d)\n", y, q);
    return 0;
}
```
Compilação Linux / GCC / Clang (ou biblioteca compartilhada para `ctypes` / Simulink C Caller):
```bash
gcc -std=c99 -O2 -Wall -Wextra -Werror main.c -lm -o app
```

## 4. Vetores de Verificação Determinística
| Quantil | Entradas (`in_Dbot` [m], `in_Esoil` [MPa], `in_H1` [m], `in_H2` [m], `in_N` [kN], `in_ecc` [m], `in_gammaG` [1]) | Saída `double` (64-bit) (`MN*m/m`) | Saída `float` (32-bit) (`MN*m/m`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Dbot=20.87429`, `in_Esoil=70.29283`, `in_H1=0.93847`, `in_H2=1.90523`, `in_N=3509.7992`, `in_ecc=18.15044`, `in_gammaG=1.08364` | `-2.48845362` | `-2.488454` |
| **P50** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1.5`, `in_N=2000`, `in_ecc=18`, `in_gammaG=0.9` | `-1.56568808` | `-1.565688` |
| **P90** | `in_Dbot=23`, `in_Esoil=25`, `in_H1=0.8`, `in_H2=1`, `in_N=2000`, `in_ecc=0`, `in_gammaG=0.9` | `0.185310327` | `0.1853103` |


### Variante Ultra-Compacta Sem Estado (`formuladora_fem_wind_foundation_mr_t_lean.h`)
Inclui também o cabeçalho minimalista `< 2 KB` com `formuladora_fem_wind_foundation_mr_t_fast(..., int *q)` para malhas internas FEM/CFD.
