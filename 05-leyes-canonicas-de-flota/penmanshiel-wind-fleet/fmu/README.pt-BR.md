**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation (Frota) — `formuladora_fleet_r4_penmanshiel_full.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Paquete / Package:** `formuladora_fleet_r4_penmanshiel_full.fmu` + `modelDescription_r4_penmanshiel_full.xml` (FMI 2.0 Co-Simulation, 34 C symbols)
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Compatibilidade CAE (`Simulink`, `ANSYS Twin Builder`, `OpenModelica`, `FMPy`)
- Os parâmetros universais de classe (`class_frozen.*`) são declarados com `variability="fixed"`.
- Os parâmetros por ativo (`asset.*`) são declarados com `variability="tunable"`, permitindo instanciar múltiplas máquinas a partir de um único `.fmu`.
- Inclui entradas de monitoramento em linha `shadow_enable` e `shadow_y_meas`, e saídas `quality_code` e `shadow_rmse_ratio`.

```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fleet_r4_penmanshiel_full.fmu", start_values={'asset.c_2': -0.481769}, stop_time=5.0, step_size=1.0)
print(res[-1])
```

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_v_wind` | `v_wind` | `m/s` | `[3.5, 21.81]` | Velocidade horizontal do vento no anemômetro da nacele |
| `in_T_amb` | `T_amb` | `degC` | `[-2.99, 28.24]` | Temperatura do ar ambiente externo na nacele |
| **`out_P_act`** | `P_act` | `kW` | *(saída)* | Potência elétrica ativa nos terminais do aerogerador |

## 3. Parâmetros `asset.*` Sintonizáveis (`kappa_m`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 4. Vetores Determinísticos Produto (`X x kappa`)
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
