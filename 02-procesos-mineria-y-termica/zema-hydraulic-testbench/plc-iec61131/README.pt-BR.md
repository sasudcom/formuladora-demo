**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração PLC / CODESYS (IEC 61131-3) — `FB_FM_ZemaHydraulicTestbench.st`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Bancada Hidráulica Física ZeMA — Ciclo Completo e Extrapolação sob Vazamento Interno + Falha Térmica
- **Bloco Funcional:** `FB_FM_ZemaHydraulicTestbench` (`FB_FM_ZemaHydraulicTestbench.st`)
- **Impressão Digital SHA-256 do Dossiê:** `7aae53bd0a8130122868e2d9aa2e3fcbdf74c7cdfae07fa2bf6156e526d686f4`

---

## 1. Visão Geral e Requisitos de Execução
- **Modelo Algébrico Estático:** sem dependência de histórico dinâmico; mantém `rLastValidOut` apenas para retenção segura em caso de falha de leitura.
- **Precisão Numérica:** Compatível com `REAL` (32 bits) caso o CLP não suporte `LREAL` (erro relativo máximo `< 0,1%`).

## 2. Mapeamento de Portas e Faixas Validadas
| Porta ST | Variável Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Pressão de recalque da bomba hidráulica principal |
| `in_Q_cool` | `Q_cool` | `L/min` | `[8.9998, 10.2288]` | Vazão volumétrica do circuito secundário de resfriamento |
| **`out_P_elec`** | `P_elec` | `W` | *(saída)* | Potência elétrica ativa do motor de acionamento da bomba |

## 3. Importação no CODESYS 3.5 / TwinCAT 3
1. No projeto CODESYS / TwinCAT, clique com o botão direito em **Application -> Add Object -> POU (Structured Text)** ou importe diretamente o arquivo `FB_FM_ZemaHydraulicTestbench.st`.
2. Instancie `fbModel : FB_FM_ZemaHydraulicTestbench;` no programa cíclico (`PLC_PRG`) e conecte as variáveis físicas já escalonadas nas unidades indicadas na tabela acima.
3. Conecte `rDtScan_s` ao período real da *Task* cíclica em segundos (`1`). Use `xReset := TRUE` por um ciclo apenas quando desejar reinicializar estados dinâmicos.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_ZemaHydraulicTestbench;
END_VAR

fbModel(
    in_P_pump := 155.875, in_Q_cool := 10.1502,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Saída: fbModel.out_P_elec | Validade: fbModel.xValid | Código: fbModel.iQualityCode *)
```

## 4. Códigos de Diagnóstico (`iQualityCode`)
| Código | Significado | Ação do Bloco |
| :---: | :--- | :--- |
| `0` | `OK` | Cálculo nominal válido (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada não finita (`NaN`/`Inf`); retém última saída válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fora da faixa validada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda interna FPU acionada ou saída fora da faixa de sanidade (`[0, 6944.41] W`); retém última saída válida. |

## 5. Vetores de Verificação Determinística (Comissionamento)
| Quantil | Entradas de Engenharia (`in_P_pump` [bar], `in_Q_cool` [L/min]) | Saída 64-bit `LREAL` (`W`) | Saída 32-bit `REAL` (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_Q_cool=9.71975` | `2339.38024` | `2339.38` |
| **P50** | `in_P_pump=156.2591`, `in_Q_cool=10.17257` | `2483.85246` | `2483.852` |
| **P90** | `in_P_pump=191.4866`, `in_Q_cool=10.16547` | `2950.73574` | `2950.735` |
