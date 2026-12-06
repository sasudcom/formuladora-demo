**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración PLC / CODESYS (IEC 61131-3) — `FB_FM_HeatExchangerDeadtime.st`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `heat_exchanger_deadtime` — Procesos Térmicos — Intercambiador de Calor con Tiempo Muerto en Cañería (τ_d = 60 s)
- **Bloque Funcional:** `FB_FM_HeatExchangerDeadtime` (`FB_FM_HeatExchangerDeadtime.st`)
- **Huella SHA-256 del Expediente:** `ec67aa6ccae437cc0ca85a7f3ab67e15fa41bef8365648a715338e2ac88bd07c`

---

## 1. Perfil de Ejecución y Requisitos
- **Modelo Dinámico con Memoria (`rDtScan_s = 10 s`):** incorpora estados causales internos (`FIFO` circular `O(1)` y/o filtro `ZOH`). Ejecútelo en una tarea cíclica determinista con `rDtScan_s = 10 s` (tolerancia `±5%` en canales con tiempo muerto; desvíos mayores activan `iQualityCode = 4`).
- **Precisión Numérica:** Apto también para `REAL` de 32 bits (desvío relativo máximo `< 0,1%` respecto a `LREAL` de 64 bits).

## 2. Puertos de Entrada/Salida y Rango Validado
| Puerto ST | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_T_cold_in` | `T_cold_in` | `degC` | `[20.1187, 27.9085]` | Temperatura de entrada de fluido frío de servicio |
| `in_T_hot_in` | `T_hot_in` | `degC` | `[116.846, 158.879]` | Temperatura de entrada de fluido de proceso caliente aguas arriba |
| `in_m_dot_cold` | `m_dot_cold` | `kg/s` | `[5.17085, 8.43991]` | Flujo másico de fluido frío de servicio |
| `in_m_dot_hot` | `m_dot_hot` | `kg/s` | `[1.87058, 6.62816]` | Flujo másico de fluido de proceso caliente aguas arriba |
| **`out_Q_duty`** | `Q_duty` | `kW` | *(salida)* | Potencia térmica neta intercambiada |

## 3. Importación en CODESYS 3.5 / TwinCAT 3
1. Agregue `FB_FM_HeatExchangerDeadtime.st` a su proyecto como bloque funcional (`POU -> Structured Text`).
2. Declare una instancia `fbModel : FB_FM_HeatExchangerDeadtime;` dentro de su tarea cíclica y conecte las señales escaladas exactamente en las unidades declaradas arriba.
3. Vincule `rDtScan_s` al período real de escaneo en segundos (`10`). Active `xReset := TRUE` durante un ciclo cuando requiera reiniciar el estado interno.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_HeatExchangerDeadtime;
END_VAR

fbModel(
    in_T_cold_in := 24.6577, in_T_hot_in := 138.883, in_m_dot_cold := 6.74053, in_m_dot_hot := 4.06099,
    rDtScan_s := 10,
    xReset := FALSE
);
(* Salida: fbModel.out_Q_duty | Válido: fbModel.xValid | Calidad: fbModel.iQualityCode *)
```

## 4. Códigos de Calidad (`iQualityCode`)
| Código | Estado | Comportamiento del Bloque |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada no finita (`NaN`/`Inf`) o `rDtScan_s <= 0`; retiene última salida válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda matemática interna activada o salida fuera de envolvente de sanidad (`[0, 12120.2] kW`); retiene última salida válida. |
| `4` | `DT_MISMATCH_HOLD` | `rDtScan_s` difiere más de `5%` respecto del paso nominal `10 s` en canal `FIFO`. |

## 5. Vectores de Verificación Determinista (Comisionamiento)
| Cuantil | Entradas de Ingeniería (`in_T_cold_in` [degC], `in_T_hot_in` [degC], `in_m_dot_cold` [kg/s], `in_m_dot_hot` [kg/s]) | Salida 64-bit `LREAL` (`kW`) | Salida 32-bit `REAL` (`kW`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_T_cold_in=21.7502`, `in_T_hot_in=142.8416`, `in_m_dot_cold=8.15034`, `in_m_dot_hot=2.32261` | `1026.5215` | `1026.521` |
| **P50** | `in_T_cold_in=24.6576`, `in_T_hot_in=126.7457`, `in_m_dot_cold=6.04523`, `in_m_dot_hot=4.89257` | `1596.70568` | `1596.706` |
| **P90** | `in_T_cold_in=23.3933`, `in_T_hot_in=142.9947`, `in_m_dot_cold=6.56419`, `in_m_dot_hot=5.62947` | `2128.04576` | `2128.046` |

### Secuencia Dinámica de Comisionamiento (Escalón `P10 -> P90`, `dt = 10 s`)
| Ciclo `k` | `reset` | Perfil de Entrada | Salida Esperada 64-bit (`kW`) |
| :---: | :---: | :---: | ---: |
| `0` | `TRUE` | `P10` | `1026.5215` |
| `1` | `FALSE` | `P90` | `994.089488` |
| `2` | `FALSE` | `P90` | `994.089488` |
| `3` | `FALSE` | `P90` | `994.089488` |
| `4` | `FALSE` | `P90` | `994.089488` |
| `5` | `FALSE` | `P90` | `994.089488` |
| `6` | `FALSE` | `P90` | `994.089488` |
| `7` | `FALSE` | `P90` | `2125.32168` |
| `8` | `FALSE` | `P90` | `2128.04576` |
| `9` | `FALSE` | `P90` | `2128.04576` |
