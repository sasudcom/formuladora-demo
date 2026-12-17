**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel `LAMBDA` e VBA (Frota) — `formuladora_fleet_r1_heatpump_arotherm_excel.txt` / `formuladora_fleet_r1_heatpump_arotherm.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r1_heatpump_arotherm` — Flota de bombas de calor aire-agua R290 en operación (15 unidades)
- **Archivos / Files:** `formuladora_fleet_r1_heatpump_arotherm_excel.txt` & `formuladora_fleet_r1_heatpump_arotherm.bas` (`ModFl_R1HeatpumpArotherm`, UDF `FormuladoraFl_R1HeatpumpArother(in_Q_heat, in_T_flow, in_T_outside, in_P_nom, kappa_c_comp)`)
- **SHA-256:** `36bd1194638bcea389ef70a3f2cdd34b8603ef0a31f46bf2c43a864f27aff3de`

---

## 1. Uso em Planilhas Multi-Ativo
- Disponha as variáveis operacionais (`in_Q_heat, in_T_flow, in_T_outside, in_P_nom`) e os parâmetros por máquina (`kappa_c_comp`) como colunas da tabela de frota e chame `=FormuladoraFl_R1HeatpumpArother(...)`.
- **Excel 365 sem macros:** copie a fórmula regional (`B) PORTUGUÊS DO BRASIL`) de `formuladora_fleet_r1_heatpump_arotherm_excel.txt` no Gerenciador de Nomes sob `FormuladoraFl_R1HeatpumpArother`.
- **Excel clássico (VBA):** importe `formuladora_fleet_r1_heatpump_arotherm.bas` via `Alt + F11` (módulo `ModFl_R1HeatpumpArotherm` <= 31 caracteres, distinto de `FormuladoraFl_R1HeatpumpArother`).

## 2. Parâmetros Latentes por Ativo (`kappa_m`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_comp` | `c_comp` | `1` | `[0.231005, 0.40035]` | `[0.183531, 0.40035]` | `0.270047` |

## 3. Vetores Determinísticos Produto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Saída 64-bit (`W`) | Saída 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_comp=0.231005` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `436.633048` | `436.6331` |
| **K_MIN_P50** | `c_comp=0.231005` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `577.26194` | `577.2621` |
| **K_MIN_P90** | `c_comp=0.231005` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `872.080283` | `872.0811` |
| **K_MED_P10** | `c_comp=0.270047` | `in_Q_heat=2823.5`, `in_T_flow=26.04`, `in_T_outside=9.37`, `in_P_nom=5000` | `473.22607` | `473.2261` |
| **K_MED_P50** | `c_comp=0.270047` | `in_Q_heat=3561.4`, `in_T_flow=28.81`, `in_T_outside=10.59`, `in_P_nom=7000` | `628.018128` | `628.0183` |
| **K_MED_P90** | `c_comp=0.270047` | `in_Q_heat=4547.2`, `in_T_flow=31.3`, `in_T_outside=8.12`, `in_P_nom=7000` | `958.326705` | `958.3276` |

## Comissionamento de Novos Ativos (`kappa_m`)
Calibre `kappa_m` de uma máquina nova (few-shot SCADA ou zero-shot por placa) e gere os blocos prontos de implantação:
```bash
o fluxo de comissionamento de frota da Formuladora
```
