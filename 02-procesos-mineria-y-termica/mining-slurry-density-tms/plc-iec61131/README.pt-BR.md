**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração PLC / CODESYS (IEC 61131-3) — `FB_Formuladora_MiningSlurryTms.st`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `mining_slurry_tms` — Mineração / Concentradora — Tonelagem Seca de Sólidos em Polpa sem Fonte Nuclear (TMS)
- **Bloco Funcional:** `FB_Formuladora_MiningSlurryTms` (`FB_Formuladora_MiningSlurryTms.st`)
- **Impressão Digital SHA-256 do Dossiê:** `d2a2ac134fb80d413904bfc4f007b602a0200179072b071330717859f70f4b52`

---

## 1. Visão Geral e Requisitos de Execução
- **Modelo Algébrico Estático:** sem dependência de histórico dinâmico; mantém `rLastValidOut` apenas para retenção segura em caso de falha de leitura.
- **Precisão Numérica:** Compatível com `REAL` (32 bits) caso o CLP não suporte `LREAL` (erro relativo máximo `< 0,1%`).

## 2. Mapeamento de Portas e Faixas Validadas
| Porta ST | Variável Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Vazão volumétrica de polpa |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Pressão diferencial em laço vertical compensada por água |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Perda de carga por atrito em trecho horizontal |
| **`out_TMS`** | `TMS` | `t/h` | *(saída)* | Tonelagem mássica horária de sólidos secos |

## 3. Importação no CODESYS 3.5 / TwinCAT 3
1. No projeto CODESYS / TwinCAT, clique com o botão direito em **Application -> Add Object -> POU (Structured Text)** ou importe diretamente o arquivo `FB_Formuladora_MiningSlurryTms.st`.
2. Instancie `fbModel : FB_Formuladora_MiningSlurryTms;` no programa cíclico (`PLC_PRG`) e conecte as variáveis físicas já escalonadas nas unidades indicadas na tabela acima.
3. Conecte `rDtScan_s` ao período real da *Task* cíclica em segundos (`1`). Use `xReset := TRUE` por um ciclo apenas quando desejar reinicializar estados dinâmicos.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_Formuladora_MiningSlurryTms;
END_VAR

fbModel(
    in_Q_pulp := 737.182, in_dP_exc := 9.97214, in_dP_fric := 2.76055,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Saída: fbModel.out_TMS | Validade: fbModel.xValid | Código: fbModel.iQualityCode *)
```

## 4. Códigos de Diagnóstico (`iQualityCode`)
| Código | Significado | Ação do Bloco |
| :---: | :--- | :--- |
| `0` | `OK` | Cálculo nominal válido (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada não finita (`NaN`/`Inf`); retém última saída válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fora da faixa validada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda interna FPU acionada ou saída fora da faixa de sanidade (`[0, 6408.56] t/h`); retém última saída válida. |

## 5. Vetores de Verificação Determinística (Comissionamento)
| Quantil | Entradas de Engenharia (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Saída 64-bit `LREAL` (`t/h`) | Saída 32-bit `REAL` (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1658` |
