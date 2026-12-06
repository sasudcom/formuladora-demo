# Simulación CAE / Elementos Finitos — Subrogado Multi-Salida Acoplado (Mr_c, Mr_t, Mt_c, Mt_t)

**[⬅ Catálogo Principal (ES)](../../README.md)** · **[⬅ Catálogo (PT-BR)](../../README.pt-BR.md)** · **[⬅ Catalog (EN)](../../README.en.md)**

---

- **Origen de los datos:** `Simulación 3D FEM (6,224 casos)`
- **Salidas acopladas validadas:** `4 / 4` (`Mr_c`, `Mr_t`, `Mt_c`, `Mt_t`)
- **Huella criptográfica combinada (`SHA-256`):** `eb49ab6228439157e48643ce3d9034edf2895baf37af8f48f4463af916e40afa`

## Resumen de Subrogados 3D FEM Acoplados (Extrapolación `N >= 4400 kN`)

| Respuesta | Dictamen | Parám. | $R^2$ Extrap. | RMSE (`MN*m/m`) | Subcarpeta y Monografías PDF |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **`Mr_c`** | `VALIDADO` | `6` | `0.9767` | `0.4269` | [Paquete](./mr_c/) · [ES](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_es.pdf) · [PT-BR](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_pt_BR.pdf) · [EN](./mr_c/Formuladora_Monografia_fem_wind_foundation_mr_c_en.pdf) |
| **`Mr_t`** | `VALIDADO` | `5` | `0.9716` | `0.2777` | [Paquete](./mr_t/) · [ES](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_es.pdf) · [PT-BR](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_pt_BR.pdf) · [EN](./mr_t/Formuladora_Monografia_fem_wind_foundation_mr_t_en.pdf) |
| **`Mt_c`** | `VALIDADO` | `2` | `0.9864` | `0.1608` | [Paquete](./mt_c/) · [ES](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_es.pdf) · [PT-BR](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_pt_BR.pdf) · [EN](./mt_c/Formuladora_Monografia_fem_wind_foundation_mt_c_en.pdf) |
| **`Mt_t`** | `VALIDADO` | `5` | `0.9879` | `0.1096` | [Paquete](./mt_t/) · [ES](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_es.pdf) · [PT-BR](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_pt_BR.pdf) · [EN](./mt_t/Formuladora_Monografia_fem_wind_foundation_mt_t_en.pdf) |

### Ecuaciones Operativas (Unidades de Ingeniería)
- **`Mr_c`:** `Mr_c [MN*m/m] = 1.34749*(1 + 2.09762/(Dbot*H1))*(2.61889e-7*Dbot**4*(0.05*Dbot + 0.00767031*ecc)**4 + 0.064554*ecc*(-0.00259451*Esoil + 2.09684e-8*N**2 + 0.0005*N))`
- **`Mr_t`:** `Mr_t [MN*m/m] = -0.060601*Dbot*(0.0795207*H2 + 0.064554*ecc*log(0.0005*N) + 0.064554*ecc - 0.212472) - 0.0064982*H1*ecc*(0.0142072*Esoil + 0.666667*H2) + 0.0782408*ecc*(0.0142072*Esoil - 3.87995)*(-0.064554*ecc + gammaG)*log(0.05*Dbot)*log(0.0025*Dbot**2)`
- **`Mt_c`:** `Mt_c [MN*m/m] = 0.000341888*N*sqrt(0.0032277*Dbot*ecc + 0.666667*H2)*(0.050886*H1**2*sqrt(H2) + 0.254075*sqrt(ecc))`
- **`Mt_t`:** `Mt_t [MN*m/m] = 0.000208826*N*(0.254075*sqrt(ecc) - 0.149988*ecc) + 0.417651*(0.155907*H2 - 0.01136*ecc)*log(0.00138889*Dbot**2*H1*H2) + 0.084231`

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
