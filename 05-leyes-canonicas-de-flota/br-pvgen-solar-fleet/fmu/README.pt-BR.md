**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia de Integração FMI 2.0 Co-Simulation (Frota) — `formuladora_fleet_r2_br_pvgen_solar.fmu`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Paquete / Package:** `formuladora_fleet_r2_br_pvgen_solar.fmu` + `modelDescription_r2_br_pvgen_solar.xml` (FMI 2.0 Co-Simulation, 34 C symbols)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Compatibilidade CAE (`Simulink`, `ANSYS Twin Builder`, `OpenModelica`, `FMPy`)
- Os parâmetros universais de classe (`class_frozen.*`) são declarados com `variability="fixed"`.
- Os parâmetros por ativo (`asset.*`) são declarados com `variability="tunable"`, permitindo instanciar múltiplas máquinas a partir de um único `.fmu`.
- Inclui entradas de monitoramento em linha `shadow_enable` e `shadow_y_meas`, e saídas `quality_code` e `shadow_rmse_ratio`.

```python
from fmpy import simulate_fmu
res = simulate_fmu("formuladora_fleet_r2_br_pvgen_solar.fmu", start_values={}, stop_time=5.0, step_size=1.0)
print(res[-1])
```

## 2. Portas FMI (`modelDescription.xml`)
| Variável FMI | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_poa` | `G_poa` | `W/m**2` | `[80.0734, 1384.43]` | Plane-of-array solar irradiance |
| `in_A_array` | `A_array` | `m2` | `[6150.58, 31040.8]` | Total active PV module area of the plant |
| `in_P_nom` | `P_nom` | `W` | `[1e+06, 5e+06]` | Nameplate installed active AC power capacity of the plant |
| **`out_P_ac`** | `P_ac` | `W` | *(saída)* | Total plant active AC power output |

## 3. Parâmetros `asset.*` Sintonizáveis (`kappa_m`)
*Lei homogênea universal (`p_s = 0`): não há parâmetros locais por ativo; todas as unidades compartilham as constantes universais de classe.*

## 4. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
