**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia PLC / CODESYS IEC 61131-3 (Frota) — `FB_Fleet_R4PenmanshielFull.st`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Bloco Funcional:** `FB_Fleet_R4PenmanshielFull` (`FB_Fleet_R4PenmanshielFull.st`)
- **Política fora de faixa:** `hold`
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Portas de Entrada e Saída
| Porta ST | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_v_wind` | `v_wind` | `m/s` | `[3.5, 21.81]` | Velocidade horizontal do vento no anemômetro da nacele |
| `in_T_amb` | `T_amb` | `degC` | `[-2.99, 28.24]` | Temperatura do ar ambiente externo na nacele |
| **`out_P_act`** | `P_act` | `kW` | *(saída)* | Potência elétrica ativa nos terminais do aerogerador |

## 2. Parâmetros `VAR_INPUT RETAIN` por Ativo (`kappa_m`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 3. Instanciação Multi-Ativo no CODESYS 3.5 / TwinCAT 3
```iecst
PROGRAM PLC_PRG
VAR
    fbUnit01 : FB_Fleet_R4PenmanshielFull;
END_VAR

fbUnit01(
    in_v_wind := 7.34,
    in_T_amb := 10.04,
    rKappa_c_2 := -0.481769,
    xHasYMeas := FALSE,
    rYMeasPlant := 0.0
);
(* Output: fbUnit01.out_P_act | Valid: fbUnit01.xValid | Quality: fbUnit01.iQualityCode | Shadow: fbUnit01.xShadowStructWarn *)
```

## 4. Códigos de Qualidade e vigilância contínua de discrepância residual (`iQualityCode`)
| Código | Estado | Ação |
| :---: | :--- | :--- |
| `0` | `OK` | Avaliação nominal válida. |
| `1` | `NAN_OR_INF_HOLD` | Entrada ou parâmetro `kappa_m` não finito (`NaN`/`Inf`); retém última saída válida. |
| `2` | `OUT_OF_RANGE` | Entrada fora da faixa treinada; retém última saída válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda FPU/relacional ou saída fora de `[0, 5122.74] kW`; retém última saída válida. |
| `6` | `PARAM_OUT_OF_RANGE_HOLD` | Parâmetro `kappa_m` fora da banda crível do prior; retém última saída válida. |
| `7` | `STRUCTURAL_DISCREPANCY_WARN` | Monitor *vigilância contínua de discrepância residual* (`mse`, `> 2.2 * sigma`, warmup `20` ciclos): anomalia estrutural detectada. |
| `8` | `PARAM_PRIOR_EXTRAP_WARN` | `kappa_m` fora da banda histórica observada porém dentro da banda autorizada; avalia normalmente com aviso. |

## 5. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`kW`) | Saída 32-bit (`kW`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_2=-0.493313` | `in_v_wind=4.82`, `in_T_amb=10.72` | `127.439333` | `127.4393` |
| **K_MIN_P50** | `c_2=-0.493313` | `in_v_wind=7.16`, `in_T_amb=3.07` | `551.972457` | `551.9724` |
| **K_MIN_P90** | `c_2=-0.493313` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1803.94344` | `1803.943` |
| **K_MED_P10** | `c_2=-0.481769` | `in_v_wind=4.82`, `in_T_amb=10.72` | `132.928212` | `132.9282` |
| **K_MED_P50** | `c_2=-0.481769` | `in_v_wind=7.16`, `in_T_amb=3.07` | `571.633243` | `571.6331` |
| **K_MED_P90** | `c_2=-0.481769` | `in_v_wind=11.69`, `in_T_amb=3.39` | `1820.64064` | `1820.64` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
