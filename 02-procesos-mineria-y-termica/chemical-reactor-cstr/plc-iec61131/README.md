**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración PLC / CODESYS (IEC 61131-3) — `FB_FM_ChemicalReactorCstr.st`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `chemical_reactor_cstr` — Industria Química — Tasa Molar de Producción en Reactor Continuo CSTR
- **Bloque Funcional:** `FB_FM_ChemicalReactorCstr` (`FB_FM_ChemicalReactorCstr.st`)
- **Huella SHA-256 del Expediente:** `480ca7524bcc7036600797c1e44af86f94f0c007872a98af0dbeb0c7f241eb68`

---

## 1. Perfil de Ejecución y Requisitos
- **Modelo Algebraico Estático:** sin dependencia de estados pasados; conserva `rLastValidOut` únicamente para retención segura ante fallas de lectura.
- **Precisión Numérica:** Apto también para `REAL` de 32 bits (desvío relativo máximo `< 0,1%` respecto a `LREAL` de 64 bits).

## 2. Puertos de Entrada/Salida y Rango Validado
| Puerto ST | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_C_A0` | `C_A0` | `mol/m**3` | `[115.013, 624.862]` | Concentración molar de reactivo a la entrada |
| `in_F_feed` | `F_feed` | `L/min` | `[17.3268, 95.7656]` | Caudal volumétrico de alimentación líquida |
| `in_T_react` | `T_react` | `degC` | `[51.5086, 112.549]` | Temperatura interna del líquido en reactor |
| `in_V_liq` | `V_liq` | `m**3` | `[0.342311, 1.15719]` | Volumen activo de retención líquida en el reactor |
| **`out_r_prod`** | `r_prod` | `mol/s` | *(salida)* | Tasa molar neta de generación de producto |

## 3. Importación en CODESYS 3.5 / TwinCAT 3
1. Agregue `FB_FM_ChemicalReactorCstr.st` a su proyecto como bloque funcional (`POU -> Structured Text`).
2. Declare una instancia `fbModel : FB_FM_ChemicalReactorCstr;` dentro de su tarea cíclica y conecte las señales escaladas exactamente en las unidades declaradas arriba.
3. Vincule `rDtScan_s` al período real de escaneo en segundos (`1`). Active `xReset := TRUE` durante un ciclo cuando requiera reiniciar el estado interno.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_ChemicalReactorCstr;
END_VAR

fbModel(
    in_C_A0 := 368.106, in_F_feed := 56.6023, in_T_react := 82.111, in_V_liq := 0.74365,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Salida: fbModel.out_r_prod | Válido: fbModel.xValid | Calidad: fbModel.iQualityCode *)
```

## 4. Códigos de Calidad (`iQualityCode`)
| Código | Estado | Comportamiento del Bloque |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada no finita (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda matemática interna activada o salida fuera de envolvente de sanidad (`[0, 5.89815] mol/s`); retiene última salida válida. |

## 5. Vectores de Verificación Determinista (Comisionamiento)
| Cuantil | Entradas de Ingeniería (`in_C_A0` [mol/m**3], `in_F_feed` [L/min], `in_T_react` [degC], `in_V_liq` [m**3]) | Salida 64-bit `LREAL` (`mol/s`) | Salida 32-bit `REAL` (`mol/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_C_A0=173.658`, `in_F_feed=46.0739`, `in_T_react=67.388`, `in_V_liq=0.5128` | `0.107234067` | `0.1072341` |
| **P50** | `in_C_A0=249.312`, `in_F_feed=64.1818`, `in_T_react=109.429`, `in_V_liq=1.0688` | `0.244122813` | `0.2441228` |
| **P90** | `in_C_A0=424.304`, `in_F_feed=81.2043`, `in_T_react=93.638`, `in_V_liq=1.1309` | `0.512625752` | `0.5126258` |
