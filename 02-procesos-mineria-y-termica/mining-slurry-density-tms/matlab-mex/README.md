**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración MATLAB / Simulink MEX — `mex_formuladora_mining_slurry_tms.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `mining_slurry_tms` — Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)
- **Archivos:** `mex_formuladora_mining_slurry_tms.c`, `formuladora_mining_slurry_tms_matlab.m`, `formuladora_mining_slurry_tms.h`
- **Huella SHA-256 del Expediente:** `3734a8a38924f0383e94d95208882167b9ce6e1116245999f87e60cb0499155f`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
Ejecute `formuladora_mining_slurry_tms_matlab.m` para compilar la pasarela C99 MEX y verificar automáticamente los cuantiles `P10 / P50 / P90` y el manejo seguro de arreglos vacíos `[]`:
```matlab
run('formuladora_mining_slurry_tms_matlab.m');
[y, q] = mex_formuladora_mining_slurry_tms(1077.472, 7.41057, 5.19248);
```
Admite evaluación escalar (conservando estado dinámico en lazos Simulink) y evaluación vectorizada `N x 1`.

## 2. Entradas y Rango Validado
| Entrada MEX | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Caudal volumétrico de pulpa |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Presión diferencial en lazo vertical compensada por agua |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Pérdida de carga friccional en tramo horizontal |
| **`out_TMS`** | `TMS` | `t/h` | *(salida)* | Tonelaje másico horario de sólidos secos |

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Salida `double` (`t/h`) | Salida 32-bit (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |