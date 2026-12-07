**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración MATLAB / Simulink MEX — `mex_formuladora_chemical_reactor_cstr.c`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR
- **Archivos:** `mex_formuladora_chemical_reactor_cstr.c`, `formuladora_chemical_reactor_cstr_matlab.m`, `formuladora_chemical_reactor_cstr.h`
- **Huella SHA-256 del Expediente:** `480ca7524bcc7036600797c1e44af86f94f0c007872a98af0dbeb0c7f241eb68`

---

## 1. Compilación y Autocomprobación en MATLAB / GNU Octave
Ejecute `formuladora_chemical_reactor_cstr_matlab.m` para compilar la pasarela C99 MEX y verificar automáticamente los cuantiles `P10 / P50 / P90` y el manejo seguro de arreglos vacíos `[]`:
```matlab
run('formuladora_chemical_reactor_cstr_matlab.m');
[y, q] = mex_formuladora_chemical_reactor_cstr(249.312, 64.1818, 109.429, 1.0688);
```
Admite evaluación escalar (conservando estado dinámico en lazos Simulink) y evaluación vectorizada `N x 1`.

## 2. Entradas y Rango Validado
| Entrada MEX | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Concentración molar de reactivo a la entrada |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Caudal volumétrico de alimentación líquida |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Temperatura interna del líquido en reactor |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Volumen activo de retención líquida en el reactor |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(salida)* | Tasa molar neta de generación de producto |

## 3. Vectores de Verificación Determinista
| Cuantil | Entradas (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Salida `double` (`mol/s`) | Salida 32-bit (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234067` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122813` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625752` | `0.5126258` |