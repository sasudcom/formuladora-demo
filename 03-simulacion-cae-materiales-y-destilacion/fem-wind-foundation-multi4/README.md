# Simulación CAE / Elementos Finitos — Subrogado Multi-Salida Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

- **Origen de los datos:** `Simulación 3D FEM (6,224 casos)`
- **Salidas acopladas validadas:** `4 / 4` (`Mr_c`, `Mr_t`, `Mt_c`, `Mt_t`)
- **Huella criptográfica combinada (`SHA-256`):** `f2ae9e790a07dea5523bcfdf3277741341bdbbedabe3142594ad8f863d804c17`

## Resumen de Subrogados 3D FEM Acoplados (Extrapolación `N >= 4400 kN`)

| Respuesta | Dictamen | Parám. | $R^2$ Extrap. | RMSE (`MN*m/m`) | Subcarpeta y Monografías PDF |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **`Mr_c`** | `VALIDADO` | `5` | `0.9267` | `0.7575` | [Paquete](./mr_c/) · [ES](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_es.pdf) · [PT-BR](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_pt_BR.pdf) · [EN](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_en.pdf) |
| **`Mr_t`** | `VALIDADO` | `4` | `0.9806` | `0.2298` | [Paquete](./mr_t/) · [ES](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_es.pdf) · [PT-BR](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_pt_BR.pdf) · [EN](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_en.pdf) |
| **`Mt_c`** | `VALIDADO` | `2` | `0.9864` | `0.1608` | [Paquete](./mt_c/) · [ES](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_es.pdf) · [PT-BR](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_pt_BR.pdf) · [EN](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_en.pdf) |
| **`Mt_t`** | `VALIDADO` | `6` | `0.9906` | `0.0967` | [Paquete](./mt_t/) · [ES](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_es.pdf) · [PT-BR](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_pt_BR.pdf) · [EN](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_en.pdf) |

### Ecuaciones Operativas (Unidades de Ingeniería)
- **`Mr_c`:** `Mr_c [MN*m/m] = 0.001*N*(Dbot/H1)**0.117575*(Econc/Esoil)**0.0709211*(3.92271e-5*ecc**2 + 0.0207668*ecc + 0.0208591)`
- **`Mr_t`:** `Mr_t [MN*m/m] = 2.09036e-6*N*(0.863585 - ecc)*(Dbot + 2.03847*H1*H2 - 0.00142656*N/gammaG)`
- **`Mt_c`:** `Mt_c [MN*m/m] = 0.000341888*N*sqrt(0.0032277*Dbot*ecc + 0.666667*H2)*(0.050886*H1**2*sqrt(H2) + 0.254075*sqrt(ecc))`
- **`Mt_t`:** `Mt_t [MN*m/m] = 0.0800064*(0.0286727*H2*H3**2 + 1)*(-0.0005*N*(-1.22981*sqrt(ecc) + 0.731455*ecc) - (-0.726693*H2 + 0.0442708*ecc)*log(0.00138889*Dbot**2*H1*H2) + 1)`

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
