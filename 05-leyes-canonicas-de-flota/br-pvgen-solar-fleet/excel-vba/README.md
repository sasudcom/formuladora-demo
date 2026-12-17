**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel `LAMBDA` y VBA (Flota) — `formuladora_fleet_r2_br_pvgen_solar_excel.txt` / `formuladora_fleet_r2_br_pvgen_solar.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso / Case:** `r2_br_pvgen_solar` — Flota de plantas solares fotovoltaicas con seguidor en Brasil (16 unidades)
- **Archivos / Files:** `formuladora_fleet_r2_br_pvgen_solar_excel.txt` & `formuladora_fleet_r2_br_pvgen_solar.bas` (`ModFl_R2BrPvgenSolar`, UDF `FormuladoraFl_R2BrPvgenSolar(in_G_poa, in_A_array, in_P_nom)`)
- **SHA-256:** `adeacec2bed076e106e05090b4aaa652a7b941cbf6651defb2a8306ede0ef92d`

---

## 1. Uso en Hojas de Cálculo Multi-Activo
- Coloque las variables operativas (`in_G_poa, in_A_array, in_P_nom`) y los parámetros por máquina (`ley homogénea`) como columnas de su tabla de flota e invoque `=FormuladoraFl_R2BrPvgenSolar(...)`.
- **Excel 365 sin macros:** copie la fórmula regional (`A) ESPAÑOL`) desde `formuladora_fleet_r2_br_pvgen_solar_excel.txt` en el Administrador de Nombres bajo `FormuladoraFl_R2BrPvgenSolar`.
- **Excel clásico (VBA):** importe `formuladora_fleet_r2_br_pvgen_solar.bas` desde `Alt + F11` (módulo `ModFl_R2BrPvgenSolar` <= 31 caracteres, distinto de `FormuladoraFl_R2BrPvgenSolar`).

## 2. Parámetros Latentes por Activo (`kappa_m`)
*Ley homogénea universal (`p_s = 0`): sin parámetros locales por activo; todas las máquinas comparten las constantes universales de clase.*

## 3. Vectores Deterministas Producto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Salida 64-bit (`W`) | Salida 32-bit (`W`) |
| :--- | :--- | :--- | ---: | ---: |
| **HOMOG_P10** | -- | `in_G_poa=301.014`, `in_A_array=6709.72`, `in_P_nom=1e+06` | `387686.134` | `387686.1` |
| **HOMOG_P50** | -- | `in_G_poa=251.745`, `in_A_array=24874.5`, `in_P_nom=4e+06` | `1219443.07` | `1219443` |
| **HOMOG_P90** | -- | `in_G_poa=961.28`, `in_A_array=24602.3`, `in_P_nom=4e+06` | `3604433.1` | `3604433` |

## Comisionamiento de Activos Nuevos (`kappa_m`)
Calibre `kappa_m` para una máquina nueva (few-shot SCADA o zero-shot de placa) y obtenga los bloques listos para pegar:
```bash
el flujo de comisionamiento de flota de Formuladora
```
