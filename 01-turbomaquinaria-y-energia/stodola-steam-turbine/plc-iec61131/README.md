**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración PLC / CODESYS (IEC 61131-3) — `FB_FM_StodolaSteamTurbine.st`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `stodola_steam_turbine` — Turbomáquinas Térmicas — Descarga Compresible Elíptica con Estrangulamiento (Ley de Stodola)
- **Bloque Funcional:** `FB_FM_StodolaSteamTurbine` (`FB_FM_StodolaSteamTurbine.st`)
- **Huella SHA-256 del Expediente:** `4be902b4468c200802a88bdb610b11fec580952d475dc2cd0e0c107a5e02c6dc`

---

## 1. Perfil de Ejecución y Requisitos
- **Modelo Algebraico Estático:** sin dependencia de estados pasados; conserva `rLastValidOut` únicamente para retención segura ante fallas de lectura.
- **Precisión Numérica:** Apto también para `REAL` de 32 bits (desvío relativo máximo `< 0,1%` respecto a `LREAL` de 64 bits).

## 2. Puertos de Entrada/Salida y Rango Validado
| Puerto ST | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_x1` | `x1` | `Pa` | `[390042, 1.6048e+06]` | Canal anónimo x1 |
| `in_x2` | `x2` | `Pa` | `[43859.5, 1.26563e+06]` | Canal anónimo x2 |
| `in_x3` | `x3` | `kg/m3` | `[3.4013, 14.1031]` | Canal anónimo x3 |
| `in_x4` | `x4` | `m2` | `[0.000765893, 0.00452802]` | Canal anónimo x4 |
| **`out_y`** | `y` | `kg/s` | *(salida)* | Objetivo anónimo y |

## 3. Importación en CODESYS 3.5 / TwinCAT 3
1. Agregue `FB_FM_StodolaSteamTurbine.st` a su proyecto como bloque funcional (`POU -> Structured Text`).
2. Declare una instancia `fbModel : FB_FM_StodolaSteamTurbine;` dentro de su tarea cíclica y conecte las señales escaladas exactamente en las unidades declaradas arriba.
3. Vincule `rDtScan_s` al período real de escaneo en segundos (`1`). Active `xReset := TRUE` durante un ciclo cuando requiera reiniciar el estado interno.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_StodolaSteamTurbine;
END_VAR

fbModel(
    in_x1 := 976279, in_x2 := 600192, in_x3 := 8.69827, in_x4 := 0.00271621,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Salida: fbModel.out_y | Válido: fbModel.xValid | Calidad: fbModel.iQualityCode *)
```

## 4. Códigos de Calidad (`iQualityCode`)
| Código | Estado | Comportamiento del Bloque |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada no finita (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda matemática interna activada o salida fuera de envolvente de sanidad (`[0, 69.8608] kg/s`); retiene última salida válida. |

## 5. Vectores de Verificación Determinista (Comisionamiento)
| Cuantil | Entradas de Ingeniería (`in_x1` [Pa], `in_x2` [Pa], `in_x3` [kg/m3], `in_x4` [m2]) | Salida 64-bit `LREAL` (`kg/s`) | Salida 32-bit `REAL` (`kg/s`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_x1=600969.47`, `in_x2=185045.31`, `in_x3=8.0781038`, `in_x4=0.00095781523` | `1.36474391` | `1.364744` |
| **P50** | `in_x1=436297.43`, `in_x2=351468.01`, `in_x3=9.7164864`, `in_x4=0.0041355656` | `3.42649558` | `3.426497` |
| **P90** | `in_x1=1224402`, `in_x2=370260.48`, `in_x3=5.7883283`, `in_x4=0.0036845131` | `6.35497715` | `6.354977` |
