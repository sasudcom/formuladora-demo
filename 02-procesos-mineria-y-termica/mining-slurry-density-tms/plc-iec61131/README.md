**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración PLC / CODESYS (IEC 61131-3) — `FB_Formuladora_MiningSlurryTms.st`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `mining_slurry_tms` — Minería / Concentradora — Tonelaje Seco de Sólidos en Pulpa sin Fuente Nuclear (TMS)
- **Bloque Funcional:** `FB_Formuladora_MiningSlurryTms` (`FB_Formuladora_MiningSlurryTms.st`)
- **Huella SHA-256 del Expediente:** `3734a8a38924f0383e94d95208882167b9ce6e1116245999f87e60cb0499155f`

---

## 1. Perfil de Ejecución y Requisitos
- **Modelo Algebraico Estático:** sin dependencia de estados pasados; conserva `rLastValidOut` únicamente para retención segura ante fallas de lectura.
- **Precisión Numérica:** Apto también para `REAL` de 32 bits (desvío relativo máximo `< 0,1%` respecto a `LREAL` de 64 bits).

## 2. Puertos de Entrada/Salida y Rango Validado
| Puerto ST | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_Q_pulp` | `Q_pulp` | `m3/h` | `[353.001, 1127.4]` | Caudal volumétrico de pulpa |
| `in_dP_exc` | `dP_exc` | `kPa` | `[4.5351, 18.8305]` | Presión diferencial en lazo vertical compensada por agua |
| `in_dP_fric` | `dP_fric` | `kPa` | `[0.564025, 7.55663]` | Pérdida de carga friccional en tramo horizontal |
| **`out_TMS`** | `TMS` | `t/h` | *(salida)* | Tonelaje másico horario de sólidos secos |

## 3. Importación en CODESYS 3.5 / TwinCAT 3
1. Agregue `FB_Formuladora_MiningSlurryTms.st` a su proyecto como bloque funcional (`POU -> Structured Text`).
2. Declare una instancia `fbModel : FB_Formuladora_MiningSlurryTms;` dentro de su tarea cíclica y conecte las señales escaladas exactamente en las unidades declaradas arriba.
3. Vincule `rDtScan_s` al período real de escaneo en segundos (`1`). Active `xReset := TRUE` durante un ciclo cuando requiera reiniciar el estado interno.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_Formuladora_MiningSlurryTms;
END_VAR

fbModel(
    in_Q_pulp := 737.182, in_dP_exc := 9.97214, in_dP_fric := 2.76055,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Salida: fbModel.out_TMS | Válido: fbModel.xValid | Calidad: fbModel.iQualityCode *)
```

## 4. Códigos de Calidad (`iQualityCode`)
| Código | Estado | Comportamiento del Bloque |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada no finita (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda matemática interna activada o salida fuera de envolvente de sanidad (`[0, 6408.56] t/h`); retiene última salida válida. |

## 5. Vectores de Verificación Determinista (Comisionamiento)
| Cuantil | Entradas de Ingeniería (`in_Q_pulp` [m3/h], `in_dP_exc` [kPa], `in_dP_fric` [kPa]) | Salida 64-bit `LREAL` (`t/h`) | Salida 32-bit `REAL` (`t/h`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_Q_pulp=656.13`, `in_dP_exc=5.89912`, `in_dP_fric=2.00335` | `222.375978` | `222.376` |
| **P50** | `in_Q_pulp=1077.472`, `in_dP_exc=7.41057`, `in_dP_fric=5.19248` | `395.423628` | `395.4237` |
| **P90** | `in_Q_pulp=806.568`, `in_dP_exc=15.24597`, `in_dP_fric=3.84103` | `730.165743` | `730.1657` |
