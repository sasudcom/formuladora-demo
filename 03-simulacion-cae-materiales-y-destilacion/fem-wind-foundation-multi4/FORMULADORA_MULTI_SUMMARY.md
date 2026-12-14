# SASUD — Sistemas Avanzados de Sudameira | Formuladora — Expediente Multi-Salida (`fem_wind_foundation`)

- **Organización:** `SASUD — Sistemas Avanzados de Sudameira` (`Servicio: Formuladora`)
- **SHA-256 Combinado:** `f2ae9e790a07dea5523bcfdf3277741341bdbbedabe3142594ad8f863d804c17`
- **Salidas validadas:** `4/4`

| Salida | Dictamen | Parámetros | Ecuación (unidades de ingeniería) |
| :--- | :--- | :---: | :--- |
| `Mr_c` | `VALIDADO` | 5 | `Mr_c [MN*m/m] = 0.001*N*(Dbot/H1)**0.117575*(Econc/Esoil)**0.0709211*(3.92271e-5*ecc**2 + 0.0207668*ecc + 0.0208591)` |
| `Mr_t` | `VALIDADO` | 4 | `Mr_t [MN*m/m] = 2.09036e-6*N*(0.863585 - ecc)*(Dbot + 2.03847*H1*H2 - 0.00142656*N/gammaG)` |
| `Mt_c` | `VALIDADO` | 2 | `Mt_c [MN*m/m] = 0.000341888*N*sqrt(0.0032277*Dbot*ecc + 0.666667*H2)*(0.050886*H1**2*sqrt(H2) + 0.254075*sqrt(ecc))` |
| `Mt_t` | `VALIDADO` | 6 | `Mt_t [MN*m/m] = 0.0800064*(0.0286727*H2*H3**2 + 1)*(-0.0005*N*(-1.22981*sqrt(ecc) + 0.731455*ecc) - (-0.726693*H2 + 0.0442708*ecc)*log(0.00138889*Dbot**2*H1*H2) + 1)` |

## Artefactos Unificados Multi-Salida
- **ISO C99:** `c99/formuladora_fem_wind_foundation_multi.h` (25765 bytes)
- **Python:** `python/formuladora_fem_wind_foundation_multi.py`
- **MATLAB MEX:** `matlab-mex/mex_formuladora_fem_wind_foundation_multi.c`
- **FMI 2.0 FMU:** `fmu/formuladora_fem_wind_foundation_multi.fmu`
