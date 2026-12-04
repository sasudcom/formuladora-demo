# SASUD — Sistemas Avanzados de Sudameira | Formuladora — Expediente Multi-Salida (`fem_wind_foundation`)

- **Organización:** `SASUD — Sistemas Avanzados de Sudameira` (`Servicio: Formuladora`)
- **SHA-256 Combinado:** `7f431b699c969d565fb15dd616546d4595b6017ae5e7a51cee5d80236c2070f8`
- **Salidas validadas:** `4/4`

| Salida | Dictamen | Parámetros | Ecuación (unidades de ingeniería) |
| :--- | :--- | :---: | :--- |
| `Mr_c` | `VALIDADO` | 6 | `Mr_c [MN*m/m] = 1.34749*(1 + 2.09763/(Dbot*H1))*(2.61889e-7*Dbot**4*(0.05*Dbot + 0.00767031*ecc)**4 + 0.064554*ecc*(-0.00259451*Esoil + 2.09684e-8*N**2 + 0.0005*N))` |
| `Mr_t` | `VALIDADO` | 5 | `Mr_t [MN*m/m] = -0.060601*Dbot*(0.07952*H2 + 0.064554*ecc*log(0.0005*N) + 0.064554*ecc - 0.212472) - 0.00649819*H1*ecc*(0.0142072*Esoil + 0.666667*H2) + 0.0782408*ecc*(0.0142072*Esoil - 3.87995)*(-0.064554*ecc + gammaG)*log(0.05*Dbot)*log(0.0025*Dbot**2)` |
| `Mt_c` | `VALIDADO` | 2 | `Mt_c [MN*m/m] = 0.000341889*N*sqrt(0.0032277*Dbot*ecc + 0.666667*H2)*(0.050886*H1**2*sqrt(H2) + 0.254075*sqrt(ecc))` |
| `Mt_t` | `VALIDADO` | 5 | `Mt_t [MN*m/m] = 0.000208826*N*(0.254075*sqrt(ecc) - 0.149988*ecc) + 0.417651*(0.155907*H2 - 0.01136*ecc)*log(0.00138889*Dbot**2*H1*H2) + 0.084231` |

## Artefactos Unificados Multi-Salida
- **ISO C99:** `c99/formuladora_fem_wind_foundation_multi.h` (26187 bytes)
- **Python:** `python/formuladora_fem_wind_foundation_multi.py`
- **MATLAB MEX:** `matlab-mex/mex_formuladora_fem_wind_foundation_multi.c`
- **FMI 2.0 FMU:** `fmu/formuladora_fem_wind_foundation_multi.fmu`
