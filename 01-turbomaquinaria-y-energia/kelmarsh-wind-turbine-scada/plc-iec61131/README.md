**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración PLC / CODESYS (IEC 61131-3) — `FB_Formuladora_KelmarshWindScada.st`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `kelmarsh_wind_scada` — Aerogenerador Senvion MM92 (Parque Eólico Kelmarsh) — Curva Meteorológica IEC 61400-12-1 entre Turbinas
- **Bloque Funcional:** `FB_Formuladora_KelmarshWindScada` (`FB_Formuladora_KelmarshWindScada.st`)
- **Huella SHA-256 del Expediente:** `ead4c400cba0b16f50f80e5931d5b5d64dc0d887cd8fe38a7697edfc5ddac8d0`

---

## 1. Perfil de Ejecución y Requisitos
- **Modelo Algebraico Estático:** sin dependencia de estados pasados; conserva `rLastValidOut` únicamente para retención segura ante fallas de lectura.
- **Precisión Numérica:** Apto también para `REAL` de 32 bits (desvío relativo máximo `< 0,1%` respecto a `LREAL` de 64 bits).

## 2. Puertos de Entrada/Salida y Rango Validado
| Puerto ST | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_amb` | `T_amb` | `degC` | `[0.960725, 35.8218]` | Temperatura del aire ambiente exterior en góndola |
| `in_v_wind` | `v_wind` | `m/s` | `[3.44015, 9.55981]` | Velocidad horizontal de viento en anemómetro de góndola |
| **`out_P_act`** | `P_act` | `kW` | *(salida)* | Potencia eléctrica activa en bornes del aerogenerador |

## 3. Importación en CODESYS 3.5 / TwinCAT 3
1. Agregue `FB_Formuladora_KelmarshWindScada.st` a su proyecto como bloque funcional (`POU -> Structured Text`).
2. Declare una instancia `fbModel : FB_Formuladora_KelmarshWindScada;` dentro de su tarea cíclica y conecte las señales escaladas exactamente en las unidades declaradas arriba.
3. Vincule `rDtScan_s` al período real de escaneo en segundos (`600`). Active `xReset := TRUE` durante un ciclo cuando requiera reiniciar el estado interno.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_Formuladora_KelmarshWindScada;
END_VAR

fbModel(
    in_T_amb := 12.6325, in_v_wind := 6.23305,
    rDtScan_s := 600,
    xReset := FALSE
);
(* Salida: fbModel.out_P_act | Válido: fbModel.xValid | Calidad: fbModel.iQualityCode *)
```

## 4. Códigos de Calidad (`iQualityCode`)
| Código | Estado | Comportamiento del Bloque |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada no finita (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda matemática interna activada o salida fuera de envolvente de sanidad (`[0, 11012.5] kW`); retiene última salida válida. |

## 5. Vectores de Verificación Determinista (Comisionamiento)
| Cuantil | Entradas de Ingeniería (`in_T_amb` [degC], `in_v_wind` [m/s]) | Salida 64-bit `LREAL` (`kW`) | Salida 32-bit `REAL` (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_amb=24.26111`, `in_v_wind=4.10895` | `139.015757` | `139.0158` |
| **P50** | `in_T_amb=15.04`, `in_v_wind=6.06016` | `458.702916` | `458.7029` |
| **P90** | `in_T_amb=13.5675`, `in_v_wind=8.63083` | `1296.26335` | `1296.263` |
