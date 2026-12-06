**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração PLC / CODESYS (IEC 61131-3) — `FB_FM_TransientThermalInertia.st`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `transient_thermal_inertia` — Sistemas Térmicos — Acumulação Térmica Transitória com Inércia Dinâmica
- **Bloco Funcional:** `FB_FM_TransientThermalInertia` (`FB_FM_TransientThermalInertia.st`)
- **Impressão Digital SHA-256 do Dossiê:** `d2a69325204168a5c656be0a4107eb5fb323b38918630eb6ebccbb46fe45796c`

---

## 1. Visão Geral e Requisitos de Execução
- **Modelo Dinâmico com Memória (`rDtScan_s = 5 s`):** este bloco utiliza estados internos causais (`FIFO` circular `O(1)` e/ou filtro `ZOH`). Execute o bloco em tarefa cíclica determinística com `rDtScan_s = 5 s` (`±5%` de tolerância em canais com tempo morto; desvios maiores acionam `iQualityCode = 4`).
- **Precisão Numérica:** Compatível com `REAL` (32 bits) caso o CLP não suporte `LREAL` (erro relativo máximo `< 0,1%`).

## 2. Mapeamento de Portas e Faixas Validadas
| Porta ST | Variável Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `K` | `[291.41, 300.59]` | Canal anónimo x1 |
| `in_x2` | `x2` | `W` | `[602.144, 16710.9]` | Canal anónimo x2 |
| `in_x3` | `x3` | `W/K` | `[194.656, 204.212]` | Canal anónimo x3 |
| **`out_y`** | `y` | `K` | *(saída)* | Objetivo anónimo y |

## 3. Importação no CODESYS 3.5 / TwinCAT 3
1. No projeto CODESYS / TwinCAT, clique com o botão direito em **Application -> Add Object -> POU (Structured Text)** ou importe diretamente o arquivo `FB_FM_TransientThermalInertia.st`.
2. Instancie `fbModel : FB_FM_TransientThermalInertia;` no programa cíclico (`PLC_PRG`) e conecte as variáveis físicas já escalonadas nas unidades indicadas na tabela acima.
3. Conecte `rDtScan_s` ao período real da *Task* cíclica em segundos (`5`). Use `xReset := TRUE` por um ciclo apenas quando desejar reinicializar estados dinâmicos.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_TransientThermalInertia;
END_VAR

fbModel(
    in_x1 := 296.314, in_x2 := 6149.06, in_x3 := 199.931,
    rDtScan_s := 5,
    xReset := FALSE
);
(* Saída: fbModel.out_y | Validade: fbModel.xValid | Código: fbModel.iQualityCode *)
```

## 4. Códigos de Diagnóstico (`iQualityCode`)
| Código | Significado | Ação do Bloco |
| :---: | :--- | :--- |
| `0` | `OK` | Cálculo nominal válido (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada não finita (`NaN`/`Inf`) ou `rDtScan_s <= 0`; retém última saída válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fora da faixa validada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda interna FPU acionada ou saída fora da faixa de sanidade (`[0, 738.104] K`); retém última saída válida. |

## 5. Vetores de Verificação Determinística (Comissionamento)
| Quantil | Entradas de Engenharia (`in_x1` [K], `in_x2` [W], `in_x3` [W/K]) | Saída 64-bit `LREAL` (`K`) | Saída 32-bit `REAL` (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=298.64503`, `in_x2=769.80715`, `in_x3=198.95479` | `302.543315` | `302.5433` |
| **P50** | `in_x1=294.31427`, `in_x2=14694.587`, `in_x3=200.5837` | `367.454396` | `367.4544` |
| **P90** | `in_x1=297.68573`, `in_x2=11519.462`, `in_x3=200.18789` | `355.143804` | `355.1438` |

### Sequência Dinâmica de Comissionamento (Degrau `P10 -> P90`, `dt = 5 s`)
| Ciclo `k` | `reset` | Perfil de Entrada | Saída Esperada 64-bit (`K`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `302.543315` |
| `1` | `FALSE` | `P90` | `304.623899` |
| `2` | `FALSE` | `P90` | `307.543288` |
| `3` | `FALSE` | `P90` | `310.293974` |
| `4` | `FALSE` | `P90` | `312.885707` |
