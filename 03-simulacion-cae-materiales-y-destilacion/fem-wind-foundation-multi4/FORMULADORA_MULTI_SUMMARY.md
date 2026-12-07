# SASUD — Sistemas Avanzados de Sudameira | Formuladora — Expediente Multi-Salida (`fem_wind_foundation`)

- **Organización:** `SASUD — Sistemas Avanzados de Sudameira` (`Servicio: Formuladora`)
- **SHA-256 Combinado:** `616ee207d7f40726d67da9496baf3a92541f8cf6cc88de85a8745bcfd4adee35`
- **Salidas validadas:** `4/4`

| Salida | Dictamen | Parámetros | Ecuación (unidades de ingeniería) |
| :--- | :--- | :---: | :--- |
| `Mr_c` | `VALIDADO` | 6 | `Mr_c [MN*m/m] = 3.75321e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.0921548*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N) - 0.142072*(2.62911e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.064554*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N))*((2.62911e-7*Dbot**4*(0.05*Dbot + 0.0108803*ecc)**4 + 0.064554*ecc*(-0.00266613*Esoil + 2.50462e-8*N**2 + 0.0005*N))*log(0.05*Dbot) + log(0.833333*H1))` |
| `Mr_t` | `VALIDADO` | 5 | `Mr_t [MN*m/m] = -0.0602889*Dbot*(0.077558*H2 + 0.064554*ecc*log(0.0005*N) + 0.064554*ecc - 0.200306) - 0.0067916*H1*ecc*(0.0142072*Esoil + 0.666667*H2) + 0.000496473*ecc**3*log(0.05*Dbot)**2/gammaG**3` |
| `Mt_c` | `VALIDADO` | 5 | `Mt_c [MN*m/m] = 0.00054749*N*sqrt(0.00134873*Dbot*ecc + 0.22507*H2)*(0.0502794*H1**1.6292*H2 + 0.254075*sqrt(ecc))` |
| `Mt_t` | `VALIDADO` | 6 | `Mt_t [MN*m/m] = 0.00026492*N*(0.200277*sqrt(ecc) - 0.118229*ecc) + 0.52984*(0.122895*H2 - 0.00895455*ecc)*log(0.00138889*Dbot**2*H1*H2) + 0.0842313` |

## Artefactos Unificados Multi-Salida
- **ISO C99:** `c99/formuladora_fem_wind_foundation_multi.h` (26794 bytes)
- **Python:** `python/formuladora_fem_wind_foundation_multi.py`
- **MATLAB MEX:** `matlab-mex/mex_formuladora_fem_wind_foundation_multi.c`
- **FMI 2.0 FMU:** `fmu/formuladora_fem_wind_foundation_multi.fmu`
