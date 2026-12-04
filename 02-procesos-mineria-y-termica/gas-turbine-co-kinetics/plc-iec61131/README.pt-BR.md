**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração PLC / CODESYS (IEC 61131-3) — `FB_FM_GasTurbineCoKinetics.st`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora**  
- **Caso:** `gas_turbine_co_kinetics` — Turbina a Gás Industrial — Monitoramento Preditivo de Emissões de CO na Exaustão
- **Bloco Funcional:** `FB_FM_GasTurbineCoKinetics` (`FB_FM_GasTurbineCoKinetics.st`)
- **Impressão Digital SHA-256 do Dossiê:** `d13be89eaca8f30a87e9a0a01f1c3bd0b29ea76e536d75958c6c153f7161b37e`

---

## 1. Visão Geral e Requisitos de Execução
- **Modelo Algébrico Estático:** sem dependência de histórico dinâmico; mantém `rLastValidOut` apenas para retenção segura em caso de falha de leitura.
- **Precisão Numérica:** Requer aritmética de dupla precisão `LREAL` (64 bits, padrão CODESYS 3.5 / TwinCAT 3).

## 2. Mapeamento de Portas e Faixas Validadas
| Porta ST | Variável Original | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_AP` | `AP` | `mbar` | `[985.366, 1034.68]` | Pressão atmosférica ambiente |
| `in_AT` | `AT` | `degC` | `[-0.0565415, 35.2754]` | Temperatura do ar ambiente na admissão do compressor |
| `in_TAT` | `TAT` | `degC` | `[512.068, 550.992]` | Temperatura de exaustão da turbina após expansão |
| `in_TEY` | `TEY` | `MWh` | `[99.4256, 175.354]` | Energia elétrica horária líquida gerada |
| `in_TIT` | `TIT` | `degC` | `[999.8, 1101.8]` | Temperatura de combustão na entrada da turbina |
| **`out_CO`** | `CO` | `mg/m3` | *(saída)* | Concentração mássica de monóxido de carbono (CO) na exaustão |

## 3. Importação no CODESYS 3.5 / TwinCAT 3
1. No projeto CODESYS / TwinCAT, clique com o botão direito em **Application -> Add Object -> POU (Structured Text)** ou importe diretamente o arquivo `FB_FM_GasTurbineCoKinetics.st`.
2. Instancie `fbModel : FB_FM_GasTurbineCoKinetics;` no programa cíclico (`PLC_PRG`) e conecte as variáveis físicas já escalonadas nas unidades indicadas na tabela acima.
3. Conecte `rDtScan_s` ao período real da *Task* cíclica em segundos (`3600`). Use `xReset := TRUE` por um ciclo apenas quando desejar reinicializar estados dinâmicos.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_GasTurbineCoKinetics;
END_VAR

fbModel(
    in_AP := 1012.4, in_AT := 17.739, in_TAT := 549.9, in_TEY := 133.77, in_TIT := 1088.1,
    rDtScan_s := 3600,
    xReset := FALSE
);
(* Saída: fbModel.out_CO | Validade: fbModel.xValid | Código: fbModel.iQualityCode *)
```

## 4. Códigos de Diagnóstico (`iQualityCode`)
| Código | Significado | Ação do Bloco |
| :---: | :--- | :--- |
| `0` | `OK` | Cálculo nominal válido (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada não finita (`NaN`/`Inf`); retém última saída válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fora da faixa validada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda interna FPU acionada ou saída fora da faixa de sanidade (`[0, 264.616] mg/m3`); retém última saída válida. |

## 5. Vetores de Verificação Determinística (Comissionamento)
| Quantil | Entradas de Engenharia (`in_AP` [mbar], `in_AT` [degC], `in_TAT` [degC], `in_TEY` [MWh], `in_TIT` [degC]) | Saída 64-bit `LREAL` (`mg/m3`) | Saída 32-bit `REAL` (`mg/m3`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_AP=1019.5`, `in_AT=5.0382`, `in_TAT=521.43`, `in_TEY=169.43`, `in_TIT=1099.9` | `0.718189946` | `1.5242` |
| **P50** | `in_AP=1016.4`, `in_AT=13.615`, `in_TAT=550.16`, `in_TEY=132.57`, `in_TIT=1084.7` | `1.73581193` | `1.5242` |
| **P90** | `in_AP=999.78`, `in_AT=20.72`, `in_TAT=549.82`, `in_TEY=103.6`, `in_TIT=1047.3` | `4.97194627` | `1.5242` |
