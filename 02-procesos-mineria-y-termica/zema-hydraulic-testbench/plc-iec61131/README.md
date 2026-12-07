**Idioma / Language:** **Español** · [Português (Brasil)](./README.pt-BR.md) · [English](./README.en.md)

---

# Guía de Integración PLC / CODESYS (IEC 61131-3) — `FB_FM_ZemaHydraulicTestbench.st`

**SASUD — Sistemas Avanzados de Sudameira | Servicio: Formuladora**  
- **Caso:** `zema_hydraulic_testbench` — Banco Hidráulico Físico ZeMA — Ciclo Completo y Extrapolación ante Fuga Interna + Fallo Térmico
- **Bloque Funcional:** `FB_FM_ZemaHydraulicTestbench` (`FB_FM_ZemaHydraulicTestbench.st`)
- **Huella SHA-256 del Expediente:** `75cc9e58d6bcb861f9babe615e5a9f5669c1f13aed6079af53f70a22e60509fb`

---

## 1. Perfil de Ejecución y Requisitos
- **Modelo Algebraico Estático:** sin dependencia de estados pasados; conserva `rLastValidOut` únicamente para retención segura ante fallas de lectura.
- **Precisión Numérica:** Apto también para `REAL` de 32 bits (desvío relativo máximo `< 0,1%` respecto a `LREAL` de 64 bits).

## 2. Puertos de Entrada/Salida y Rango Validado
| Puerto ST | Variable Original | Unidad | Rango Validado | Descripción |
| :--- | :--- | :---: | :--- | :--- |
| `in_P_pump` | `P_pump` | `bar` | `[140.978, 192.021]` | Presión de descarga de la bomba hidráulica principal |
| `in_T_oil` | `T_oil` | `degC` | `[34.9052, 56.019]` | Temperatura del estanque de aceite hidráulico |
| **`out_P_elec`** | `P_elec` | `W` | *(salida)* | Potencia eléctrica activa del motor de accionamiento de bomba |

## 3. Importación en CODESYS 3.5 / TwinCAT 3
1. Agregue `FB_FM_ZemaHydraulicTestbench.st` a su proyecto como bloque funcional (`POU -> Structured Text`).
2. Declare una instancia `fbModel : FB_FM_ZemaHydraulicTestbench;` dentro de su tarea cíclica y conecte las señales escaladas exactamente en las unidades declaradas arriba.
3. Vincule `rDtScan_s` al período real de escaneo en segundos (`1`). Active `xReset := TRUE` durante un ciclo cuando requiera reiniciar el estado interno.

```iecst
PROGRAM PLC_PRG
VAR
    fbModel : FB_FM_ZemaHydraulicTestbench;
END_VAR

fbModel(
    in_P_pump := 155.875, in_T_oil := 36.222,
    rDtScan_s := 1,
    xReset := FALSE
);
(* Salida: fbModel.out_P_elec | Válido: fbModel.xValid | Calidad: fbModel.iQualityCode *)
```

## 4. Códigos de Calidad (`iQualityCode`)
| Código | Estado | Comportamiento del Bloque |
| :---: | :--- | :--- |
| `0` | `OK` | Evaluación nominal válida (`xValid = TRUE`). |
| `1` | `NAN_OR_INF_HOLD` | Entrada no finita (`NaN`/`Inf`); retiene última salida válida. |
| `2` | `OUT_OF_RANGE_HOLD` | Entrada fuera del rango validado; retiene última salida válida. |
| `3` | `DOMAIN_GUARD_HOLD` | Guarda matemática interna activada o salida fuera de envolvente de sanidad (`[0, 6944.41] W`); retiene última salida válida. |

## 5. Vectores de Verificación Determinista (Comisionamiento)
| Cuantil | Entradas de Ingeniería (`in_P_pump` [bar], `in_T_oil` [degC]) | Salida 64-bit `LREAL` (`W`) | Salida 32-bit `REAL` (`W`) |
| :--- | :--- | ---: | ---: |
| **P10** | `in_P_pump=149.21097`, `in_T_oil=44.5547` | `2338.53822` | `2338.538` |
| **P50** | `in_P_pump=156.2591`, `in_T_oil=36.2562` | `2480.46368` | `2480.463` |
| **P90** | `in_P_pump=191.4866`, `in_T_oil=35.3358` | `2953.24728` | `2953.247` |
