**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração PLC / CODESYS (IEC 61131-3) — `FB_FM_GasTurbinePower15k.st`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_power_15k` — Turbina a Gás Industrial — Geração Elétrica Horária (15.039 linhas, 2011–2015)
- **Bloco Funcional:** `FB_FM_GasTurbinePower15k` (`FB_FM_GasTurbinePower15k.st`)
- **Impressão Digital SHA-256 do Dossiê:** `56e29a3dda225a40ae2f67930111b7fe4df41e56ef3e3f46687e7a2b82200530`

---

## 1. Visão Geral e Requisitos de Execução
- **Modelo Algébrico Estático:** sem dependência de histórico dinâmico; mantém `rLastValidOut` apenas para retenção segura em caso de falha de leitura.
- **Precisão Numérica:** Compatível com `REAL` (32 bits) caso o CLP não suporte `LREAL` (erro relativo máximo `< 0,1%`).

## 2. Mapeamento de Portas e Faixas Validadas
| Porta ST | Variável Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura do ar ambiente |
| `in_CDP` | `CDP` | `bar` | `[9.82334, 15.1331]` | Pressão de descarga do compressor |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de entrada da turbina |
| **`out_TEY`** | `TEY` | `MWh` | *(saída)* | Energia elétrica horária gerada |

## 3. Importação no CODESYS 3.5 / TwinCAT 3
1. No projeto CODESYS / TwinCAT, clique com o botão direito em **Application -> Add Object -> POU (Structured Text)** ou importe diretamente o arquivo `FB_FM_GasTurbinePower15k.st`.
2. Instancie `fbModel : FB_FM_GasTurbinePower15k;` no programa cíclico (`PLC_PRG`) e conecte as variáveis físicas já escalonadas nas unidades indicadas na tabela acima.
3. Conecte `rDtScan_s` ao período real da *Task* cíclica em segundos (`3600`). Use `xReset := TRUE` por um ciclo apenas quando desejar reinicializar estados dinâmicos.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_GasTurbinePower15k;
END_VAR

fbModel(
    in_AP := 1012.4, in_AT := 17.739, in_CDP := 12.001, in_TIT := 1088.1,
    rDtScan_s := 3600,
    xReset := FALSE
);
(* Saída: fbModel.out_TEY | Validade: fbModel.xValid | Código: fbModel.iQualityCode *)
```

## 4. Códigos de Diagnóstico (`iQualityCode`)
| Código | Significado | Ação do Bloco |
| :---: | :--- | :--- |
| `0` | `OK` | Cálculo nominal válido (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada não finita (`NaN`/`Inf`); retém última saída válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fora da faixa validada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda interna FPU acionada ou saída fora da faixa de sanidade (`[0, 546.81] MWh`); retém última saída válida. |

## 5. Vetores de Verificação Determinística (Comissionamento)
| Quantil | Entradas de Engenharia (`in_AP` [mbar], `in_AT` [degC], `in_CDP` [bar], `in_TIT` [degC]) | Saída 64-bit `LREAL` (`MWh`) | Saída 32-bit `REAL` (`MWh`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1012.6`, `in_AT=15.258`, `in_CDP=10.468`, `in_TIT=1055.5` | `110.381476` | `110.3815` |
| **P50** | `in_AP=1016`, `in_AT=27.628`, `in_CDP=12.274`, `in_TIT=1094` | `134.716863` | `134.7169` |
| **P90** | `in_AP=1025.8`, `in_AT=13.306`, `in_CDP=13.926`, `in_TIT=1100` | `159.189008` | `159.189` |
