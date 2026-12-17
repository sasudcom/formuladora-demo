**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation (Frota) — `formuladora_fleet_r5_eth_exp_compressors.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Paquete / Package:** `formuladora_fleet_r5_eth_exp_compressors.fmu` + `modelDescription_r5_eth_exp_compressors.xml` (FMI 2.0 Co-Simulation, 34 C symbols)
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Compatibilidade CAE (`Simulink`, `ANSYS Twin Builder`, `OpenModelica`, `FMPy`)
- Os parâmetros universais de classe (`class_frozen.*`) são declarados com `variability="fixed"`.
- Os parâmetros por ativo (`asset.*`) são declarados com `variability="tunable"`, permitindo instanciar múltiplas máquinas a partir de um único `.fmu`.
- Inclui entradas de monitoramento em linha `shadow_enable` e `shadow_y_meas`, e saídas `quality_code` e `shadow_rmse_ratio`.

```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fleet_r5_eth_exp_compressors.fmu", start_values={'asset.c_cl': 0.0338438}, stop_time=5.0, step_size=1.0)
print(res[-1])
```

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_p_suc` | `p_suc` | `bar` | `[0.4726, 45.2266]` | Compressor suction pressure |
| `in_p_dis` | `p_dis` | `bar` | `[2.1003, 95.1423]` | Pressão de descarga do compressor |
| `in_T_suc` | `T_suc` | `degC` | `[3.45, 102.09]` | Suction gas temperature at compressor inlet |
| **`out_eta_vol`** | `eta_vol` | `1` | *(saída)* | Measured compressor volumetric efficiency |

## 3. Parâmetros `asset.*` Sintonizáveis (`kappa_m`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 4. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`1`) | Saída 32-bit (`1`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_cl=0.0237747` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.607843798` | `0.6078438` |
| **K_MIN_P50** | `c_cl=0.0237747` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.822880503` | `0.8228805` |
| **K_MIN_P90** | `c_cl=0.0237747` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.833394101` | `0.8333942` |
| **K_MED_P10** | `c_cl=0.0338438` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.528719715` | `0.5287197` |
| **K_MED_P50** | `c_cl=0.0338438` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.781938069` | `0.7819381` |
| **K_MED_P90** | `c_cl=0.0338438` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.80885086` | `0.8088509` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
