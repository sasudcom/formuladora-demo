# Simulación CAE / Elementos Finitos — Subrogado Multi-Salida Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

- **Origen de los datos:** `Simulación 3D FEM (6,224 casos)`
- **Salidas acopladas validadas:** `4 / 4` (`Mr_c`, `Mr_t`, `Mt_c`, `Mt_t`)
- **Huella criptográfica combinada (`SHA-256`):** `616ee207d7f40726d67da9496baf3a92541f8cf6cc88de85a8745bcfd4adee35`

## Resumen de Subrogados 3D FEM Acoplados (Extrapolación `N >= 4400 kN`)

| Respuesta | Dictamen | Parám. | $R^2$ Extrap. | RMSE (`MN*m/m`) | Subcarpeta y Monografías PDF |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **`Mr_c`** | `VALIDADO` | `6` | `0.9874` | `0.3144` | [Paquete](./mr_c/) · [ES](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_es.pdf) · [PT-BR](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_pt_BR.pdf) · [EN](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_en.pdf) |
| **`Mr_t`** | `VALIDADO` | `5` | `0.9712` | `0.28` | [Paquete](./mr_t/) · [ES](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_es.pdf) · [PT-BR](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_pt_BR.pdf) · [EN](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_en.pdf) |
| **`Mt_c`** | `VALIDADO` | `5` | `0.9861` | `0.1629` | [Paquete](./mt_c/) · [ES](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_es.pdf) · [PT-BR](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_pt_BR.pdf) · [EN](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_en.pdf) |
| **`Mt_t`** | `VALIDADO` | `6` | `0.9879` | `0.1096` | [Paquete](./mt_t/) · [ES](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_es.pdf) · [PT-BR](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_pt_BR.pdf) · [EN](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_en.pdf) |

### Ecuaciones Operativas (Unidades de Ingeniería)
- **`Mr_c`:** `Mr_c [MN*m/m] = 3.75321e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.0921548*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N) - 0.142072*(2.62911e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.064554*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N))*((2.62911e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.064554*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N))*log(0.05*Dbot) + log(0.833333*H1))`
- **`Mr_t`:** `Mr_t [MN*m/m] = -0.0602889*Dbot*(0.077558*H2 + 0.064554*ecc*log(0.0005*N) + 0.064554*ecc - 0.200306) - 0.0067916*H1*ecc*(0.0142072*Esoil + 0.666667*H2) + 0.000496473*ecc**3*log(0.05*Dbot)**2/gammaG**3`
- **`Mt_c`:** `Mt_c [MN*m/m] = 0.00054749*N*sqrt(0.00134873*Dbot*ecc + 0.22507*H2)*(0.0502794*H1**1.6292*H2 + 0.254075*sqrt(ecc))`
- **`Mt_t`:** `Mt_t [MN*m/m] = 0.00026492*N*(0.200277*sqrt(ecc) - 0.118229*ecc) + 0.52984*(0.122895*H2 - 0.00895455*ecc)*log(0.00138889*Dbot**2*H1*H2) + 0.0842313`

## Panel Diagnóstico de Muestra (`Mr_c` — Extrapolación `N >= 4400 kN`)

![Diagnóstico fuera de muestra Mr_c](./assets/diagnostico.png)

## Subdirectorios de Código Unificado (`1 llamada -> 4 salidas`)

| Subdirectorio | Contenido |
| :--- | :--- |
| [`c99/`](./c99/) | Cabecera ISO C99 unificada (`formuladora_fem_wind_foundation_multi.h`) |
| [`fmu/`](./fmu/) | Unidad FMI 2.0 Co-Simulation de 4 salidas (`formuladora_fem_wind_foundation_multi.fmu`) |
| [`matlab-mex/`](./matlab-mex/) | Pasarela vectorial `N x 4` para MATLAB/Simulink (`mex_formuladora_fem_wind_foundation_multi.c`) |
| [`python/`](./python/) | Módulo autónomo multi-salida (`formuladora_fem_wind_foundation_multi.py`) |
| [`mr_c/`](./mr_c/) · [`mr_t/`](./mr_t/) · [`mt_c/`](./mt_c/) · [`mt_t/`](./mt_t/) | Paquetes individuales completos (monografías trilingües, C99 `_lean.h < 2 KB`, Excel/VBA, etc.) |

- **Manifiestos de nivel superior:** [`FORMULADORA_MULTI_SUMMARY.md`](./FORMULADORA_MULTI_SUMMARY.md) · [`formuladora_multi_summary.json`](./formuladora_multi_summary.json)
