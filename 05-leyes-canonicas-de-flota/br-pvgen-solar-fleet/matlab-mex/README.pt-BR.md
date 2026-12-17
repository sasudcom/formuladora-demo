**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia MATLAB / Simulink MEX (Frota) — `mex_formuladora_fleet_r2_br_pvgen_solar.c`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Archivos / Files:** `mex_formuladora_fleet_r2_br_pvgen_solar.c`, `formuladora_fleet_r2_br_pvgen_solar_matlab.m` (`../c99/formuladora_fleet_r2_br_pvgen_solar.h`)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Compilação e Autoverificação no MATLAB / GNU Octave
```matlab
run('formuladora_fleet_r2_br_pvgen_solar_matlab.m');
[y, q, shadow_ratio] = mex_formuladora_fleet_r2_br_pvgen_solar(631.778, 15525.5, 2.5e+06);
% Optional online vigilância contínua de discrepância residual:
% [y, q, shadow_ratio] = mex_formuladora_fleet_r2_br_pvgen_solar(631.778, 15525.5, 2.5e+06, y_meas_plant);
```
- Suporta avaliação escalar (com estado persistente em malhas Simulink) e avaliação vetorial `N x 1` (com `kappa_m` escalar para um ativo ou vetorial por linha para toda a frota), com tratamento seguro de matrizes vazias `[]`.

## 2. Entradas e Saída
| Entrada MEX | Variável | Unidade | Faixa Validada | Descrição |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_poa` | `G_poa` | `W/m**2` | `[80.0734, 1384.43]` | Plane-of-array solar irradiance |
| `in_A_array` | `A_array` | `m2` | `[6150.58, 31040.8]` | Total active PV module area of the plant |
| `in_P_nom` | `P_nom` | `W` | `[1e+06, 5e+06]` | Nameplate installed active AC power capacity of the plant |
| **`out_P_ac`** | `P_ac` | `W` | *(saída)* | Total plant active AC power output |

## 3. Parâmetros Latentes por Ativo (`kappa_<campo>`)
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
