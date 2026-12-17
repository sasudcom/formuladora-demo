**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía Microsoft Excel `LAMBDA` y VBA (Flota) — `formuladora_fleet_r5_eth_exp_compressors_excel.txt` / `formuladora_fleet_r5_eth_exp_compressors.bas`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora (Flotas)**  
- **Caso / Case:** `r5_eth_exp_compressors` — Banco experimental de compresores reciprocantes multi-refrigerante (18 configuraciones)
- **Archivos / Files:** `formuladora_fleet_r5_eth_exp_compressors_excel.txt` & `formuladora_fleet_r5_eth_exp_compressors.bas` (`ModFl_R5EthExpCompressors`, UDF `FormuladoraFl_R5EthExpCompresso(in_p_suc, in_p_dis, in_T_suc, kappa_c_cl)`)
- **SHA-256:** `d90cb3bd006fdd8909a80b4442258499526a529c16d94e7ee0e48f69169ca258`

---

## 1. Uso en Hojas de Cálculo Multi-Activo
- Coloque las variables operativas (`in_p_suc, in_p_dis, in_T_suc`) y los parámetros por máquina (`kappa_c_cl`) como columnas de su tabla de flota e invoque `=FormuladoraFl_R5EthExpCompresso(...)`.
- **Excel 365 sin macros:** copie la fórmula regional (`A) ESPAÑOL`) desde `formuladora_fleet_r5_eth_exp_compressors_excel.txt` en el Administrador de Nombres bajo `FormuladoraFl_R5EthExpCompresso`.
- **Excel clásico (VBA):** importe `formuladora_fleet_r5_eth_exp_compressors.bas` desde `Alt + F11` (módulo `ModFl_R5EthExpCompressors` <= 31 caracteres, distinto de `FormuladoraFl_R5EthExpCompresso`).

## 2. Parámetros Latentes por Activo (`kappa_m`)
| Parámetro `kappa_m` | Campo | Unid. SI | Banda Flota (aviso `8`) | Banda Retención (hold `6`) | Mediana SI |
| :--- | :--- | :---: | :--- | :--- | ---: |
| `c_cl` | `c_cl` | `1` | `[0.0237747, 0.0378582]` | `[0.0179446, 0.0604592]` | `0.0338438` |

## 3. Vectores Deterministas Producto (`X x kappa`)
| Caso | `kappa_m` (SI) | Entradas (planta) | Salida 64-bit (`1`) | Salida 32-bit (`1`) |
| :--- | :--- | :--- | ---: | ---: |
| **K_MIN_P10** | `c_cl=0.0237747` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.607843798` | `0.6078438` |
| **K_MIN_P50** | `c_cl=0.0237747` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.822880503` | `0.8228805` |
| **K_MIN_P90** | `c_cl=0.0237747` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.833394101` | `0.8333942` |
| **K_MED_P10** | `c_cl=0.0338438` | `in_p_suc=2.9959`, `in_p_dis=27.5133`, `in_T_suc=13.4` | `0.528719715` | `0.5287197` |
| **K_MED_P50** | `c_cl=0.0338438` | `in_p_suc=3.0789`, `in_p_dis=16.1168`, `in_T_suc=86.27` | `0.781938069` | `0.7819381` |
| **K_MED_P90** | `c_cl=0.0338438` | `in_p_suc=4.8323`, `in_p_dis=17.0989`, `in_T_suc=51.48` | `0.80885086` | `0.8088509` |

## Comisionamiento de Activos Nuevos (`kappa_m`)
Calibre `kappa_m` para una máquina nueva (few-shot SCADA o zero-shot de placa) y obtenga los bloques listos para pegar:
```bash
el flujo de comisionamiento de flota de Formuladora
```
