**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração PLC / CODESYS (IEC 61131-3) — `FB_FM_CombinedCyclePlant.st`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `combined_cycle_plant` — Usina Termelétrica de Ciclo Combinado — Potência Líquida Horária (UCI 294)
- **Bloco Funcional:** `FB_FM_CombinedCyclePlant` (`FB_FM_CombinedCyclePlant.st`)
- **Impressão Digital SHA-256 do Dossiê:** `deba3fcec88a9625eee071f4744f5eefc1bd4ba2360b96c0d88552802678b1d9`

---

## 1. Visão Geral e Requisitos de Execução
- **Modelo Algébrico Estático:** sem dependência de histórico dinâmico; mantém `rLastValidOut` apenas para retenção segura em caso de falha de leitura.
- **Precisão Numérica:** Compatível com `REAL` (32 bits) caso o CLP não suporte `LREAL` (erro relativo máximo `< 0,1%`).

## 2. Mapeamento de Portas e Faixas Validadas
| Porta ST | Variável Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[992.708, 1033.7]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[1.5036, 32.7564]` | Temperatura do ar ambiente |
| `in_RH` | `RH` | `percent` | `[28.0965, 100.16]` | Umidade relativa ambiente |
| `in_V` | `V` | `cmHg` | `[24.8111, 80.7989]` | Pressão de vácuo de exaustão da turbina a vapor |
| **`out_PE`** | `PE` | `MW` | *(saída)* | Potência elétrica líquida horária gerada |

## 3. Importação no CODESYS 3.5 / TwinCAT 3
1. No projeto CODESYS / TwinCAT, clique com o botão direito em **Application -> Add Object -> POU (Structured Text)** ou importe diretamente o arquivo `FB_FM_CombinedCyclePlant.st`.
2. Instancie `fbModel : FB_FM_CombinedCyclePlant;` no programa cíclico (`PLC_PRG`) e conecte as variáveis físicas já escalonadas nas unidades indicadas na tabela acima.
3. Conecte `rDtScan_s` ao período real da *Task* cíclica em segundos (`1`). Use `xReset := TRUE` por um ciclo apenas quando desejar reinicializar estados dinâmicos.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_CombinedCyclePlant;
END_VAR

fbModel(
    in_AP := 1013.45, in_AT := 18.68, in_RH := 76.95, in_V := 48.78,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Saída: fbModel.out_PE | Validade: fbModel.xValid | Código: fbModel.iQualityCode *)
```

## 4. Códigos de Diagnóstico (`iQualityCode`)
| Código | Significado | Ação do Bloco |
| :---: | :--- | :--- |
| `0` | `OK` | Cálculo nominal válido (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada não finita (`NaN`/`Inf`); retém última saída válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fora da faixa validada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda interna FPU acionada ou saída fora da faixa de sanidade (`[0, 873.26] MW`); retém última saída válida. |

## 5. Vetores de Verificação Determinística (Comissionamento)
| Quantil | Entradas de Engenharia (`in_AP` [mbar], `in_AT` [degC], `in_RH` [percent], `in_V` [cmHg]) | Saída 64-bit `LREAL` (`MW`) | Saída 32-bit `REAL` (`MW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1011.73`, `in_AT=23.7`, `in_RH=73.18`, `in_V=69.23` | `441.295052` | `441.295` |
| **P50** | `in_AP=1012.89`, `in_AT=19.4`, `in_RH=75.53`, `in_V=49.69` | `454.518017` | `454.518` |
| **P90** | `in_AP=1016.54`, `in_AT=10.93`, `in_RH=90.56`, `in_V=39.16` | `473.277914` | `473.278` |
