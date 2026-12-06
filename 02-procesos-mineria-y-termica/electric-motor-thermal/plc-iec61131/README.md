**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración PLC / CODESYS (IEC 61131-3) — `FB_FM_ElectricMotorThermal.st`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `electric_motor_thermal` — Máquinas Eléctricas — Temperatura Estacionaria de Devanados Bajo Convección Forzada
- **Bloque Funcional:** `FB_FM_ElectricMotorThermal` (`FB_FM_ElectricMotorThermal.st`)
- **Huella SHA-256 del Expediente:** `640dfd35b024595149033adcc2898828258f4a9758f701750197f7284852bad7`

---

## 1. Perfil de Ejecución y Requisitos
- **Modelo Algebraico Estático:** sin dependencia de estados pasados; conserva `rLastValidOut` únicamente para retención segura ante fallas de lectura.
- **Precisión Numérica:** Apto también para `REAL` de 32 bits (desvío relativo máximo `< 0,1%` respecto a `LREAL` de 64 bits).

## 2. Puertos de Entrada/Salida y Rango Validado
| Puerto ST | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_G_base` | `G_base` | `W/K` | `[13.3088, 30.045]` | Conductancia térmica basal por convección natural |
| `in_G_forced` | `G_forced` | `W/K` | `[8.84845, 24.0596]` | Conductancia térmica nominal por convección forzada |
| `in_I` | `I` | `A` | `[19.0632, 107.292]` | Corriente eléctrica eficaz del devanado |
| `in_P_other` | `P_other` | `W` | `[32.3918, 285]` | Disipación térmica auxiliar en núcleo y pérdidas mecánicas |
| `in_R_amb` | `R_amb` | `ohm` | `[0.100579, 0.343439]` | Resistencia eléctrica del devanado a temperatura ambiente |
| `in_T_amb` | `T_amb` | `K` | `[277.151, 316.627]` | Temperatura del aire ambiente de enfriamiento |
| `in_alpha_R` | `alpha_R` | `1/K` | `[0.00376093, 0.00408973]` | Coeficiente térmico de resistencia del devanado |
| `in_v_air` | `v_air` | `m/s` | `[0.376148, 6.12306]` | Velocidad medida del aire de enfriamiento |
| `in_v_rated` | `v_rated` | `m/s` | `[1.98594, 5.09963]` | Velocidad nominal de referencia del aire de enfriamiento |
| **`out_T_w`** | `T_w` | `K` | *(salida)* | Temperatura estacionaria del devanado del estator |

## 3. Importación en CODESYS 3.5 / TwinCAT 3
1. Agregue `FB_FM_ElectricMotorThermal.st` a su proyecto como bloque funcional (`POU -> Structured Text`).
2. Declare una instancia `fbModel : FB_FM_ElectricMotorThermal;` dentro de su tarea cíclica y conecte las señales escaladas exactamente en las unidades declaradas arriba.
3. Vincule `rDtScan_s` al período real de escaneo en segundos (`1`). Active `xReset := TRUE` durante un ciclo cuando requiera reiniciar el estado interno.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_ElectricMotorThermal;
END_VAR

fbModel(
    in_G_base := 23.0488, in_G_forced := 17.4961, in_I := 61.487, in_P_other := 136.401, in_R_amb := 0.238174, in_T_amb := 297.05, in_alpha_R := 0.00388296, in_v_air := 2.13209, in_v_rated := 3.34425,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Salida: fbModel.out_T_w | Válido: fbModel.xValid | Calidad: fbModel.iQualityCode *)
```

## 4. Códigos de Calidad (`iQualityCode`)
| Código | Estado | Comportamiento del Bloque |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada no finita (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda matemática interna activada o salida fuera de envolvente de sanidad (`[0, 1161.5] K`); retiene última salida válida. |

## 5. Vectores de Verificación Determinista (Comisionamiento)
| Cuantil | Entradas de Ingeniería (`in_G_base` [W/K], `in_G_forced` [W/K], `in_I` [A], `in_P_other` [W], `in_R_amb` [ohm], `in_T_amb` [K], `in_alpha_R` [1/K], `in_v_air` [m/s], `in_v_rated` [m/s]) | Salida 64-bit `LREAL` (`K`) | Salida 32-bit `REAL` (`K`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_G_base=24.261896`, `in_G_forced=17.86662`, `in_I=58.498177`, `in_P_other=100.94495`, `in_R_amb=0.21659079`, `in_T_amb=278.55969`, `in_alpha_R=0.0038510206`, `in_v_air=3.6845776`, `in_v_rated=4.9247985` | `301.073612` | `301.0736` |
| **P50** | `in_G_base=18.562168`, `in_G_forced=15.859757`, `in_I=51.179722`, `in_P_other=114.2631`, `in_R_amb=0.16297017`, `in_T_amb=309.00746`, `in_alpha_R=0.0039378816`, `in_v_air=1.4011417`, `in_v_rated=2.5833302` | `327.946864` | `327.9468` |
| **P90** | `in_G_base=27.612894`, `in_G_forced=20.201854`, `in_I=87.203566`, `in_P_other=219.19887`, `in_R_amb=0.29798275`, `in_T_amb=312.54182`, `in_alpha_R=0.0037786119`, `in_v_air=5.4243495`, `in_v_rated=5.0691035` | `374.776377` | `374.7764` |
