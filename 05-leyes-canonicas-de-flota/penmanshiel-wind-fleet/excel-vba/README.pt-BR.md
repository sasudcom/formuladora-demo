**Idioma / Language:** [Español](./README.md) · **Português (Brasil)** · [English](./README.en.md)

---

# Guia Microsoft Excel `LAMBDA` e VBA (Frota) — `formuladora_fleet_r4_penmanshiel_full_excel.txt` / `formuladora_fleet_r4_penmanshiel_full.bas`

**SASUD — Sistemas Avançados de Sudameira | Serviço: Formuladora (Frotas)**  
- **Caso / Case:** `r4_penmanshiel_full` — Parque eólico Penmanshiel (envolvente completa 3.5-22 m/s) — Senvion MM82 de 2.05 MW (14 unidades)
- **Archivos / Files:** `formuladora_fleet_r4_penmanshiel_full_excel.txt` & `formuladora_fleet_r4_penmanshiel_full.bas` (`ModFl_R4PenmanshielFull`, UDF `FormuladoraFl_R4PenmanshielFull(in_v_wind, in_T_amb, kappa_c_2)`)
- **SHA-256:** `9b7de9bf9da3b5c91c96a906077388f9af74de6b9a467e0777c90ff219c9d00e`

---

## 1. Uso em Planilhas Multi-Ativo
- Disponha as variáveis operacionais (`in_v_wind, in_T_amb`) e os parâmetros por máquina (`kappa_c_2`) como colunas da tabela de frota e chame `=FormuladoraFl_R4PenmanshielFull(...)`.
- **Excel 365 sem macros:** copie a fórmula regional (`B) PORTUGUÊS DO BRASIL`) de `formuladora_fleet_r4_penmanshiel_full_excel.txt` no Gerenciador de Nomes sob `FormuladoraFl_R4PenmanshielFull`.
- **Excel clássico (VBA):** importe `formuladora_fleet_r4_penmanshiel_full.bas` via `Alt + F11` (módulo `ModFl_R4PenmanshielFull` <= 31 caracteres, distinto de `FormuladoraFl_R4PenmanshielFull`).

## 2. Parâmetros Latentes por Ativo (`kappa_m`)
| Parâmetro `kappa_m` | Campo | Unid. SI | Banda Frota (aviso `8`) | Banda Retenção (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_2` | `c_2` | `1` | `[-0.493313, -0.457454]` | `[-0.523231, -0.43191]` | `-0.481769` |

## 3. Vetores Determinísticos Produto (`X x kappa`)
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
